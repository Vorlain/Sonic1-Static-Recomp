#include "genesis/genesis_runtime.h"
#include "genesis/m68k_fallback.h"
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <string>

void register_all_lifted(GenesisRuntime& rt);

namespace {

void hle_nemdec(M68kContext& ctx, GenesisBus& bus, bool to_ram) {
    uint16_t saved_sr = ctx.sr;
    ctx.sr |= 0x0700u;

    uint32_t src = ctx.a[0] & 0xFFFFFFu;
    uint32_t dst = ctx.a[4] & 0xFFFFFFu;

    if (!to_ram) {
        bus.vdp().set_auto_inc(2u);
    }

    uint16_t header = uint16_t((uint16_t(bus.read8(src)) << 8) | bus.read8(src + 1u));
    src += 2u;
    bool xor_mode = (header & 0x8000u) != 0;
    uint32_t num_tiles = header & 0x7FFFu;
    uint32_t total_rows = num_tiles * 8u;

    struct CodeEntry {
        uint8_t nybble = 0;
        uint8_t run_len = 0;
        uint8_t code_len = 0;
    };
    CodeEntry table[256];

    uint8_t pal_idx = 0;
    while (true) {
        uint8_t b = bus.read8(src++);
        if (b == 0xFFu) break;
        if (b & 0x80u) {
            pal_idx = b & 0x0Fu;
        } else {
            uint8_t run_len = ((b >> 4) & 0x07u) + 1u;
            uint8_t code_len = b & 0x0Fu;
            uint8_t code = bus.read8(src++);
            if (code_len > 0 && code_len <= 8) {
                uint32_t shift = 8u - code_len;
                uint32_t base = (uint32_t(code) << shift) & 0xFFu;
                uint32_t count = 1u << shift;
                for (uint32_t i = 0; i < count && (base + i) < 256u; ++i) {
                    table[base + i] = {pal_idx, run_len, code_len};
                }
            }
        }
    }

    uint32_t bit_buf = 0;
    int bits_avail = 0;
    auto ensure_bits = [&](int n) {
        while (bits_avail < n) {
            bit_buf = (bit_buf << 8) | bus.read8(src++);
            bits_avail += 8;
        }
    };
    auto peek_bits = [&](int n) -> uint32_t {
        ensure_bits(n);
        return (bit_buf >> (bits_avail - n)) & ((1u << n) - 1u);
    };
    auto drop_bits = [&](int n) {
        bits_avail -= n;
    };

    uint32_t prev_row = 0;
    uint32_t cur_row = 0;
    int nybbles_in_row = 0;

    for (uint32_t row = 0; row < total_rows; ) {
        uint8_t top8 = uint8_t(peek_bits(8));
        uint8_t nyb = 0;
        uint8_t run = 0;
        if ((top8 & 0xFCu) == 0xFCu) {
            drop_bits(6);
            uint8_t raw = uint8_t(peek_bits(7));
            drop_bits(7);
            run = ((raw >> 4) & 0x07u) + 1u;
            nyb = raw & 0x0Fu;
        } else {
            const auto& e = table[top8];
            if (e.code_len == 0) {
                drop_bits(1);
                continue;
            }
            drop_bits(e.code_len);
            nyb = e.nybble;
            run = e.run_len;
        }

        for (uint8_t r = 0; r < run && row < total_rows; ++r) {
            cur_row = (cur_row << 4) | (nyb & 0x0Fu);
            if (++nybbles_in_row == 8) {
                uint32_t out_row = xor_mode ? (cur_row ^ prev_row) : cur_row;
                prev_row = out_row;
                if (to_ram) {
                    bus.write32(dst, out_row);
                    dst += 4u;
                } else {
                    bus.write32(0x00C00000u, out_row);
                }
                cur_row = 0;
                nybbles_in_row = 0;
                ++row;
            }
        }
    }

    ctx.a[0] = src;
    if (to_ram) ctx.a[4] = dst;
    ctx.sr = saved_sr;
    ctx.pc = bus.read32(ctx.a[7]);
    ctx.a[7] += 4u;
}

// Bit-exact Sega Genesis Enigma decompressor (Sonic 1 EniDec at 0x001716)
void hle_enidec(M68kContext& ctx, GenesisBus& bus) {
    uint32_t src = ctx.a[0] & 0xFFFFFFu;
    uint32_t dst = ctx.a[1] & 0xFFFFFFu;
    uint16_t base_attr = uint16_t(ctx.d[0] & 0xFFFFu);

    uint8_t inline_bits = bus.read8(src++);
    uint8_t render_flags = bus.read8(src++);
    uint16_t inc_word = uint16_t(((uint16_t(bus.read8(src)) << 8) | bus.read8(src + 1u)) + base_attr);
    src += 2u;
    uint16_t static_word = uint16_t(((uint16_t(bus.read8(src)) << 8) | bus.read8(src + 1u)) + base_attr);
    src += 2u;

    uint32_t bit_buf = 0;
    int bits_avail = 0;
    auto get_bits = [&](int n) -> uint32_t {
        if (n == 0) return 0;
        while (bits_avail < n) {
            bit_buf = (bit_buf << 8) | bus.read8(src++);
            bits_avail += 8;
        }
        bits_avail -= n;
        return (bit_buf >> bits_avail) & ((1u << n) - 1u);
    };

    auto read_inline = [&]() -> uint16_t {
        uint16_t flags = base_attr;
        if (render_flags & 0x10u) { if (get_bits(1)) flags |= 0x8000u; }
        if (render_flags & 0x08u) { if (get_bits(1)) flags |= 0x4000u; }
        if (render_flags & 0x04u) { if (get_bits(1)) flags |= 0x2000u; }
        if (render_flags & 0x02u) { if (get_bits(1)) flags |= 0x1000u; }
        if (render_flags & 0x01u) { if (get_bits(1)) flags |= 0x0800u; }
        uint16_t val = uint16_t(get_bits(inline_bits));
        return uint16_t(flags + val);
    };

    uint32_t words_written = 0;
    while (words_written < 4096u) {
        uint32_t mode = get_bits(2);
        if (mode == 0u) {
            uint32_t rep = get_bits(4) + 1u;
            for (uint32_t i = 0; i < rep && words_written < 4096u; ++i, ++words_written) {
                bus.write16(dst, inc_word++);
                dst += 2u;
            }
        } else if (mode == 1u) {
            uint32_t rep = get_bits(4) + 1u;
            for (uint32_t i = 0; i < rep && words_written < 4096u; ++i, ++words_written) {
                bus.write16(dst, static_word);
                dst += 2u;
            }
        } else {
            uint32_t sub = (mode << 1) | get_bits(1);
            uint32_t rep = get_bits(4);
            if (sub == 7u && rep == 0x0Fu) break;
            rep += 1u;
            if (sub == 4u) {
                uint16_t w = read_inline();
                for (uint32_t i = 0; i < rep && words_written < 4096u; ++i, ++words_written) {
                    bus.write16(dst, w);
                    dst += 2u;
                }
            } else if (sub == 5u) {
                uint16_t w = read_inline();
                for (uint32_t i = 0; i < rep && words_written < 4096u; ++i, ++words_written) {
                    bus.write16(dst, w++);
                    dst += 2u;
                }
            } else if (sub == 6u) {
                uint16_t w = read_inline();
                for (uint32_t i = 0; i < rep && words_written < 4096u; ++i, ++words_written) {
                    bus.write16(dst, w--);
                    dst += 2u;
                }
            } else {
                for (uint32_t i = 0; i < rep && words_written < 4096u; ++i, ++words_written) {
                    bus.write16(dst, read_inline());
                    dst += 2u;
                }
            }
        }
    }

    ctx.pc = bus.read32(ctx.a[7]);
    ctx.a[7] += 4u;
}

// Standard Sega Genesis Kosinski decompressor (a0=ROM src, a1=RAM dst)
void hle_kosdec(M68kContext& ctx, GenesisBus& bus) {
    uint32_t src = ctx.a[0] & 0xFFFFFFu;
    uint32_t dst = ctx.a[1] & 0xFFFFFFu;

    uint16_t desc = uint16_t(bus.read8(src)) | (uint16_t(bus.read8(src + 1u)) << 8);
    src += 2u;
    int desc_bits = 16;
    auto get_bit = [&]() -> int {
        int b = desc & 1;
        desc >>= 1;
        if (--desc_bits == 0) {
            desc = uint16_t(bus.read8(src)) | (uint16_t(bus.read8(src + 1u)) << 8);
            src += 2u;
            desc_bits = 16;
        }
        return b;
    };

    uint32_t bytes_written = 0;
    while (bytes_written < 0x10000u) {
        if (get_bit()) {
            bus.write8(dst++, bus.read8(src++));
            ++bytes_written;
        } else {
            int count = 0;
            int offset = 0;
            if (get_bit()) {
                uint8_t b1 = bus.read8(src++);
                uint8_t b2 = bus.read8(src++);
                offset = int(uint16_t(0xE000u | ((uint16_t(b2 & 0xF8u) << 5) | b1)));
                offset = int(int16_t(offset));
                count = (b2 & 0x07u);
                if (count == 0) {
                    uint8_t b3 = bus.read8(src++);
                    if (b3 == 0) break;
                    if (b3 == 1) continue;
                    count = int(b3) + 1;
                } else {
                    count += 2;
                }
            } else {
                int b1 = get_bit();
                int b2 = get_bit();
                count = (b1 << 1) + b2 + 2;
                offset = int(int16_t(0xFF00u | bus.read8(src++)));
            }
            for (int i = 0; i < count && bytes_written < 0x10000u; ++i, ++bytes_written) {
                uint8_t v = bus.read8(uint32_t(int32_t(dst) + offset));
                bus.write8(dst++, v);
            }
        }
    }

    ctx.a[0] = src;
    ctx.a[1] = dst;
    ctx.pc = bus.read32(ctx.a[7]);
    ctx.a[7] += 4u;
}

// Native PlaneMapToVRAM (a1=src RAM, d0=VDP cmd, d1=cols-1, d2=rows-1)
void hle_planemap(M68kContext& ctx, GenesisBus& bus) {
    uint16_t saved_sr = ctx.sr;
    ctx.sr |= 0x0700u;

    uint32_t src = ctx.a[1] & 0xFFFFFFu;
    uint32_t vdp_cmd = ctx.d[0];
    uint32_t cols = (ctx.d[1] & 0xFFFFu) + 1u;
    uint32_t rows = (ctx.d[2] & 0xFFFFu) + 1u;

    bus.write16(0x00C00004u, 0x8F02u);
    for (uint32_t r = 0; r < rows; ++r) {
        bus.write32(0x00C00004u, vdp_cmd);
        for (uint32_t c = 0; c < cols; ++c) {
            uint16_t w = bus.read16(src);
            src += 2u;
            bus.write16(0x00C00000u, w);
        }
        vdp_cmd += 0x00800000u;
    }

    ctx.a[1] = src;
    ctx.sr = saved_sr;
    ctx.pc = bus.read32(ctx.a[7]);
    ctx.a[7] += 4u;
}

// Native RunPLC (0x001656): drains v_plc_buffer (0xFFF680..0xFFF6DF) into VRAM via hle_nemdec
void hle_runplc(M68kContext& ctx, GenesisBus& bus) {
    uint16_t saved_sr = ctx.sr;
    ctx.sr |= 0x0700u;

    for (uint32_t slot = 0; slot < 16u; ++slot) {
        uint32_t base = 0xFFF680u + slot * 6u;
        uint32_t src = bus.read32(base) & 0xFFFFFFu;
        uint16_t vram_dst = bus.read16(base + 4u);
        bus.write32(base, 0u);
        bus.write16(base + 4u, 0u);
        if (src < 0x010000u || src >= 0x07F000u || vram_dst >= 0xC000u || (vram_dst & 1u) != 0u) continue;
        uint16_t hdr_tiles = bus.read16(src) & 0x7FFFu;
        if (hdr_tiles == 0u || hdr_tiles > 512u) continue;
        bus.write16(0x00C00004u, 0x8F02u);
        uint32_t vdp_cmd = 0x40000000u | (uint32_t(vram_dst & 0x3FFFu) << 16) | (uint32_t(vram_dst >> 14) & 0x03u);
        bus.write32(0x00C00004u, vdp_cmd);
        uint32_t saved_a0 = ctx.a[0];
        uint32_t saved_sp = ctx.a[7];
        ctx.a[0] = src;
        ctx.a[7] -= 4u;
        bus.write32(ctx.a[7], 0x0016D2u);
        hle_nemdec(ctx, bus, false);
        ctx.a[0] = saved_a0;
        ctx.a[7] = saved_sp;
    }
    bus.write16(0xFFF6F8u, 0u);
    bus.write16(0xFFF6FAu, 0u);

    ctx.sr = saved_sr;
    ctx.pc = bus.read32(ctx.a[7]);
    ctx.a[7] += 4u;
}

} // namespace

