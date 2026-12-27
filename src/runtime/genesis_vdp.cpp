#include "genesis/genesis_vdp.h"
#include "genesis/genesis_bus.h"
#include <algorithm>
#include <cstring>
#include <iostream>

void GenesisVDP::reset() {
    vram_.fill(0);
    cram_.fill(0);
    vsram_.fill(0);
    regs_.fill(0);
    regs_[0]  = 0x04;
    regs_[1]  = 0x14;
    regs_[2]  = 0x30;
    regs_[3]  = 0x3C;
    regs_[4]  = 0x07;
    regs_[5]  = 0x6C;
    regs_[12] = 0x81;
    regs_[13] = 0x3F;
    regs_[15] = 0x02;
    regs_[16] = 0x01;
    fb_.fill(0xFF000000u);
    cd_ = 0;
    addr_ = 0;
    cmd_pending_ = false;
    cmd_latch_ = 0;
    status_ = 0x3400;
    scanline_ = 0;
}

void GenesisVDP::set_vblank_flag(bool v) {
    if (v) status_ |= 0x0008u;
    else   status_ &= ~0x0008u;
}

uint16_t GenesisVDP::read_control() {
    cmd_pending_ = false;
    uint16_t s = status_;
    status_ &= ~0x0080u;
    return s;
}

uint16_t GenesisVDP::read_hv_counter() const {
    uint8_t v = static_cast<uint8_t>(scanline_ & 0xFFu);
    return (uint16_t(v) << 8) | 0x40u;
}

uint16_t GenesisVDP::read_data() {
    cmd_pending_ = false;
    uint16_t out = 0;
    uint8_t target = cd_ & 0x0Fu;
    if (target == 0x00u) {
        uint32_t a = addr_ & 0xFFFEu;
        out = (uint16_t(vram_[a]) << 8) | vram_[a + 1];
    } else if (target == 0x08u) {
        out = cram_[(addr_ >> 1) & 0x3Fu];
    } else if (target == 0x04u) {
        uint32_t idx = (addr_ >> 1) & 0x3Fu;
        if (idx < vsram_.size()) out = vsram_[idx];
    }
    addr_ = (addr_ + regs_[15]) & 0x1FFFFu;
    return out;
}

void GenesisVDP::write_control(uint16_t val) {
    if ((val & 0xC000u) == 0x8000u) {
        cmd_pending_ = false;
        uint8_t reg = (val >> 8) & 0x1Fu;
        if (reg < regs_.size()) {
            regs_[reg] = uint8_t(val & 0xFFu);
            if (reg == 1 && (regs_[1] & 0x40u)) regs_[1] |= 0x34u;
        }
        cd_ = 0;
        return;
    }
    if (!cmd_pending_) {
        cmd_latch_ = val;
        cmd_pending_ = true;
        cd_   = (cd_ & 0x3Cu) | ((val >> 14) & 0x03u);
        addr_ = (addr_ & 0x1C000u) | (val & 0x3FFFu);
    } else {
        cmd_pending_ = false;
        cd_   = (cd_ & 0x03u) | (((val >> 4) & 0x0Fu) << 2);
        addr_ = (addr_ & 0x03FFFu) | (uint32_t(val & 0x07u) << 14);
        if ((cd_ & 0x20u) && (regs_[1] & 0x10u)) {
            uint8_t mode = (regs_[23] >> 6) & 0x03u;
            if (mode != 2u) execute_dma(0, false);
        }
    }
}

void GenesisVDP::write_data(uint16_t val) {
    cmd_pending_ = false;
    uint8_t target = cd_ & 0x0Fu;
    if (target == 0x01u) {
        uint32_t a = addr_ & 0xFFFEu;
        if (addr_ & 1u) {
            vram_[a]     = uint8_t(val & 0xFFu);
            vram_[a + 1] = uint8_t(val >> 8);
        } else {
            vram_[a]     = uint8_t(val >> 8);
            vram_[a + 1] = uint8_t(val & 0xFFu);
        }
    } else if (target == 0x03u) {
        cram_[(addr_ >> 1) & 0x3Fu] = val & 0x0EEEu;
    } else if (target == 0x05u) {
        uint32_t idx = (addr_ >> 1) & 0x3Fu;
        if (idx < vsram_.size()) vsram_[idx] = val & 0x07FFu;
    }
    addr_ = (addr_ + regs_[15]) & 0x1FFFFu;

    if ((cd_ & 0x20u) && (regs_[1] & 0x10u) && ((regs_[23] >> 6) == 2u)) {
        execute_dma(val, true);
    }
}

