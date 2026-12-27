#include "genesis/genesis_runtime.h"
#include "genesis/m68k_fallback.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <fstream>

namespace {

constexpr uint32_t kStateMagic   = 0x54533153u; // "S1ST"
constexpr uint32_t kStateVersion = 1u;

struct SaveFileHeader {
    uint32_t magic;
    uint32_t version;
    uint8_t  game_mode;
    uint8_t  zone;
    uint8_t  act;
    uint8_t  lives;
    uint16_t rings;
    uint16_t pad;
    uint32_t score;
    char     timestamp[24];
};

inline bool colors_close(uint32_t a, uint32_t b) {
    if (a == b) return true;
    int dr = int((a >> 16) & 0xFFu) - int((b >> 16) & 0xFFu);
    int dg = int((a >> 8) & 0xFFu) - int((b >> 8) & 0xFFu);
    int db = int(a & 0xFFu) - int(b & 0xFFu);
    int y = (dr * 299 + dg * 587 + db * 114) / 1000;
    int u = (-dr * 169 - dg * 331 + db * 500) / 1000;
    int v = (dr * 500 - dg * 419 - db * 81) / 1000;
    return std::abs(y) <= 28 && std::abs(u) <= 18 && std::abs(v) <= 18;
}

inline uint32_t blend_argb(uint32_t a, uint32_t b, int wa, int wb) {
    int sum = wa + wb;
    uint32_t r  = uint32_t(((a >> 16) & 0xFFu) * wa + ((b >> 16) & 0xFFu) * wb) / uint32_t(sum);
    uint32_t g  = uint32_t(((a >> 8) & 0xFFu) * wa + ((b >> 8) & 0xFFu) * wb) / uint32_t(sum);
    uint32_t bl = uint32_t((a & 0xFFu) * wa + (b & 0xFFu) * wb) / uint32_t(sum);
    return 0xFF000000u | (r << 16) | (g << 8) | bl;
}

const char* sonic1_zone_name(uint8_t gm, uint8_t zone) {
    uint8_t m = gm & 0x1Cu;
    if (m == 0x00u) return "SEGA LOGO";
    if (m == 0x04u) return "TITLE SCREEN";
    if (m == 0x10u) return "SPECIAL STAGE";
    switch (zone) {
        case 0: return "GREEN HILL";
        case 1: return "LABYRINTH";
        case 2: return "MARBLE";
        case 3: return "STAR LIGHT";
        case 4: return "SPRING YARD";
        case 5: return "SCRAP BRAIN";
        default: return "SONIC 1";
    }
}

// Compact 5x7 uppercase/digit bitmap font (7 rows, low 5 bits = pixels MSB->LSB)
void get_glyph_5x7(char c, uint8_t out[7]) {
    if (c >= 'a' && c <= 'z') c = char(c - 'a' + 'A');
    static constexpr uint8_t kBlank[7] = {0,0,0,0,0,0,0};
    auto set = [&](uint8_t r0, uint8_t r1, uint8_t r2, uint8_t r3, uint8_t r4, uint8_t r5, uint8_t r6) {
        out[0]=r0; out[1]=r1; out[2]=r2; out[3]=r3; out[4]=r4; out[5]=r5; out[6]=r6;
    };
    switch (c) {
        case '0': set(0x0E,0x11,0x13,0x15,0x19,0x11,0x0E); return;
        case '1': set(0x04,0x0C,0x04,0x04,0x04,0x04,0x0E); return;
        case '2': set(0x0E,0x11,0x01,0x02,0x04,0x08,0x1F); return;
        case '3': set(0x1F,0x02,0x04,0x02,0x01,0x11,0x0E); return;
        case '4': set(0x02,0x06,0x0A,0x12,0x1F,0x02,0x02); return;
        case '5': set(0x1F,0x10,0x1E,0x01,0x01,0x11,0x0E); return;
        case '6': set(0x06,0x08,0x10,0x1E,0x11,0x11,0x0E); return;
        case '7': set(0x1F,0x01,0x02,0x04,0x08,0x08,0x08); return;
        case '8': set(0x0E,0x11,0x11,0x0E,0x11,0x11,0x0E); return;
        case '9': set(0x0E,0x11,0x11,0x0F,0x01,0x02,0x0C); return;
        case 'A': set(0x0E,0x11,0x11,0x1F,0x11,0x11,0x11); return;
        case 'B': set(0x1E,0x11,0x11,0x1E,0x11,0x11,0x1E); return;
        case 'C': set(0x0E,0x11,0x10,0x10,0x10,0x11,0x0E); return;
        case 'D': set(0x1C,0x12,0x11,0x11,0x11,0x12,0x1C); return;
        case 'E': set(0x1F,0x10,0x10,0x1E,0x10,0x10,0x1F); return;
        case 'F': set(0x1F,0x10,0x10,0x1E,0x10,0x10,0x10); return;
        case 'G': set(0x0E,0x11,0x10,0x17,0x11,0x11,0x0F); return;
        case 'H': set(0x11,0x11,0x11,0x1F,0x11,0x11,0x11); return;
        case 'I': set(0x0E,0x04,0x04,0x04,0x04,0x04,0x0E); return;
        case 'J': set(0x07,0x02,0x02,0x02,0x02,0x12,0x0C); return;
        case 'K': set(0x11,0x12,0x14,0x18,0x14,0x12,0x11); return;
        case 'L': set(0x10,0x10,0x10,0x10,0x10,0x10,0x1F); return;
        case 'M': set(0x11,0x1B,0x15,0x15,0x11,0x11,0x11); return;
        case 'N': set(0x11,0x19,0x15,0x13,0x11,0x11,0x11); return;
        case 'O': set(0x0E,0x11,0x11,0x11,0x11,0x11,0x0E); return;
        case 'P': set(0x1E,0x11,0x11,0x1E,0x10,0x10,0x10); return;
        case 'Q': set(0x0E,0x11,0x11,0x11,0x15,0x12,0x0D); return;
        case 'R': set(0x1E,0x11,0x11,0x1E,0x14,0x12,0x11); return;
        case 'S': set(0x0F,0x10,0x10,0x0E,0x01,0x01,0x1E); return;
        case 'T': set(0x1F,0x04,0x04,0x04,0x04,0x04,0x04); return;
        case 'U': set(0x11,0x11,0x11,0x11,0x11,0x11,0x0E); return;
        case 'V': set(0x11,0x11,0x11,0x11,0x11,0x0A,0x04); return;
        case 'W': set(0x11,0x11,0x11,0x15,0x15,0x1B,0x11); return;
        case 'X': set(0x11,0x11,0x0A,0x04,0x0A,0x11,0x11); return;
        case 'Y': set(0x11,0x11,0x0A,0x04,0x04,0x04,0x04); return;
        case 'Z': set(0x1F,0x01,0x02,0x04,0x08,0x10,0x1F); return;
        case ':': set(0x00,0x04,0x04,0x00,0x04,0x04,0x00); return;
        case '-': set(0x00,0x00,0x00,0x1F,0x00,0x00,0x00); return;
        case '/': set(0x01,0x02,0x02,0x04,0x08,0x08,0x10); return;
        case '.': set(0x00,0x00,0x00,0x00,0x00,0x0C,0x0C); return;
        case '>': set(0x10,0x08,0x04,0x02,0x04,0x08,0x10); return;
        case '[': set(0x0E,0x08,0x08,0x08,0x08,0x08,0x0E); return;
        case ']': set(0x0E,0x02,0x02,0x02,0x02,0x02,0x0E); return;
        case '!': set(0x04,0x04,0x04,0x04,0x04,0x00,0x04); return;
        default:  std::memcpy(out, kBlank, 7); return;
    }
}

void draw_rect_alpha(uint32_t* buf, int stride, int w, int h, int rx, int ry, int rw, int rh, uint32_t col, int alpha_num, int alpha_den) {
    int x0 = std::max(0, rx), y0 = std::max(0, ry);
    int x1 = std::min(w, rx + rw), y1 = std::min(h, ry + rh);
    for (int y = y0; y < y1; ++y) {
        for (int x = x0; x < x1; ++x) {
            uint32_t& dst = buf[y * stride + x];
            dst = (alpha_num >= alpha_den) ? col : blend_argb(col, dst, alpha_num, alpha_den - alpha_num);
        }
    }
}

void draw_text_5x7(uint32_t* buf, int stride, int w, int h, int x, int y, const std::string& text, uint32_t col) {
    int cx = x;
    for (char ch : text) {
        uint8_t g[7];
        get_glyph_5x7(ch, g);
        for (int row = 0; row < 7; ++row) {
            int py = y + row;
            if (py < 0 || py >= h) continue;
            for (int col_i = 0; col_i < 5; ++col_i) {
                if (g[row] & (1u << (4 - col_i))) {
                    int px = cx + col_i;
                    if (px >= 0 && px < w) {
                        buf[py * stride + px] = col;
                    }
                }
            }
        }
        cx += 6;
    }
}

} // namespace

