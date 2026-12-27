#include "genesis/genesis_audio.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <iostream>

namespace {

constexpr double kTwoPi = 6.28318530717958647692;
constexpr double kYmBaseClock = 7670454.0 / 144.0; // ~53267.04 Hz
constexpr double kPsgClock = 3579545.0 / 32.0;     // ~111860.78 Hz

// Precomputed attenuation table for YM2612 TL (0..127, 0.75 dB/step)
double tl_gain(uint8_t tl) {
    if (tl >= 127) return 0.0;
    return std::pow(10.0, -double(tl) * 0.75 / 20.0);
}

// Precomputed SN76489 PSG volume table (0..15, 2 dB/step, 15 = silent)
constexpr double kPsgVolTable[16] = {
    1.000000, 0.794328, 0.630957, 0.501187,
    0.398107, 0.316228, 0.251189, 0.199526,
    0.158489, 0.125893, 0.100000, 0.079433,
    0.063096, 0.050119, 0.039811, 0.000000
};

// YM2612 slot mapping: register offset (0,4,8,12) -> operator (S1,S3,S2,S4)
constexpr int kSlotToOp[4] = {0, 2, 1, 3};

double rate_to_step(int rate, bool is_attack) {
    if (rate <= 0) return 0.0;
    if (rate >= 31) return is_attack ? 1.0 : 0.05;
    // Smooth exponential-like per-sample step at 44100 Hz
    double t_sec = is_attack
        ? (4.0 * std::pow(2.0, -double(rate) * 0.38))
        : (12.0 * std::pow(2.0, -double(rate) * 0.34));
    double samples = std::max(1.0, t_sec * double(GenesisAudio::kSampleRate));
    return 1.0 / samples;
}

} // namespace

void GenesisAudio::reset() {
    ym_addr_[0] = ym_addr_[1] = 0;
    for (auto& ch : fm_) {
        ch = FmChannel{};
    }
    dac_enabled_ = false;
    dac_sample_ = 0x80u;
    dac_fifo_.clear();
    dac_fifo_pos_ = 0;
    dac_resample_accum_ = 0.0;
    dac_src_rate_ = 16000.0;

    for (int i = 0; i < 4; ++i) {
        psg_tone_[i] = (i < 3) ? 1 : 0;
        psg_vol_[i] = 15;
        psg_phase_[i] = 0.0;
        psg_out_[i] = 1;
    }
    psg_lfsr_ = 0x8000u;
    psg_latch_ch_ = 0;
    psg_latch_vol_ = false;
    dc_prev_in_l_ = dc_prev_out_l_ = 0.0;
    dc_prev_in_r_ = dc_prev_out_r_ = 0.0;

    total_nonzero_samples_ = 0;
    last_frame_peak_ = 0;
    ym_writes_ = 0;
    psg_writes_ = 0;
    dac_writes_ = 0;
}

void GenesisAudio::ym_write(uint32_t port_offset, uint8_t val) {
    ++ym_writes_;
    switch (port_offset & 3u) {
        case 0: ym_addr_[0] = val; break;
        case 1: ym_write_reg(0, ym_addr_[0], val); break;
        case 2: ym_addr_[1] = val; break;
        case 3: ym_write_reg(1, ym_addr_[1], val); break;
    }
}