void GenesisVDP::execute_dma(uint16_t fill_data, bool has_fill) {
    uint32_t len = uint32_t(regs_[19]) | (uint32_t(regs_[20]) << 8);
    if (len == 0) len = 0x10000u;
    uint8_t mode = (regs_[23] >> 6) & 0x03u;

    if (mode < 2u && bus_) {
        uint32_t src = (uint32_t(regs_[21]) << 1)
                     | (uint32_t(regs_[22]) << 9)
                     | (uint32_t(regs_[23] & 0x7Fu) << 17);
        uint8_t target = cd_ & 0x0Fu;
        for (uint32_t i = 0; i < len; ++i) {
            uint16_t w = bus_->read16(src);
            src = (src & 0xFF0000u) | ((src + 2u) & 0xFFFFu);
            if (target == 0x01u) {
                uint32_t a = addr_ & 0xFFFEu;
                vram_[a]     = uint8_t(w >> 8);
                vram_[a + 1] = uint8_t(w & 0xFFu);
            } else if (target == 0x03u) {
                cram_[(addr_ >> 1) & 0x3Fu] = w & 0x0EEEu;
            } else if (target == 0x05u) {
                uint32_t idx = (addr_ >> 1) & 0x3Fu;
                if (idx < vsram_.size()) vsram_[idx] = w & 0x07FFu;
            }
            addr_ = (addr_ + regs_[15]) & 0x1FFFFu;
        }
    } else if (mode == 2u && has_fill) {
        uint8_t hi = uint8_t(fill_data >> 8);
        for (uint32_t i = 0; i < len; ++i) {
            vram_[(addr_ ^ 1u) & 0xFFFFu] = hi;
            addr_ = (addr_ + regs_[15]) & 0x1FFFFu;
        }
    } else if (mode == 3u) {
        uint16_t src = uint16_t(regs_[21]) | (uint16_t(regs_[22]) << 8);
        for (uint32_t i = 0; i < len; ++i) {
            vram_[(addr_ ^ 1u) & 0xFFFFu] = vram_[(src ^ 1u) & 0xFFFFu];
            src++;
            addr_ = (addr_ + regs_[15]) & 0x1FFFFu;
        }
    }
    regs_[19] = regs_[20] = 0;
    cd_ &= ~0x20u;
}

uint32_t GenesisVDP::cram_to_argb(uint16_t entry) const {
    uint8_t r = uint8_t(((entry >> 1) & 0x7u) * 255u / 7u);
    uint8_t g = uint8_t(((entry >> 5) & 0x7u) * 255u / 7u);
    uint8_t b = uint8_t(((entry >> 9) & 0x7u) * 255u / 7u);
    return 0xFF000000u | (uint32_t(r) << 16) | (uint32_t(g) << 8) | uint32_t(b);
}