bool GenesisRuntime::init(const std::string& title, int scale, bool hidden) {
    hidden_ = hidden;
    base_title_ = title;
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMEPAD)) {
        std::fprintf(stderr, "[GenesisRuntime] SDL_Init failed: %s\n", SDL_GetError());
        return false;
    }

    const char* base = SDL_GetBasePath();
    states_dir_ = (base ? std::string(base) : std::string("./")) + "states";

    SDL_WindowFlags flags = hidden_ ? SDL_WINDOW_HIDDEN : SDL_WINDOW_RESIZABLE;
    window_ = SDL_CreateWindow(title.c_str(), 320 * scale, 224 * scale, flags);
    if (!window_) return false;

    renderer_ = SDL_CreateRenderer(window_, nullptr);
    if (!renderer_) return false;

    SDL_SetRenderLogicalPresentation(renderer_, 320, 224, SDL_LOGICAL_PRESENTATION_LETTERBOX);
    texture_ = SDL_CreateTexture(renderer_, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING,
                                 GenesisVDP::kMaxWidth, GenesisVDP::kMaxHeight);
    if (!texture_) return false;
    SDL_SetTextureScaleMode(texture_, SDL_SCALEMODE_NEAREST);

    upscaled_texture_ = SDL_CreateTexture(renderer_, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING,
                                          GenesisVDP::kMaxWidth * 3, GenesisVDP::kMaxHeight * 3);
    if (!upscaled_texture_) return false;
    SDL_SetTextureScaleMode(upscaled_texture_, SDL_SCALEMODE_LINEAR);
    upscaled_buf_.assign(size_t(GenesisVDP::kMaxWidth * 3) * size_t(GenesisVDP::kMaxHeight * 3), 0xFF000000u);
    overlay_buf_.assign(size_t(GenesisVDP::kMaxWidth) * size_t(GenesisVDP::kMaxHeight), 0xFF000000u);
    update_window_title();

    open_first_gamepad();

    if (!hidden_) {
        SDL_AudioSpec spec{};
        spec.format   = SDL_AUDIO_S16;
        spec.channels = 2;
        spec.freq     = GenesisAudio::kSampleRate;
        audio_stream_ = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, nullptr, nullptr);
        if (audio_stream_) {
            SDL_SetAudioStreamFrequencyRatio(audio_stream_, 1.0f);
            SDL_ResumeAudioStreamDevice(audio_stream_);
        }
    }

    last_ticks_ = SDL_GetTicksNS();
    return true;
}