void GenesisAudio::ym_write_reg(int port, uint8_t reg, uint8_t val) {
    if (port == 0) {
        if (reg == 0x2Au) {
            dac_sample_ = val;
            ++dac_writes_;
            if (dac_enabled_) {
                int16_t s = int16_t((int(val) - 128) * 180);
                if (dac_fifo_.size() < 65536) {
                    dac_fifo_.push_back(s);
                }
            }
            return;
        }
        if (reg == 0x2Bu) {
            dac_enabled_ = (val & 0x80u) != 0;
            return;
        }
        if (reg == 0x28u) {
            uint8_t ch_bits = val & 0x07u;
            int ch_idx = -1;
            if (ch_bits <= 2u) ch_idx = int(ch_bits);
            else if (ch_bits >= 4u && ch_bits <= 6u) ch_idx = int(ch_bits - 1u);
            if (ch_idx < 0 || ch_idx >= 6) return;

            uint8_t mask = (val >> 4) & 0x0Fu;
            for (int op = 0; op < 4; ++op) {
                bool on = (mask & (1u << op)) != 0;
                auto& o = fm_[ch_idx].ops[op];
                if (on) {
                    if (o.state == EnvState::Off || o.state == EnvState::Release) {
                        o.state = EnvState::Attack;
                        o.phase = 0.0;
                    }
                } else {
                    if (o.state != EnvState::Off) {
                        o.state = EnvState::Release;
                    }
                }
            }
            return;
        }
    }

    int ch_low = reg & 0x03u;
    if (ch_low == 3) return;
    int ch_idx = port * 3 + ch_low;

    if (reg >= 0x30u && reg < 0xA0u) {
        int slot = (reg >> 2) & 0x03u;
        int op_idx = kSlotToOp[slot];
        auto& o = fm_[ch_idx].ops[op_idx];
        switch (reg & 0xF0u) {
            case 0x30u: o.dt1 = (val >> 4) & 0x07u; o.mul = val & 0x0Fu; break;
            case 0x40u: o.tl  = val & 0x7Fu; break;
            case 0x50u: o.rs  = (val >> 6) & 0x03u; o.ar  = val & 0x1Fu; break;
            case 0x60u: o.am  = (val >> 7) & 0x01u; o.d1r = val & 0x1Fu; break;
            case 0x70u: o.d2r = val & 0x1Fu; break;
            case 0x80u: o.d1l = (val >> 4) & 0x0Fu; o.rr  = val & 0x0Fu; break;
            default: break;
        }
    } else if (reg >= 0xA0u && reg <= 0xA2u) {
        fm_[ch_idx].fnum  = uint16_t(((fm_[ch_idx].fnum_latch_hi & 0x07u) << 8) | val);
        fm_[ch_idx].block = (fm_[ch_idx].fnum_latch_hi >> 3) & 0x07u;
    } else if (reg >= 0xA4u && reg <= 0xA6u) {
        fm_[ch_idx].fnum_latch_hi = val;
    } else if (reg >= 0xB0u && reg <= 0xB2u) {
        fm_[ch_idx].alg = val & 0x07u;
        fm_[ch_idx].fb  = (val >> 3) & 0x07u;
    } else if (reg >= 0xB4u && reg <= 0xB6u) {
        fm_[ch_idx].pan_l = (val & 0x80u) != 0;
        fm_[ch_idx].pan_r = (val & 0x40u) != 0;
    }
}

void GenesisAudio::psg_write(uint8_t val) {
    ++psg_writes_;
    if (val & 0x80u) {
        psg_latch_ch_  = (val >> 5) & 0x03u;
        psg_latch_vol_ = (val & 0x10u) != 0;
        uint8_t data = val & 0x0Fu;
        if (psg_latch_vol_) {
            psg_vol_[psg_latch_ch_] = data;
        } else if (psg_latch_ch_ < 3u) {
            psg_tone_[psg_latch_ch_] = (psg_tone_[psg_latch_ch_] & 0x3F0u) | data;
        } else {
            psg_tone_[3] = data;
            psg_lfsr_ = 0x8000u;
        }
    } else {
        uint8_t data = val & 0x3Fu;
        if (psg_latch_vol_) {
            psg_vol_[psg_latch_ch_] = data & 0x0Fu;
        } else if (psg_latch_ch_ < 3u) {
            psg_tone_[psg_latch_ch_] = (psg_tone_[psg_latch_ch_] & 0x00Fu) | (uint16_t(data) << 4);
        } else {
            psg_tone_[3] = data & 0x0Fu;
            psg_lfsr_ = 0x8000u;
        }
    }
}