void GenesisVDP::draw_plane(bool is_plane_b, int line, bool high_prio_pass) {
    int w = screen_width();
    uint32_t nt_base = is_plane_b ? (uint32_t(regs_[4] & 0x07u) << 13)
                                  : (uint32_t(regs_[2] & 0x38u) << 10);
    static constexpr int kSizeMap[4] = {32, 64, 32, 128};
    int plane_w = kSizeMap[regs_[16] & 0x03u];
    int plane_h = kSizeMap[(regs_[16] >> 4) & 0x03u];

    uint32_t hscroll_base = uint32_t(regs_[13] & 0x3Fu) << 10;
    uint32_t h_off = 0;
    switch (regs_[11] & 0x03u) {
        case 0: h_off = 0; break;
        case 1: h_off = (line & 7) * 4; break;
        case 2: h_off = (line & ~7) * 4; break;
        case 3: h_off = line * 4; break;
    }
    uint16_t hscroll = (uint16_t(vram_[(hscroll_base + h_off + (is_plane_b ? 2 : 0)) & 0xFFFFu]) << 8)
                     | vram_[(hscroll_base + h_off + (is_plane_b ? 3 : 1)) & 0xFFFFu];
    int hs_px = int(int16_t(hscroll << 6) >> 6);
    bool col_vscroll = (regs_[11] & 0x04u) != 0;

    uint32_t* dst = &fb_[line * kMaxWidth];
    for (int x = 0; x < w; ++x) {
        uint16_t vscroll = col_vscroll
            ? (vsram_[(((x >> 4) * 2) + (is_plane_b ? 1 : 0)) % 40] & 0x03FFu)
            : (vsram_[is_plane_b ? 1 : 0] & 0x03FFu);
        int py = (line + vscroll) & (plane_h * 8 - 1);
        int tile_y = py >> 3;
        int fine_y = py & 7;

        int px = (x - hs_px) & (plane_w * 8 - 1);
        int tile_x = px >> 3;
        int fine_x = px & 7;

        uint32_t cell_addr = (nt_base + uint32_t((tile_y * plane_w + tile_x) * 2)) & 0xFFFFu;
        uint16_t cell = (uint16_t(vram_[cell_addr]) << 8) | vram_[cell_addr + 1];
        bool prio = (cell & 0x8000u) != 0;
        if (prio != high_prio_pass) continue;

        uint8_t pal   = (cell >> 13) & 0x03u;
        bool vflip    = (cell & 0x1000u) != 0;
        bool hflip    = (cell & 0x0800u) != 0;
        uint16_t tidx = cell & 0x07FFu;

        int ty = vflip ? (7 - fine_y) : fine_y;
        int tx = hflip ? (7 - fine_x) : fine_x;
        uint8_t b = vram_[((tidx * 32u) + ty * 4u + (tx >> 1)) & 0xFFFFu];
        uint8_t pix = (tx & 1) ? (b & 0x0Fu) : (b >> 4);
        if (pix != 0) {
            dst[x] = cram_to_argb(cram_[(pal << 4) | pix]);
        }
    }
}

void GenesisVDP::eval_sprites_line(int line, uint32_t* spr_color, bool* spr_prio, bool* spr_filled) {
    int w = screen_width();
    bool h40 = (regs_[12] & 0x01) != 0;
    std::fill_n(spr_filled, w, false);

    uint32_t sat_base = uint32_t(regs_[5] & (h40 ? 0x7Eu : 0x7Fu)) << 9;
    int max_sprites = h40 ? 80 : 64;
    int max_on_line = h40 ? 20 : 16;
    int max_pixels  = w;

    int on_line = 0;
    int pixels_used = 0;
    bool seen_nonzero_x = false;
    uint8_t link = 0;

    for (int count = 0; count < max_sprites; ++count) {
        uint32_t a = (sat_base + uint32_t(link) * 8u) & 0xFFFFu;
        uint16_t raw_y = ((uint16_t(vram_[a]) << 8) | vram_[a + 1]) & 0x01FFu;
        int sy = int(raw_y) - 128;
        uint8_t size_bits = vram_[a + 2];
        uint8_t next_link = vram_[a + 3] & 0x7Fu;
        uint16_t attr = (uint16_t(vram_[a + 4]) << 8) | vram_[a + 5];
        uint16_t raw_x = ((uint16_t(vram_[a + 6]) << 8) | vram_[a + 7]) & 0x01FFu;
        int sx = int(raw_x) - 128;

        int sw = ((size_bits >> 2) & 3) + 1;
        int sh = (size_bits & 3) + 1;
        int h_px = sh * 8;
        int w_px = sw * 8;

        if (line >= sy && line < sy + h_px) {
            if (raw_x == 0) {
                if (seen_nonzero_x) break; // Hardware sprite masking
            } else {
                seen_nonzero_x = true;
            }
            if (++on_line > max_on_line) break;

            bool prio = (attr & 0x8000u) != 0;
            uint8_t pal = (attr >> 13) & 0x03u;
            bool vflip = (attr & 0x1000u) != 0;
            bool hflip = (attr & 0x0800u) != 0;
            uint16_t base_tile = attr & 0x07FFu;

            int ly = vflip ? (h_px - 1 - (line - sy)) : (line - sy);
            int ty_cell = ly >> 3;
            int ty_fine = ly & 7;

            for (int px = 0; px < w_px; ++px) {
                if (++pixels_used > max_pixels) break;
                int screen_x = sx + px;
                if (screen_x < 0 || screen_x >= w) continue;
                if (spr_filled[screen_x]) continue; // Earlier sprite in SAT is in front

                int lx = hflip ? (w_px - 1 - px) : px;
                int tx_cell = lx >> 3;
                int tx_fine = lx & 7;

                uint16_t tidx = (base_tile + uint16_t(tx_cell * sh + ty_cell)) & 0x07FFu;
                uint8_t b = vram_[((tidx * 32u) + ty_fine * 4u + (tx_fine >> 1)) & 0xFFFFu];
                uint8_t pix = (tx_fine & 1) ? (b & 0x0Fu) : (b >> 4);
                if (pix != 0) {
                    spr_filled[screen_x] = true;
                    spr_prio[screen_x] = prio;
                    spr_color[screen_x] = cram_to_argb(cram_[(pal << 4) | pix]);
                }
            }
            if (pixels_used >= max_pixels) break;
        }

        if (next_link == 0 || next_link >= max_sprites) break;
        link = next_link;
    }
}