void GenesisRuntime::shutdown() {
    if (gamepad_)          { SDL_CloseGamepad(gamepad_);            gamepad_          = nullptr; gamepad_id_ = 0; }
    if (audio_stream_)     { SDL_DestroyAudioStream(audio_stream_); audio_stream_     = nullptr; }
    if (upscaled_texture_) { SDL_DestroyTexture(upscaled_texture_); upscaled_texture_ = nullptr; }
    if (texture_)          { SDL_DestroyTexture(texture_);          texture_          = nullptr; }
    if (renderer_)         { SDL_DestroyRenderer(renderer_);        renderer_         = nullptr; }
    if (window_)           { SDL_DestroyWindow(window_);            window_           = nullptr; }
    SDL_Quit();
}

void GenesisRuntime::open_first_gamepad() {
    if (gamepad_) return;
    int count = 0;
    SDL_JoystickID* ids = SDL_GetGamepads(&count);
    if (ids) {
        for (int i = 0; i < count; ++i) {
            SDL_Gamepad* gp = SDL_OpenGamepad(ids[i]);
            if (gp) {
                gamepad_ = gp;
                gamepad_id_ = ids[i];
                break;
            }
        }
        SDL_free(ids);
    }
}

void GenesisRuntime::set_upscaled(bool enabled) {
    upscaled_ = enabled;
    update_window_title();
}

void GenesisRuntime::set_fullscreen(bool enabled) {
    fullscreen_ = enabled;
    if (window_ && !hidden_) {
        SDL_SetWindowFullscreen(window_, fullscreen_);
    }
    update_window_title();
}

void GenesisRuntime::set_window_size(int w, int h) {
    if (window_ && !hidden_ && !fullscreen_ && w > 0 && h > 0) {
        SDL_SetWindowSize(window_, w, h);
    }
}

void GenesisRuntime::set_vsync(bool enabled) {
    if (renderer_) {
        SDL_SetRenderVSync(renderer_, enabled ? 1 : 0);
    }
}

void GenesisRuntime::update_window_title() {
    if (!window_) return;
    std::string t = base_title_
                  + (upscaled_ ? " [Upscaled 2x | 4:3 | F2/F5/F11]" : " [Native 320x224 | 4:3 | F2/F5/F11]");
    SDL_SetWindowTitle(window_, t.c_str());
}

void GenesisRuntime::register_function(uint32_t pc, LiftedFn fn) {
    fn_table_[pc & 0xFFFFFFu] = fn;
}

void GenesisRuntime::call(uint32_t pc) {
    if (quit_) return;
    pc &= 0xFFFFFFu;
    auto it = fn_table_.find(pc);
    if (it != fn_table_.end() && it->second) {
        cpu_.pc = pc;
        it->second(cpu_, bus_);
    } else {
        uint32_t saved_sp = cpu_.a[7];
        cpu_.pc = pc;
        m68k::run_until_return(cpu_, bus_, saved_sp, this);
    }
}