void GenesisAudio::trigger_z80_dac(uint8_t sample_id, const uint8_t* rom, size_t rom_size) {
    if ((sample_id & 0x80u) == 0) return;
    ++dac_writes_;
    dac_enabled_ = true;
    dac_fifo_.clear();
    dac_fifo_pos_ = 0;
    dac_resample_accum_ = 0.0;

    // Sonic 1 "SE-GA!" PCM vocal chant (sample_id 0xE1) streamed from ROM
    if (sample_id == 0xE1u && rom && rom_size >= 0x07FB00u) {
        dac_src_rate_ = 16000.0;
        constexpr size_t kSegaPcmStart = 0x078300u;
        constexpr size_t kSegaPcmLen   = 0x006A00u;
        dac_fifo_.reserve(kSegaPcmLen);
        for (size_t i = 0; i < kSegaPcmLen; ++i) {
            int s = int(rom[kSegaPcmStart + i]) - 128;
            dac_fifo_.push_back(int16_t(s * 200));
        }
        return;
    }

    dac_src_rate_ = double(kSampleRate);

    // Synthesize crisp 16-bit percussion (Kick 0x81, Snare 0x82, Timpani 0x83/0x88..0x8B)
    uint32_t rng = 0x12345678u ^ uint32_t(sample_id * 2654435761u);
    auto next_noise = [&]() -> double {
        rng = rng * 1664525u + 1013904223u;
        return double(int32_t(rng)) / 2147483648.0;
    };

    if (sample_id == 0x81u) { // Kick drum
        int len = kSampleRate / 10;
        dac_fifo_.reserve(len);
        double ph = 0.0;
        for (int i = 0; i < len; ++i) {
            double t = double(i) / double(kSampleRate);
            double freq = 155.0 * std::exp(-t * 28.0) + 42.0;
            ph += kTwoPi * freq / double(kSampleRate);
            double env = std::exp(-t * 22.0);
            dac_fifo_.push_back(int16_t(std::sin(ph) * env * 14000.0));
        }
    } else if (sample_id == 0x82u) { // Snare drum
        int len = kSampleRate / 8;
        dac_fifo_.reserve(len);
        double ph = 0.0;
        for (int i = 0; i < len; ++i) {
            double t = double(i) / double(kSampleRate);
            ph += kTwoPi * 190.0 / double(kSampleRate);
            double body = std::sin(ph) * std::exp(-t * 30.0) * 0.45;
            double snap = next_noise() * std::exp(-t * 18.0) * 0.75;
            dac_fifo_.push_back(int16_t((body + snap) * 12000.0));
        }
    } else { // Timpani (0x83, 0x88..0x8B)
        static constexpr double kTimpFreq[4] = {150.0, 125.0, 105.0, 88.0};
        double base_f = (sample_id >= 0x88u && sample_id <= 0x8Bu) ? kTimpFreq[sample_id - 0x88u] : 130.0;
        int len = kSampleRate / 7;
        dac_fifo_.reserve(len);
        double ph = 0.0;
        for (int i = 0; i < len; ++i) {
            double t = double(i) / double(kSampleRate);
            double freq = base_f * (1.0 + 0.35 * std::exp(-t * 24.0));
            ph += kTwoPi * freq / double(kSampleRate);
            double env = std::exp(-t * 14.0);
            dac_fifo_.push_back(int16_t(std::sin(ph) * env * 12000.0));
        }
    }
}

void GenesisAudio::step_operator_env(FmOperator& op) {
    switch (op.state) {
        case EnvState::Off:
            op.env = 0.0;
            break;
        case EnvState::Attack: {
            double step = rate_to_step(op.ar, true);
            op.env += step * (1.2 - op.env);
            if (op.env >= 1.0) {
                op.env = 1.0;
                op.state = EnvState::Decay1;
            }
            break;
        }
        case EnvState::Decay1: {
            double sustain = (op.d1l >= 15) ? 0.0 : std::pow(10.0, -double(op.d1l) * 3.0 / 20.0);
            double step = rate_to_step(op.d1r, false);
            op.env -= step * std::max(0.05, op.env);
            if (op.env <= sustain) {
                op.env = sustain;
                op.state = EnvState::Decay2;
            }
            break;
        }
        case EnvState::Decay2: {
            if (op.d2r > 0) {
                double step = rate_to_step(op.d2r, false);
                op.env -= step * std::max(0.02, op.env);
                if (op.env <= 0.0001) {
                    op.env = 0.0;
                    op.state = EnvState::Off;
                }
            }
            break;
        }
        case EnvState::Release: {
            int eff_rr = op.rr * 2 + 1;
            double step = rate_to_step(eff_rr, false);
            op.env -= step * std::max(0.04, op.env);
            if (op.env <= 0.0001) {
                op.env = 0.0;
                op.state = EnvState::Off;
            }
            break;
        }
    }
}

