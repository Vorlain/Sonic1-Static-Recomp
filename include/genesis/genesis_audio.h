#pragma once
#include <array>
#include <cstdint>
#include <iosfwd>
#include <vector>

class GenesisAudio {
public:
    static constexpr int kSampleRate = 44100;
    static constexpr int kSamplesPerFrame = kSampleRate / 60; // 735 stereo frames

    void reset();

    // YM2612 (0xA04000..0xA04003)
    uint8_t ym_read_status() const { return 0x00u; } // Ready / not busy
    void ym_write(uint32_t port_offset, uint8_t val);

    // SN76489 PSG (0xC00011)
    void psg_write(uint8_t val);

    // Z80 DAC mailbox trigger (Sonic 1 writes drum ID 0x81..0x8B or 0xE1 SEGA chant to Z80 RAM 0x1FFF)
    void trigger_z80_dac(uint8_t sample_id, const uint8_t* rom = nullptr, size_t rom_size = 0);

    // Render `num_frames` stereo S16 samples (2 * num_frames int16_t values)
    void render_samples(int16_t* out_stereo, int num_frames);

    // Diagnostics for automated verification
    uint64_t total_nonzero_samples() const { return total_nonzero_samples_; }
    int16_t  last_frame_peak() const { return last_frame_peak_; }
    uint64_t ym_write_count() const { return ym_writes_; }
    uint64_t psg_write_count() const { return psg_writes_; }
    uint64_t dac_write_count() const { return dac_writes_; }

    void save_state(std::ostream& out) const;
    bool load_state(std::istream& in);

private:
    enum class EnvState : uint8_t { Off, Attack, Decay1, Decay2, Release };

    struct FmOperator {
        uint8_t dt1 = 0;
        uint8_t mul = 1;
        uint8_t tl  = 127;
        uint8_t rs  = 0;
        uint8_t ar  = 0;
        uint8_t am  = 0;
        uint8_t d1r = 0;
        uint8_t d2r = 0;
        uint8_t d1l = 0;
        uint8_t rr  = 15;

        double phase = 0.0;
        double env = 0.0; // 0.0 (silent) .. 1.0 (full)
        EnvState state = EnvState::Off;
        double prev_out[2] = {0.0, 0.0};
    };

    struct FmChannel {
        FmOperator ops[4];
        uint16_t fnum = 0;
        uint8_t  block = 0;
        uint8_t  fnum_latch_hi = 0;
        uint8_t  alg = 0;
        uint8_t  fb  = 0;
        bool     pan_l = true;
        bool     pan_r = true;
    };

    void ym_write_reg(int port, uint8_t reg, uint8_t val);
    void step_operator_env(FmOperator& op);
    double eval_operator(FmOperator& op, double phase_inc, double mod);
    void render_fm_channel(int ch_idx, double& out_l, double& out_r);
    double render_psg_sample();
    double render_dac_sample();

    // YM2612 state
    uint8_t ym_addr_[2] = {0, 0};
    FmChannel fm_[6];
    bool dac_enabled_ = false;
    uint8_t dac_sample_ = 0x80u;

    // DAC PCM FIFO for high-rate 68k PCM writes (e.g., "SE-GA!" chant) & Z80 drums
    std::vector<int16_t> dac_fifo_;
    size_t dac_fifo_pos_ = 0;
    double dac_resample_accum_ = 0.0;
    double dac_src_rate_ = 16000.0;

    // SN76489 PSG state
    uint16_t psg_tone_[4] = {1, 1, 1, 0};
    uint8_t  psg_vol_[4]  = {15, 15, 15, 15};
    double   psg_phase_[4] = {0.0, 0.0, 0.0, 0.0};
    int      psg_out_[4]   = {1, 1, 1, 1};
    uint16_t psg_lfsr_     = 0x8000u;
    uint8_t  psg_latch_ch_ = 0;
    bool     psg_latch_vol_ = false;

    // Smooth DC-blocking filter state
    double dc_prev_in_l_ = 0.0, dc_prev_out_l_ = 0.0;
    double dc_prev_in_r_ = 0.0, dc_prev_out_r_ = 0.0;

    // Diagnostics
    uint64_t total_nonzero_samples_ = 0;
    int16_t  last_frame_peak_ = 0;
    uint64_t ym_writes_ = 0;
    uint64_t psg_writes_ = 0;
    uint64_t dac_writes_ = 0;
};