void GenesisRuntime::trigger_irq(uint8_t level) {
    if (level <= cpu_.irq_mask() && level != 7 && !(level == 6 && (cpu_.pc == 0x00298Cu || cpu_.pc == 0x00086Cu))) return;
    uint32_t vec_addr = (24u + level) * 4u;
    uint32_t handler  = bus_.read32(vec_addr);
    if (!handler) return;

    uint32_t sp_before_irq = cpu_.a[7];
    uint16_t sr_before_irq = cpu_.sr;
    cpu_.a[7] -= 4u;
    bus_.write32(cpu_.a[7], cpu_.pc);
    cpu_.a[7] -= 2u;
    bus_.write16(cpu_.a[7], cpu_.sr);
    cpu_.sr = (cpu_.sr & ~0x0700u) | (uint16_t(level & 7u) << 8) | 0x2000u;
    call(handler);
    if (cpu_.a[7] != sp_before_irq) {
        cpu_.a[7] = sp_before_irq;
        cpu_.sr   = sr_before_irq;
    }
}

bool GenesisRuntime::poll_events() {
    if (hidden_) return !quit_;
    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
        if (ev.type == SDL_EVENT_QUIT) {
            quit_ = true;
        } else if (ev.type == SDL_EVENT_GAMEPAD_ADDED) {
            if (!gamepad_) {
                SDL_Gamepad* gp = SDL_OpenGamepad(ev.gdevice.which);
                if (gp) { gamepad_ = gp; gamepad_id_ = ev.gdevice.which; }
            }
        } else if (ev.type == SDL_EVENT_GAMEPAD_REMOVED) {
            if (gamepad_ && ev.gdevice.which == gamepad_id_) {
                SDL_CloseGamepad(gamepad_);
                gamepad_ = nullptr;
                gamepad_id_ = 0;
                open_first_gamepad();
            }
        } else if (ev.type == SDL_EVENT_KEY_DOWN && !ev.key.repeat) {
            if (ev.key.scancode == SDL_SCANCODE_F2) {
                toggle_upscaled();
            } else if (ev.key.scancode == SDL_SCANCODE_F5) {
                menu_requested_ = true;
            } else if (ev.key.scancode == SDL_SCANCODE_F11 ||
                       (ev.key.scancode == SDL_SCANCODE_RETURN && (ev.key.mod & SDL_KMOD_ALT))) {
                toggle_fullscreen();
            }
        }
    }
    update_input();
    return !quit_;
}

void GenesisRuntime::update_input() {
    const bool* keys = SDL_GetKeyboardState(nullptr);
    auto& p1 = bus_.pad(0);
    bool alt_held = keys[SDL_SCANCODE_LALT] || keys[SDL_SCANCODE_RALT];

    bool up    = keys[SDL_SCANCODE_UP]    || keys[SDL_SCANCODE_W];
    bool down  = keys[SDL_SCANCODE_DOWN]  || keys[SDL_SCANCODE_S];
    bool left  = keys[SDL_SCANCODE_LEFT]  || keys[SDL_SCANCODE_A];
    bool right = keys[SDL_SCANCODE_RIGHT] || keys[SDL_SCANCODE_D];
    bool btn_a = keys[SDL_SCANCODE_Z]     || keys[SDL_SCANCODE_SPACE];
    bool btn_b = keys[SDL_SCANCODE_X];
    bool btn_c = keys[SDL_SCANCODE_C];
    bool start = keys[SDL_SCANCODE_RETURN] && !alt_held;

    if (gamepad_) {
        constexpr int16_t kDeadzone = 8000;
        int16_t lx = SDL_GetGamepadAxis(gamepad_, SDL_GAMEPAD_AXIS_LEFTX);
        int16_t ly = SDL_GetGamepadAxis(gamepad_, SDL_GAMEPAD_AXIS_LEFTY);

        up    = up    || SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_DPAD_UP)    || (ly < -kDeadzone);
        down  = down  || SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_DPAD_DOWN)  || (ly >  kDeadzone);
        left  = left  || SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_DPAD_LEFT)  || (lx < -kDeadzone);
        right = right || SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_DPAD_RIGHT) || (lx >  kDeadzone);

        btn_c = btn_c || SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_SOUTH); // A / Cross
        btn_b = btn_b || SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_EAST);  // B / Circle
        btn_a = btn_a || SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_WEST);  // X / Square
        start = start || SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_START); // Start / Options

        bool gp_menu = SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_BACK) ||
                       (SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER) &&
                        SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER));
        if (gp_menu && !prev_gp_menu_) {
            menu_requested_ = true;
        }
        prev_gp_menu_ = gp_menu;
    }

    p1.up    = up;
    p1.down  = down;
    p1.left  = left;
    p1.right = right;
    p1.a     = btn_a;
    p1.b     = btn_b;
    p1.c     = btn_c;
    p1.start = start;
}