double GenesisAudio::eval_operator(FmOperator& op, double base_inc, double mod) {
    step_operator_env(op);
    double mult = (op.mul == 0) ? 0.5 : double(op.mul);
    op.phase += base_inc * mult;
    if (op.phase >= kTwoPi) op.phase -= kTwoPi * std::floor(op.phase / kTwoPi);
    if (op.state == EnvState::Off || op.env <= 0.0) return 0.0;
    double gain = op.env * tl_gain(op.tl);
    return std::sin(op.phase + mod) * gain;
}

void GenesisAudio::render_fm_channel(int ch_idx, double& out_l, double& out_r) {
    auto& ch = fm_[ch_idx];
    if (ch.fnum == 0) return;

    // Exact YM2612 frequency formula: f = (fnum * kYmBaseClock) / 2^(21 - block)
    double freq_hz = (double(ch.fnum) * kYmBaseClock) / double(1u << (21 - ch.block));
    double base_inc = kTwoPi * freq_hz / double(kSampleRate);

    // Operator 0 self-feedback
    double fb_mod = 0.0;
    if (ch.fb > 0) {
        double fb_scale = double(1u << ch.fb) / 16.0;
        fb_mod = (ch.ops[0].prev_out[0] + ch.ops[0].prev_out[1]) * 0.5 * fb_scale;
    }

    double o0 = eval_operator(ch.ops[0], base_inc, fb_mod);
    ch.ops[0].prev_out[1] = ch.ops[0].prev_out[0];
    ch.ops[0].prev_out[0] = o0;

    constexpr double kModDepth = 3.2;
    double o1 = 0.0, o2 = 0.0, o3 = 0.0, out = 0.0;

    switch (ch.alg) {
        case 0:
            o1 = eval_operator(ch.ops[1], base_inc, o0 * kModDepth);
            o2 = eval_operator(ch.ops[2], base_inc, o1 * kModDepth);
            o3 = eval_operator(ch.ops[3], base_inc, o2 * kModDepth);
            out = o3;
            break;
        case 1:
            o1 = eval_operator(ch.ops[1], base_inc, 0.0);
            o2 = eval_operator(ch.ops[2], base_inc, (o0 + o1) * kModDepth);
            o3 = eval_operator(ch.ops[3], base_inc, o2 * kModDepth);
            out = o3;
            break;
        case 2:
            o1 = eval_operator(ch.ops[1], base_inc, 0.0);
            o2 = eval_operator(ch.ops[2], base_inc, o1 * kModDepth);
            o3 = eval_operator(ch.ops[3], base_inc, (o0 + o2) * kModDepth);
            out = o3;
            break;
        case 3:
            o1 = eval_operator(ch.ops[1], base_inc, o0 * kModDepth);
            o2 = eval_operator(ch.ops[2], base_inc, 0.0);
            o3 = eval_operator(ch.ops[3], base_inc, (o1 + o2) * kModDepth);
            out = o3;
            break;
        case 4:
            o1 = eval_operator(ch.ops[1], base_inc, o0 * kModDepth);
            o2 = eval_operator(ch.ops[2], base_inc, 0.0);
            o3 = eval_operator(ch.ops[3], base_inc, o2 * kModDepth);
            out = (o1 + o3) * 0.5;
            break;
        case 5:
            o1 = eval_operator(ch.ops[1], base_inc, o0 * kModDepth);
            o2 = eval_operator(ch.ops[2], base_inc, o0 * kModDepth);
            o3 = eval_operator(ch.ops[3], base_inc, o0 * kModDepth);
            out = (o1 + o2 + o3) * 0.34;
            break;
        case 6:
            o1 = eval_operator(ch.ops[1], base_inc, o0 * kModDepth);
            o2 = eval_operator(ch.ops[2], base_inc, 0.0);
            o3 = eval_operator(ch.ops[3], base_inc, 0.0);
            out = (o1 + o2 + o3) * 0.34;
            break;
        case 7:
            o1 = eval_operator(ch.ops[1], base_inc, 0.0);
            o2 = eval_operator(ch.ops[2], base_inc, 0.0);
            o3 = eval_operator(ch.ops[3], base_inc, 0.0);
            out = (o0 + o1 + o2 + o3) * 0.25;
            break;
    }

    if (ch.pan_l) out_l += out;
    if (ch.pan_r) out_r += out;
}