void GenesisVDP::render_frame() {
    if (bus_) {
        bool any_live = false;
        for (int i = 0; i < 64; ++i) {
            if (bus_->read16(0xFFFB00u + i * 2u) & 0x0EEEu) { any_live = true; break; }
        }
        if (any_live) {
            for (int i = 0; i < 64; ++i) {
                cram_[i] = bus_->read16(0xFFFB00u + i * 2u) & 0x0EEEu;
            }
        } else {
            bool any_cram = false;
            for (int i = 0; i < 64; ++i) {
                if (cram_[i] & 0x0EEEu) { any_cram = true; break; }
            }
            if (!any_cram) {
                for (int i = 0; i < 64; ++i) {
                    cram_[i] = bus_->read16(0xFFFB80u + i * 2u) & 0x0EEEu;
                }
            }
        }
    }

    int w = screen_width();
    int h = screen_height();
    uint32_t bg = cram_to_argb(cram_[regs_[7] & 0x3Fu]);

    uint32_t spr_color[kMaxWidth];
    bool spr_prio[kMaxWidth];
    bool spr_filled[kMaxWidth];

    for (int y = 0; y < h; ++y) {
        uint32_t* dst = &fb_[y * kMaxWidth];
        std::fill_n(dst, w, bg);
        if (!display_enabled()) continue;

        eval_sprites_line(y, spr_color, spr_prio, spr_filled);

        draw_plane(true,  y, false);
        draw_plane(false, y, false);
        for (int x = 0; x < w; ++x) {
            if (spr_filled[x] && !spr_prio[x]) dst[x] = spr_color[x];
        }
        draw_plane(true,  y, true);
        draw_plane(false, y, true);
        for (int x = 0; x < w; ++x) {
            if (spr_filled[x] && spr_prio[x]) dst[x] = spr_color[x];
        }
    }
}

void GenesisVDP::save_state(std::ostream& out) const {
    out.write(reinterpret_cast<const char*>(vram_.data()), vram_.size());
    out.write(reinterpret_cast<const char*>(cram_.data()), cram_.size() * sizeof(uint16_t));
    out.write(reinterpret_cast<const char*>(vsram_.data()), vsram_.size() * sizeof(uint16_t));
    out.write(reinterpret_cast<const char*>(regs_.data()), regs_.size());
    out.write(reinterpret_cast<const char*>(&cd_), sizeof(cd_));
    out.write(reinterpret_cast<const char*>(&addr_), sizeof(addr_));
    out.write(reinterpret_cast<const char*>(&cmd_pending_), sizeof(cmd_pending_));
    out.write(reinterpret_cast<const char*>(&cmd_latch_), sizeof(cmd_latch_));
    out.write(reinterpret_cast<const char*>(&status_), sizeof(status_));
    out.write(reinterpret_cast<const char*>(&scanline_), sizeof(scanline_));
}

bool GenesisVDP::load_state(std::istream& in) {
    in.read(reinterpret_cast<char*>(vram_.data()), vram_.size());
    in.read(reinterpret_cast<char*>(cram_.data()), cram_.size() * sizeof(uint16_t));
    in.read(reinterpret_cast<char*>(vsram_.data()), vsram_.size() * sizeof(uint16_t));
    in.read(reinterpret_cast<char*>(regs_.data()), regs_.size());
    in.read(reinterpret_cast<char*>(&cd_), sizeof(cd_));
    in.read(reinterpret_cast<char*>(&addr_), sizeof(addr_));
    in.read(reinterpret_cast<char*>(&cmd_pending_), sizeof(cmd_pending_));
    in.read(reinterpret_cast<char*>(&cmd_latch_), sizeof(cmd_latch_));
    in.read(reinterpret_cast<char*>(&status_), sizeof(status_));
    in.read(reinterpret_cast<char*>(&scanline_), sizeof(scanline_));
    return bool(in);
}