void GenesisRuntime::render_upscaled_3x(const uint32_t* src, int w, int h) {
    const int dst_stride = GenesisVDP::kMaxWidth * 3;
    auto at = [&](int x, int y) -> uint32_t {
        x = std::clamp(x, 0, w - 1);
        y = std::clamp(y, 0, h - 1);
        return src[y * GenesisVDP::kMaxWidth + x];
    };

    for (int y = 0; y < h; ++y) {
        uint32_t* row0 = &upscaled_buf_[(y * 3 + 0) * dst_stride];
        uint32_t* row1 = &upscaled_buf_[(y * 3 + 1) * dst_stride];
        uint32_t* row2 = &upscaled_buf_[(y * 3 + 2) * dst_stride];
        for (int x = 0; x < w; ++x) {
            uint32_t A = at(x - 1, y - 1);
            uint32_t B = at(x,     y - 1);
            uint32_t C = at(x + 1, y - 1);
            uint32_t D = at(x - 1, y);
            uint32_t E = at(x,     y);
            uint32_t F = at(x + 1, y);
            uint32_t G = at(x - 1, y + 1);
            uint32_t H = at(x,     y + 1);
            uint32_t I = at(x + 1, y + 1);

            uint32_t e0 = E, e1 = E, e2 = E;
            uint32_t e3 = E, e4 = E, e5 = E;
            uint32_t e6 = E, e7 = E, e8 = E;

            if (!colors_close(B, H) && !colors_close(D, F)) {
                bool db = colors_close(D, B);
                bool bf = colors_close(B, F);
                bool dh = colors_close(D, H);
                bool hf = colors_close(H, F);

                if (db) e0 = blend_argb(D, B, 1, 1);
                if (bf) e2 = blend_argb(B, F, 1, 1);
                if (dh) e6 = blend_argb(D, H, 1, 1);
                if (hf) e8 = blend_argb(H, F, 1, 1);

                if ((db && !colors_close(E, C)) || (bf && !colors_close(E, A)))
                    e1 = blend_argb(B, E, 3, 1);
                if ((db && !colors_close(E, G)) || (dh && !colors_close(E, A)))
                    e3 = blend_argb(D, E, 3, 1);
                if ((bf && !colors_close(E, I)) || (hf && !colors_close(E, C)))
                    e5 = blend_argb(F, E, 3, 1);
                if ((dh && !colors_close(E, I)) || (hf && !colors_close(E, G)))
                    e7 = blend_argb(H, E, 3, 1);
            }

            int dx = x * 3;
            row0[dx + 0] = e0; row0[dx + 1] = e1; row0[dx + 2] = e2;
            row1[dx + 0] = e3; row1[dx + 1] = e4; row1[dx + 2] = e5;
            row2[dx + 0] = e6; row2[dx + 1] = e7; row2[dx + 2] = e8;
        }
    }
}

void GenesisRuntime::present_frame(const uint32_t* custom_src) {
    if (hidden_) return;
    int w = bus_.vdp().screen_width();
    int h = bus_.vdp().screen_height();
    const uint32_t* src = custom_src ? custom_src : bus_.vdp().framebuffer();

    if (!upscaled_) {
        SDL_SetRenderLogicalPresentation(renderer_, w, h, SDL_LOGICAL_PRESENTATION_LETTERBOX);
        SDL_Rect rect{0, 0, w, h};
        SDL_UpdateTexture(texture_, &rect, src, GenesisVDP::kMaxWidth * sizeof(uint32_t));
        SDL_RenderClear(renderer_);
        SDL_FRect src_r{0.0f, 0.0f, float(w), float(h)};
        SDL_RenderTexture(renderer_, texture_, &src_r, nullptr);
        SDL_RenderPresent(renderer_);
    } else {
        render_upscaled_3x(src, w, h);
        int uw = w * 3;
        int uh = h * 3;
        SDL_SetRenderLogicalPresentation(renderer_, uw, uh, SDL_LOGICAL_PRESENTATION_LETTERBOX);
        SDL_Rect rect{0, 0, uw, uh};
        SDL_UpdateTexture(upscaled_texture_, &rect, upscaled_buf_.data(), GenesisVDP::kMaxWidth * 3 * sizeof(uint32_t));
        SDL_RenderClear(renderer_);
        SDL_FRect src_r{0.0f, 0.0f, float(uw), float(uh)};
        SDL_RenderTexture(renderer_, upscaled_texture_, &src_r, nullptr);
        SDL_RenderPresent(renderer_);
    }
}

bool GenesisRuntime::save_framebuffer_bmp(const std::string& path) const {
    int w = bus_.vdp().screen_width();
    int h = bus_.vdp().screen_height();
    SDL_Surface* surf = SDL_CreateSurfaceFrom(
        w, h, SDL_PIXELFORMAT_ARGB8888,
        const_cast<uint32_t*>(bus_.vdp().framebuffer()),
        GenesisVDP::kMaxWidth * static_cast<int>(sizeof(uint32_t)));
    if (!surf) return false;
    bool ok = SDL_SaveBMP(surf, path.c_str());
    SDL_DestroySurface(surf);
    return ok;
}

bool GenesisRuntime::save_display_bmp(const std::string& path) {
    if (!upscaled_) return save_framebuffer_bmp(path);
    int w = bus_.vdp().screen_width();
    int h = bus_.vdp().screen_height();
    render_upscaled_3x(bus_.vdp().framebuffer(), w, h);
    SDL_Surface* surf = SDL_CreateSurfaceFrom(
        w * 3, h * 3, SDL_PIXELFORMAT_ARGB8888,
        upscaled_buf_.data(),
        GenesisVDP::kMaxWidth * 3 * static_cast<int>(sizeof(uint32_t)));
    if (!surf) return false;
    bool ok = SDL_SaveBMP(surf, path.c_str());
    SDL_DestroySurface(surf);
    return ok;
}