double GenesisAudio::render_psg_sample() {
    double sum = 0.0;
    for (int i = 0; i < 3; ++i) {
        if (psg_vol_[i] >= 15) continue;
        uint16_t period = psg_tone_[i];
        if (period <= 1) {
            sum += kPsgVolTable[psg_vol_[i]];
            continue;
        }
        double freq = kPsgClock / double(period);
        psg_phase_[i] += (freq * 2.0) / double(kSampleRate);
        if (psg_phase_[i] >= 1.0) {
            int flips = int(psg_phase_[i]);
            psg_phase_[i] -= double(flips);
            if (flips & 1) psg_out_[i] = -psg_out_[i];
        }
        sum += double(psg_out_[i]) * kPsgVolTable[psg_vol_[i]];
    }

    // Channel 3: Noise
    if (psg_vol_[3] < 15) {
        uint8_t rate_sel = psg_tone_[3] & 0x03u;
        bool white = (psg_tone_[3] & 0x04u) != 0;
        double period = (rate_sel == 0) ? 16.0 : (rate_sel == 1 ? 32.0 : (rate_sel == 2 ? 64.0 : double(std::max<uint16_t>(1, psg_tone_[2]))));
        double freq = kPsgClock / period;
        psg_phase_[3] += (freq * 2.0) / double(kSampleRate);
        if (psg_phase_[3] >= 1.0) {
            psg_phase_[3] -= std::floor(psg_phase_[3]);
            uint16_t bit = white ? (((psg_lfsr_ & 1u) ^ ((psg_lfsr_ >> 3) & 1u)) & 1u) : (psg_lfsr_ & 1u);
            psg_lfsr_ = (psg_lfsr_ >> 1) | (bit << 15);
            psg_out_[3] = (psg_lfsr_ & 1u) ? 1 : -1;
        }
        sum += double(psg_out_[3]) * kPsgVolTable[psg_vol_[3]];
    }

    return sum * 0.22;
}

double GenesisAudio::render_dac_sample() {
    if (!dac_enabled_) return 0.0;
    if (dac_fifo_pos_ < dac_fifo_.size()) {
        double s = double(dac_fifo_[dac_fifo_pos_]) / 32768.0;
        dac_resample_accum_ += dac_src_rate_ / double(kSampleRate);
        if (dac_resample_accum_ >= 1.0) {
            size_t adv = size_t(dac_resample_accum_);
            dac_resample_accum_ -= double(adv);
            dac_fifo_pos_ += adv;
        }
        if (dac_fifo_pos_ >= dac_fifo_.size()) {
            dac_fifo_.clear();
            dac_fifo_pos_ = 0;
            dac_resample_accum_ = 0.0;
            dac_src_rate_ = 16000.0;
        }
        return s;
    }
    return 0.0;
}