int main(int argc, char** argv) {
    bool hidden_test = false;
    bool upscaled = false;
    bool fullscreen = false;
    bool vsync = true;
    int win_w = 0, win_h = 0;
    std::string out_dir = ".";
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--hidden-test") == 0) {
            hidden_test = true;
        } else if (std::strcmp(argv[i], "--upscaled") == 0) {
            upscaled = true;
        } else if (std::strcmp(argv[i], "--native") == 0) {
            upscaled = false;
        } else if (std::strcmp(argv[i], "--fullscreen") == 0) {
            fullscreen = true;
        } else if (std::strncmp(argv[i], "--res=", 6) == 0) {
            const char* p = argv[i] + 6;
            char* end = nullptr;
            win_w = int(std::strtol(p, &end, 10));
            if (end && (*end == 'x' || *end == 'X')) win_h = int(std::strtol(end + 1, nullptr, 10));
        } else if (std::strcmp(argv[i], "--vsync=off") == 0) {
            vsync = false;
        } else if (std::strcmp(argv[i], "--vsync=on") == 0) {
            vsync = true;
        } else if (std::strcmp(argv[i], "--out-dir") == 0 && i + 1 < argc) {
            out_dir = argv[++i];
        }
    }

    GenesisRuntime rt;
    if (!rt.init("Sonic the Hedgehog (1991) - Static Recomp (SDL3)", 3, hidden_test)) return 1;
    rt.set_upscaled(upscaled);
    rt.set_vsync(vsync);
    if (win_w > 0 && win_h > 0) rt.set_window_size(win_w, win_h);
    if (fullscreen) rt.set_fullscreen(true);

    auto load_sonic_rom = [&]() -> bool {
        const char* base = SDL_GetBasePath();
        std::string base_dir = base ? base : "";
        const std::string candidates[] = {
            base_dir + "rom/sonic1.bin",
            base_dir + "../rom/sonic1.bin",
            "rom/sonic1.bin",
            "../rom/sonic1.bin"
        };
        for (const auto& path : candidates) {
            if (!path.empty() && rt.bus().load_rom(path)) {
                return true;
            }
        }
        std::fprintf(stderr, "[BOOT] Failed to open rom/sonic1.bin (base='%s')\n", base_dir.c_str());
        return false;
    };
    if (!load_sonic_rom()) return 1;

    register_all_lifted(rt);

    rt.register_function(0x001438u, [](M68kContext& c, GenesisBus& b) { hle_nemdec(c, b, false); });
    rt.register_function(0x00144Au, [](M68kContext& c, GenesisBus& b) { hle_nemdec(c, b, true); });
    rt.register_function(0x001716u, [](M68kContext& c, GenesisBus& b) { hle_enidec(c, b); });
    rt.register_function(0x001418u, [](M68kContext& c, GenesisBus& b) { hle_planemap(c, b); });
    rt.register_function(0x0017ACu, [](M68kContext& c, GenesisBus& b) { hle_kosdec(c, b); });
    rt.register_function(0x001894u, [](M68kContext& c, GenesisBus& b) { hle_kosdec(c, b); });
    rt.register_function(0x001656u, [](M68kContext& c, GenesisBus& b) { hle_runplc(c, b); });

    if (hidden_test) {
        int sega_frames = 0;
        int title_frames = 0;
        int level_frames = 0;
        uint16_t saved_x = 0, saved_y = 0;
        int16_t saved_vx = 0, saved_vy = 0;
        rt.set_frame_callback([&, out_dir](GenesisRuntime& r, uint64_t f) {
            uint8_t gm = r.bus().read8(0xFFF600u) & 0x1Cu;
            if (gm == 0x00u) {
                ++sega_frames;
                if (sega_frames == 125) {
                    std::printf("[AUDIO SEGA] ym=%llu psg=%llu dac=%llu nz=%llu\n",
                        (unsigned long long)r.bus().audio().ym_write_count(),
                        (unsigned long long)r.bus().audio().psg_write_count(),
                        (unsigned long long)r.bus().audio().dac_write_count(),
                        (unsigned long long)r.bus().audio().total_nonzero_samples());
                }
            } else if (gm == 0x04u) {
                ++title_frames;
                if (title_frames == 216) {
                    bool prev_up = r.is_upscaled();
                    r.set_upscaled(false);
                    r.save_framebuffer_bmp(out_dir + "/title_4x3.bmp");
                    r.set_upscaled(true);
                    r.save_display_bmp(out_dir + "/title_4x3_upscaled.bmp");
                    r.set_upscaled(prev_up);
                } else if (title_frames == 220) {
                    r.bus().pad(0).start = true;
                } else if (title_frames == 224) {
                    r.bus().pad(0).start = false;
                }
            } else if (gm == 0x0Cu) {
                ++level_frames;
                r.bus().pad(0).start = false;
                if (level_frames >= 210 && level_frames < 330) {
                    r.bus().pad(0).right = true;
                    r.bus().pad(0).c = (level_frames >= 260 && level_frames < 285);
                } else {
                    r.bus().pad(0).right = false;
                    r.bus().pad(0).c = false;
                }
                if (level_frames == 275) {
                    saved_x  = r.bus().read16(0xFFD008u);
                    saved_y  = r.bus().read16(0xFFD00Cu);
                    saved_vx = int16_t(r.bus().read16(0xFFD010u));
                    saved_vy = int16_t(r.bus().read16(0xFFD012u));
                    bool ok_save = r.save_slot(1);
                    SaveSlotInfo info = r.read_slot_info(1);
                    std::printf("[STATE SAVE] slot=1 ok=%d occupied=%d zone=%u act=%u lives=%u X=%u Y=%u vx=%d vy=%d ts='%s'\n",
                        ok_save ? 1 : 0, info.occupied ? 1 : 0, info.zone, info.act + 1, info.lives,
                        saved_x, saved_y, saved_vx, saved_vy, info.timestamp);
                    r.save_framebuffer_bmp(out_dir + "/ghz1_4x3.bmp");
                    r.save_menu_overlay_bmp(out_dir + "/save_menu_4x3.bmp");
                }
                if (level_frames == 320) {
                    uint16_t before_x = r.bus().read16(0xFFD008u);
                    uint16_t before_y = r.bus().read16(0xFFD00Cu);
                    bool ok_load = r.load_slot(1);
                    uint16_t after_x = r.bus().read16(0xFFD008u);
                    uint16_t after_y = r.bus().read16(0xFFD00Cu);
                    int16_t after_vx = int16_t(r.bus().read16(0xFFD010u));
                    int16_t after_vy = int16_t(r.bus().read16(0xFFD012u));
                    std::printf("[STATE LOAD] ok=%d before=(%u,%u) restored=(%u,%u vx=%d vy=%d) match=%d | AUDIO nz=%llu peak=%d\n",
                        ok_load ? 1 : 0, before_x, before_y, after_x, after_y, after_vx, after_vy,
                        (after_x == saved_x && after_y == saved_y && after_vx == saved_vx && after_vy == saved_vy) ? 1 : 0,
                        (unsigned long long)r.bus().audio().total_nonzero_samples(),
                        int(r.bus().audio().last_frame_peak()));
                    std::fflush(stdout);
                    r.request_quit();
                }
            }
            if (f >= 1000) {
                r.request_quit();
            }
        });
    }

    uint32_t init_sp = rt.bus().read32(0x000000u);
    uint32_t entry   = rt.bus().read32(0x000004u) & 0xFFFFFFu;
    rt.cpu().a[7]    = init_sp ? init_sp : 0x00FFFE00u;
    rt.cpu().pc      = entry;

    // Direct GameMode dispatcher at MainGameLoop (0x000388)
    static GenesisRuntime* g_rt = &rt;
    rt.register_function(0x000388u, [](M68kContext& c, GenesisBus& b) {
        while (!g_rt->quit_requested()) {
            uint8_t gm = b.read8(0xFFF600u) & 0x1Cu;
            c.d[0] = gm;
            if (gm == 0x00u || gm == 0x04u || gm == 0x08u || gm == 0x0Cu) {
                c.a[7] -= 4u;
                b.write32(c.a[7], 0x000388u);
                if (gm == 0x00u) g_rt->call(0x002DC4u);           // GM_Sega
                else if (gm == 0x04u) g_rt->call(0x002EE8u);      // GM_Title
                else g_rt->call(0x0037AEu);                       // GM_Demo / GM_Level
            } else {
                g_rt->step_frame();
            }
        }
    });

    rt.call(entry);

    while (!g_rt->quit_requested()) {
        rt.call(0x000388u);
        rt.step_frame();
    }
    rt.shutdown();
    return 0;
}