std::string GenesisRuntime::slot_path(int slot) const {
    int s = std::clamp(slot, 1, kNumSaveSlots);
    return states_dir_ + "/slot_" + std::to_string(s) + ".state";
}

SaveSlotInfo GenesisRuntime::read_slot_info(int slot) const {
    SaveSlotInfo info{};
    std::ifstream in(slot_path(slot), std::ios::binary);
    if (!in.is_open()) return info;
    SaveFileHeader hdr{};
    in.read(reinterpret_cast<char*>(&hdr), sizeof(hdr));
    if (!in || hdr.magic != kStateMagic || hdr.version != kStateVersion) return info;
    info.occupied  = true;
    info.game_mode = hdr.game_mode;
    info.zone      = hdr.zone;
    info.act       = hdr.act;
    info.lives     = hdr.lives;
    info.rings     = hdr.rings;
    info.score     = hdr.score;
    std::memcpy(info.timestamp, hdr.timestamp, sizeof(info.timestamp));
    info.timestamp[sizeof(info.timestamp) - 1] = '\0';
    return info;
}

bool GenesisRuntime::save_slot(int slot) {
    std::error_code ec;
    std::filesystem::create_directories(states_dir_, ec);
    std::ofstream out(slot_path(slot), std::ios::binary | std::ios::trunc);
    if (!out.is_open()) return false;

    SaveFileHeader hdr{};
    hdr.magic     = kStateMagic;
    hdr.version   = kStateVersion;
    hdr.game_mode = bus_.read8(0xFFF600u);
    hdr.zone      = bus_.read8(0xFFFE10u);
    hdr.act       = bus_.read8(0xFFFE11u);
    hdr.lives     = bus_.read8(0xFFFE12u);
    hdr.rings     = bus_.read16(0xFFFE20u);
    hdr.score     = bus_.read32(0xFFFE26u) * 10u;

    std::time_t now = std::time(nullptr);
    std::tm tm_buf{};
#ifdef _WIN32
    localtime_s(&tm_buf, &now);
#else
    localtime_r(&now, &tm_buf);
#endif
    std::snprintf(hdr.timestamp, sizeof(hdr.timestamp), "%04d-%02d-%02d %02d:%02d",
                  tm_buf.tm_year + 1900, tm_buf.tm_mon + 1, tm_buf.tm_mday,
                  tm_buf.tm_hour, tm_buf.tm_min);

    out.write(reinterpret_cast<const char*>(&hdr), sizeof(hdr));
    out.write(reinterpret_cast<const char*>(&cpu_), sizeof(cpu_));
    bus_.save_state(out);
    return bool(out);
}

bool GenesisRuntime::load_slot(int slot) {
    std::ifstream in(slot_path(slot), std::ios::binary);
    if (!in.is_open()) return false;
    SaveFileHeader hdr{};
    in.read(reinterpret_cast<char*>(&hdr), sizeof(hdr));
    if (!in || hdr.magic != kStateMagic || hdr.version != kStateVersion) return false;
    M68kContext tmp_cpu{};
    in.read(reinterpret_cast<char*>(&tmp_cpu), sizeof(tmp_cpu));
    if (!in) return false;
    if (!bus_.load_state(in)) return false;
    cpu_ = tmp_cpu;
    bus_.vdp().render_frame();
    return true;
}