void GenesisAudio::render_samples(int16_t* out_stereo, int num_frames) {
    int16_t peak = 0;
    for (int i = 0; i < num_frames; ++i) {
        double l = 0.0, r = 0.0;
        for (int ch = 0; ch < 6; ++ch) {
            if (ch == 5 && dac_enabled_) continue;
            render_fm_channel(ch, l, r);
        }
        double dac = render_dac_sample();
        if (fm_[5].pan_l) l += dac * 1.4;
        if (fm_[5].pan_r) r += dac * 1.4;

        double psg = render_psg_sample();
        l += psg;
        r += psg;

        // Gentle DC-blocking high-pass filter + soft limiter to prevent clicks/crackles
        double fl = l - dc_prev_in_l_ + 0.995 * dc_prev_out_l_;
        dc_prev_in_l_ = l; dc_prev_out_l_ = fl;
        double fr = r - dc_prev_in_r_ + 0.995 * dc_prev_out_r_;
        dc_prev_in_r_ = r; dc_prev_out_r_ = fr;

        double sl = std::tanh(fl * 0.22) * 28000.0;
        double sr = std::tanh(fr * 0.22) * 28000.0;

        int32_t il = std::clamp(int32_t(sl), -32767, 32767);
        int32_t ir = std::clamp(int32_t(sr), -32767, 32767);
        out_stereo[i * 2 + 0] = int16_t(il);
        out_stereo[i * 2 + 1] = int16_t(ir);

        int16_t a = int16_t(std::max(std::abs(il), std::abs(ir)));
        if (a > peak) peak = a;
        if (a > 0) ++total_nonzero_samples_;
    }
    last_frame_peak_ = peak;
}

void GenesisAudio::save_state(std::ostream& out) const {
    out.write(reinterpret_cast<const char*>(ym_addr_), sizeof(ym_addr_));
    out.write(reinterpret_cast<const char*>(fm_), sizeof(fm_));
    out.write(reinterpret_cast<const char*>(&dac_enabled_), sizeof(dac_enabled_));
    out.write(reinterpret_cast<const char*>(&dac_sample_), sizeof(dac_sample_));
    out.write(reinterpret_cast<const char*>(psg_tone_), sizeof(psg_tone_));
    out.write(reinterpret_cast<const char*>(psg_vol_), sizeof(psg_vol_));
    out.write(reinterpret_cast<const char*>(psg_phase_), sizeof(psg_phase_));
    out.write(reinterpret_cast<const char*>(psg_out_), sizeof(psg_out_));
    out.write(reinterpret_cast<const char*>(&psg_lfsr_), sizeof(psg_lfsr_));
    out.write(reinterpret_cast<const char*>(&psg_latch_ch_), sizeof(psg_latch_ch_));
    out.write(reinterpret_cast<const char*>(&psg_latch_vol_), sizeof(psg_latch_vol_));
}

bool GenesisAudio::load_state(std::istream& in) {
    in.read(reinterpret_cast<char*>(ym_addr_), sizeof(ym_addr_));
    in.read(reinterpret_cast<char*>(fm_), sizeof(fm_));
    in.read(reinterpret_cast<char*>(&dac_enabled_), sizeof(dac_enabled_));
    in.read(reinterpret_cast<char*>(&dac_sample_), sizeof(dac_sample_));
    in.read(reinterpret_cast<char*>(psg_tone_), sizeof(psg_tone_));
    in.read(reinterpret_cast<char*>(psg_vol_), sizeof(psg_vol_));
    in.read(reinterpret_cast<char*>(psg_phase_), sizeof(psg_phase_));
    in.read(reinterpret_cast<char*>(psg_out_), sizeof(psg_out_));
    in.read(reinterpret_cast<char*>(&psg_lfsr_), sizeof(psg_lfsr_));
    in.read(reinterpret_cast<char*>(&psg_latch_ch_), sizeof(psg_latch_ch_));
    in.read(reinterpret_cast<char*>(&psg_latch_vol_), sizeof(psg_latch_vol_));
    dac_fifo_.clear();
    dac_fifo_pos_ = 0;
    dac_resample_accum_ = 0.0;
    dc_prev_in_l_ = dc_prev_out_l_ = 0.0;
    dc_prev_in_r_ = dc_prev_out_r_ = 0.0;
    return bool(in);
}