void GenesisRuntime::render_save_menu_overlay(uint32_t* dst, int w, int h, int sel_slot, int sel_action, const std::string& status_msg) const {
    const int stride = GenesisVDP::kMaxWidth;
    std::memcpy(dst, bus_.vdp().framebuffer(), size_t(stride) * size_t(h) * sizeof(uint32_t));

    // Darken full frame slightly
    draw_rect_alpha(dst, stride, w, h, 0, 0, w, h, 0xFF000818u, 5, 10);

    int bw = 304, bh = 186;
    int bx = (w - bw) / 2;
    int by = (h - bh) / 2;

    // Panel background & Sonic-blue border
    draw_rect_alpha(dst, stride, w, h, bx, by, bw, bh, 0xFF0A1432u, 9, 10);
    draw_rect_alpha(dst, stride, w, h, bx, by, bw, 2, 0xFF2888FFu, 1, 1);
    draw_rect_alpha(dst, stride, w, h, bx, by + bh - 2, bw, 2, 0xFF2888FFu, 1, 1);
    draw_rect_alpha(dst, stride, w, h, bx, by, 2, bh, 0xFF2888FFu, 1, 1);
    draw_rect_alpha(dst, stride, w, h, bx + bw - 2, by, 2, bh, 0xFF2888FFu, 1, 1);

    draw_text_5x7(dst, stride, w, h, bx + 10, by + 8, "SAVE / LOAD STATE MENU", 0xFFFFD830u);
    draw_rect_alpha(dst, stride, w, h, bx + 8, by + 18, bw - 16, 1, 0xFF3A5A9Au, 1, 1);

    for (int i = 0; i < kNumSaveSlots; ++i) {
        int ry = by + 24 + i * 26;
        bool selected = (i == sel_slot);
        if (selected) {
            draw_rect_alpha(dst, stride, w, h, bx + 6, ry - 2, bw - 12, 23, 0xFF1E3C78u, 1, 1);
        }

        SaveSlotInfo info = read_slot_info(i + 1);
        char line1[64], line2[64];
        if (info.occupied) {
            std::snprintf(line1, sizeof(line1), "%cSLOT %d: %s ACT %d",
                          selected ? '>' : ' ', i + 1,
                          sonic1_zone_name(info.game_mode, info.zone), int(info.act) + 1);
            std::snprintf(line2, sizeof(line2), "  SCR:%06u RNG:%02u X%u  %s",
                          info.score, unsigned(info.rings), unsigned(info.lives), info.timestamp);
        } else {
            std::snprintf(line1, sizeof(line1), "%cSLOT %d: EMPTY", selected ? '>' : ' ', i + 1);
            line2[0] = '\0';
        }
        draw_text_5x7(dst, stride, w, h, bx + 10, ry, line1, selected ? 0xFFFFFFFFu : 0xFFB8C8E0u);
        if (line2[0]) {
            draw_text_5x7(dst, stride, w, h, bx + 10, ry + 10, line2, selected ? 0xFFFFE060u : 0xFF8AA0C0u);
        }
    }

    // Action buttons: [ SAVE ]  [ LOAD ]
    int ay = by + 156;
    bool save_sel = (sel_action == 0);
    draw_rect_alpha(dst, stride, w, h, bx + 60, ay - 2, 68, 13, save_sel ? 0xFF207828u : 0xFF1A2844u, 1, 1);
    draw_text_5x7(dst, stride, w, h, bx + 72, ay + 1, "[ SAVE ]", save_sel ? 0xFFFFFFFFu : 0xFF90A0B8u);

    draw_rect_alpha(dst, stride, w, h, bx + 168, ay - 2, 68, 13, !save_sel ? 0xFF2058B8u : 0xFF1A2844u, 1, 1);
    draw_text_5x7(dst, stride, w, h, bx + 180, ay + 1, "[ LOAD ]", !save_sel ? 0xFFFFFFFFu : 0xFF90A0B8u);

    std::string footer = status_msg.empty()
        ? "UP/DN:SLOT  LT/RT:ACT  ENTER/A:OK  ESC/B:BACK"
        : status_msg;
    draw_text_5x7(dst, stride, w, h, bx + 10, by + 173, footer, status_msg.empty() ? 0xFF9AB0D0u : 0xFF60FF80u);
}

bool GenesisRuntime::save_menu_overlay_bmp(const std::string& path) {
    int w = bus_.vdp().screen_width();
    int h = bus_.vdp().screen_height();
    render_save_menu_overlay(overlay_buf_.data(), w, h, menu_slot_, menu_action_, "");
    SDL_Surface* surf = SDL_CreateSurfaceFrom(
        w, h, SDL_PIXELFORMAT_ARGB8888,
        overlay_buf_.data(),
        GenesisVDP::kMaxWidth * static_cast<int>(sizeof(uint32_t)));
    if (!surf) return false;
    bool ok = SDL_SaveBMP(surf, path.c_str());
    SDL_DestroySurface(surf);
    return ok;
}

void GenesisRuntime::open_save_menu() {
    if (hidden_) return;
    if (audio_stream_) SDL_PauseAudioStreamDevice(audio_stream_);

    bool open = true;
    std::string status_msg;
    bool prev_up = false, prev_dn = false, prev_lt = false, prev_rt = false, prev_ok = false, prev_back = false;

    while (open && !quit_) {
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_EVENT_QUIT) {
                quit_ = true;
                open = false;
            } else if (ev.type == SDL_EVENT_KEY_DOWN && !ev.key.repeat) {
                switch (ev.key.scancode) {
                    case SDL_SCANCODE_ESCAPE:
                    case SDL_SCANCODE_F5:
                        open = false;
                        break;
                    case SDL_SCANCODE_UP:
                    case SDL_SCANCODE_W:
                        menu_slot_ = (menu_slot_ + kNumSaveSlots - 1) % kNumSaveSlots;
                        status_msg.clear();
                        break;
                    case SDL_SCANCODE_DOWN:
                    case SDL_SCANCODE_S:
                        menu_slot_ = (menu_slot_ + 1) % kNumSaveSlots;
                        status_msg.clear();
                        break;
                    case SDL_SCANCODE_LEFT:
                    case SDL_SCANCODE_A:
                        menu_action_ = 0;
                        status_msg.clear();
                        break;
                    case SDL_SCANCODE_RIGHT:
                    case SDL_SCANCODE_D:
                        menu_action_ = 1;
                        status_msg.clear();
                        break;
                    case SDL_SCANCODE_RETURN:
                    case SDL_SCANCODE_SPACE:
                        if (menu_action_ == 0) {
                            if (save_slot(menu_slot_ + 1)) open = false;
                            else status_msg = "SAVE FAILED!";
                        } else {
                            if (load_slot(menu_slot_ + 1)) open = false;
                            else status_msg = "SLOT IS EMPTY!";
                        }
                        break;
                    default: break;
                }
            }
        }

        if (gamepad_ && open) {
            constexpr int16_t kDz = 12000;
            int16_t lx = SDL_GetGamepadAxis(gamepad_, SDL_GAMEPAD_AXIS_LEFTX);
            int16_t ly = SDL_GetGamepadAxis(gamepad_, SDL_GAMEPAD_AXIS_LEFTY);
            bool g_up   = SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_DPAD_UP)    || (ly < -kDz);
            bool g_dn   = SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_DPAD_DOWN)  || (ly >  kDz);
            bool g_lt   = SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_DPAD_LEFT)  || (lx < -kDz);
            bool g_rt   = SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_DPAD_RIGHT) || (lx >  kDz);
            bool g_ok   = SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_SOUTH);
            bool g_back = SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_EAST) ||
                          SDL_GetGamepadButton(gamepad_, SDL_GAMEPAD_BUTTON_BACK);

            if (g_up && !prev_up)   { menu_slot_ = (menu_slot_ + kNumSaveSlots - 1) % kNumSaveSlots; status_msg.clear(); }
            if (g_dn && !prev_dn)   { menu_slot_ = (menu_slot_ + 1) % kNumSaveSlots; status_msg.clear(); }
            if (g_lt && !prev_lt)   { menu_action_ = 0; status_msg.clear(); }
            if (g_rt && !prev_rt)   { menu_action_ = 1; status_msg.clear(); }
            if (g_back && !prev_back) open = false;
            if (g_ok && !prev_ok) {
                if (menu_action_ == 0) {
                    if (save_slot(menu_slot_ + 1)) open = false;
                    else status_msg = "SAVE FAILED!";
                } else {
                    if (load_slot(menu_slot_ + 1)) open = false;
                    else status_msg = "SLOT IS EMPTY!";
                }
            }
            prev_up = g_up; prev_dn = g_dn; prev_lt = g_lt; prev_rt = g_rt; prev_ok = g_ok; prev_back = g_back;
        }

        int w = bus_.vdp().screen_width();
        int h = bus_.vdp().screen_height();
        render_save_menu_overlay(overlay_buf_.data(), w, h, menu_slot_, menu_action_, status_msg);
        present_frame(overlay_buf_.data());
        SDL_DelayNS(16666667ULL);
    }

    if (audio_stream_) SDL_ResumeAudioStreamDevice(audio_stream_);
    last_ticks_ = SDL_GetTicksNS();
}

void GenesisRuntime::step_frame() {
    if (in_step_) return;
    in_step_ = true;
    bus_.vdp().set_vblank_flag(true);
    if (bus_.vdp().vblank_irq_enabled()) {
        auto _sc = cpu_;
        trigger_irq(6);
        for (int _i = 0; _i < 8; ++_i) cpu_.d[_i] = _sc.d[_i];
        for (int _i = 0; _i < 7; ++_i) cpu_.a[_i] = _sc.a[_i];
        cpu_.pc = _sc.pc;
    }
    bus_.vdp().render_frame();
    present_frame();

    // Drive audio generation directly from SDL_GetAudioStreamQueued() targeting ~4096 stereo frames (16384 bytes)
    if (!hidden_ && audio_stream_) {
        constexpr int kTargetFrames = 4096;
        int queued_frames = SDL_GetAudioStreamQueued(audio_stream_) / 4;
        int needed = std::clamp(kTargetFrames - queued_frames, 512, 1470);
        int16_t pcm[1470 * 2];
        bus_.audio().render_samples(pcm, needed);
        SDL_PutAudioStreamData(audio_stream_, pcm, needed * 2 * int(sizeof(int16_t)));
    } else {
        int16_t pcm[GenesisAudio::kSamplesPerFrame * 2];
        bus_.audio().render_samples(pcm, GenesisAudio::kSamplesPerFrame);
    }

    bus_.vdp().set_vblank_flag(false);
    poll_events();
    if (menu_requested_) {
        menu_requested_ = false;
        open_save_menu();
    }
    ++frame_count_;
    in_step_ = false;
    if (frame_cb_) frame_cb_(*this, frame_count_);

    if (!hidden_) {
        constexpr uint64_t kFrameNs = 16666667ULL;
        uint64_t now = SDL_GetTicksNS();
        if (now - last_ticks_ < kFrameNs) {
            SDL_DelayNS(kFrameNs - (now - last_ticks_));
        }
        last_ticks_ = SDL_GetTicksNS();
    }
}
