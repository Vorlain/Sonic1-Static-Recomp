#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

namespace {

constexpr int kWinW = 960;
constexpr int kWinH = 672;

struct LauncherConfig {
    int resolution_idx = 0; // 0:960x672, 1:1280x896, 2:1600x1120, 3:1920x1080
    int filter_idx     = 0; // 0:Upscaled 2x, 1:Native
    int display_idx    = 0; // 0:Windowed, 1:Fullscreen
    int vsync_idx      = 0; // 0:On, 1:Off
};

constexpr const char* kResLabels[]     = {"960X672", "1280X896", "1600X1120", "1920X1080"};
constexpr const char* kResCli[]        = {"960x672", "1280x896", "1600x1120", "1920x1080"};
constexpr int         kResCount        = 4;
constexpr const char* kFilterLabels[]  = {"UPSCALED 2X", "NATIVE"};
constexpr int         kFilterCount     = 2;
constexpr const char* kDisplayLabels[] = {"WINDOWED", "FULLSCREEN"};
constexpr int         kDisplayCount    = 2;
constexpr const char* kVsyncLabels[]   = {"ON", "OFF"};
constexpr int         kVsyncCount      = 2;

void save_config(const std::string& path, const LauncherConfig& c) {
    std::ofstream out(path, std::ios::trunc);
    if (!out.is_open()) return;
    out << "{\n"
        << "  \"resolution\": \"" << kResCli[std::clamp(c.resolution_idx, 0, kResCount - 1)] << "\",\n"
        << "  \"graphics_filter\": \"" << (c.filter_idx == 0 ? "upscaled" : "native") << "\",\n"
        << "  \"display_mode\": \"" << (c.display_idx == 0 ? "windowed" : "fullscreen") << "\",\n"
        << "  \"vsync\": " << (c.vsync_idx == 0 ? "true" : "false") << "\n"
        << "}\n";
}

void load_config(const std::string& path, LauncherConfig& c) {
    std::ifstream in(path);
    if (!in.is_open()) return;
    std::stringstream ss;
    ss << in.rdbuf();
    std::string s = ss.str();

    auto has = [&](const char* needle) { return s.find(needle) != std::string::npos; };
    for (int i = 0; i < kResCount; ++i) {
        if (has(kResCli[i])) c.resolution_idx = i;
    }
    if (has("\"native\""))        c.filter_idx = 1;
    else if (has("\"upscaled\"")) c.filter_idx = 0;

    if (has("\"fullscreen\""))    c.display_idx = 1;
    else if (has("\"windowed\"")) c.display_idx = 0;

    if (has("\"vsync\": false"))     c.vsync_idx = 1;
    else if (has("\"vsync\": true")) c.vsync_idx = 0;
}

void get_glyph_5x7(char c, uint8_t out[7]) {
    if (c >= 'a' && c <= 'z') c = char(c - 'a' + 'A');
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
        case '!': set(0x04,0x04,0x04,0x04,0x04,0x00,0x04); return;
        case '<': set(0x02,0x04,0x08,0x10,0x08,0x04,0x02); return;
        case '>': set(0x08,0x04,0x02,0x01,0x02,0x04,0x08); return;
        case '&': set(0x0C,0x12,0x14,0x08,0x15,0x12,0x0D); return;
        default:  set(0,0,0,0,0,0,0); return;
    }
}

void draw_text_scaled(uint32_t* fb, int w, int h, int x, int y, int scale, const std::string& text, uint32_t col, uint32_t shadow = 0xFF000000u) {
    int cx = x;
    for (char ch : text) {
        uint8_t g[7];
        get_glyph_5x7(ch, g);
        for (int r = 0; r < 7; ++r) {
            for (int c = 0; c < 5; ++c) {
                if (!(g[r] & (1u << (4 - c)))) continue;
                for (int sy = 0; sy < scale; ++sy) {
                    for (int sx = 0; sx < scale; ++sx) {
                        int px = cx + c * scale + sx;
                        int py = y + r * scale + sy;
                        if (shadow != 0 && px + scale / 2 < w && py + scale / 2 < h && px + scale / 2 >= 0 && py + scale / 2 >= 0) {
                            fb[(py + std::max(1, scale / 2)) * w + (px + std::max(1, scale / 2))] = shadow;
                        }
                    }
                }
            }
        }
        for (int r = 0; r < 7; ++r) {
            for (int c = 0; c < 5; ++c) {
                if (!(g[r] & (1u << (4 - c)))) continue;
                for (int sy = 0; sy < scale; ++sy) {
                    for (int sx = 0; sx < scale; ++sx) {
                        int px = cx + c * scale + sx;
                        int py = y + r * scale + sy;
                        if (px >= 0 && px < w && py >= 0 && py < h) fb[py * w + px] = col;
                    }
                }
            }
        }
        cx += 6 * scale;
    }
}

void fill_rect(uint32_t* fb, int w, int h, int rx, int ry, int rw, int rh, uint32_t col, int alpha_num = 1, int alpha_den = 1) {
    int x0 = std::max(0, rx), y0 = std::max(0, ry);
    int x1 = std::min(w, rx + rw), y1 = std::min(h, ry + rh);
    for (int y = y0; y < y1; ++y) {
        for (int x = x0; x < x1; ++x) {
            if (alpha_num >= alpha_den) {
                fb[y * w + x] = col;
            } else {
                uint32_t d = fb[y * w + x];
                int wb = alpha_den - alpha_num;
                uint32_t r = ((((col >> 16) & 0xFFu) * alpha_num) + (((d >> 16) & 0xFFu) * wb)) / alpha_den;
                uint32_t g = ((((col >> 8) & 0xFFu) * alpha_num) + (((d >> 8) & 0xFFu) * wb)) / alpha_den;
                uint32_t b = (((col & 0xFFu) * alpha_num) + ((d & 0xFFu) * wb)) / alpha_den;
                fb[y * w + x] = 0xFF000000u | (r << 16) | (g << 8) | b;
            }
        }
    }
}

void draw_button(uint32_t* fb, int w, int h, int rx, int ry, int rw, int rh,
                 const std::string& label, uint32_t top_col, uint32_t bot_col, uint32_t border_col, bool hovered) {
    // Drop shadow
    fill_rect(fb, w, h, rx + 4, ry + 4, rw, rh, 0xFF000000u, 6, 10);
    // Vertical gradient fill
    for (int y = 0; y < rh; ++y) {
        int py = ry + y;
        if (py < 0 || py >= h) continue;
        uint32_t r = ((((top_col >> 16) & 0xFFu) * (rh - y)) + (((bot_col >> 16) & 0xFFu) * y)) / rh;
        uint32_t g = ((((top_col >> 8) & 0xFFu) * (rh - y)) + (((bot_col >> 8) & 0xFFu) * y)) / rh;
        uint32_t b = (((top_col & 0xFFu) * (rh - y)) + ((bot_col & 0xFFu) * y)) / rh;
        if (hovered) {
            r = std::min(255u, r + 32u);
            g = std::min(255u, g + 32u);
            b = std::min(255u, b + 32u);
        }
        uint32_t c = 0xFF000000u | (r << 16) | (g << 8) | b;
        fill_rect(fb, w, h, rx, py, rw, 1, c);
    }
    // Crisp 3px gold/white border
    uint32_t bc = hovered ? 0xFFFFFFFFu : border_col;
    fill_rect(fb, w, h, rx, ry, rw, 3, bc);
    fill_rect(fb, w, h, rx, ry + rh - 3, rw, 3, bc);
    fill_rect(fb, w, h, rx, ry, 3, rh, bc);
    fill_rect(fb, w, h, rx + rw - 3, ry, 3, rh, bc);

    int scale = 3;
    int tw = int(label.size()) * 6 * scale - scale;
    int th = 7 * scale;
    draw_text_scaled(fb, w, h, rx + (rw - tw) / 2, ry + (rh - th) / 2, scale, label, 0xFFFFFFFFu);
}

bool hit_rect(int mx, int my, int rx, int ry, int rw, int rh) {
    return mx >= rx && mx < rx + rw && my >= ry && my < ry + rh;
}

bool save_argb_bmp(const std::string& path, const uint32_t* fb, int w, int h) {
    SDL_Surface* surf = SDL_CreateSurfaceFrom(w, h, SDL_PIXELFORMAT_ARGB8888, const_cast<uint32_t*>(fb), w * 4);
    if (!surf) return false;
    bool ok = SDL_SaveBMP(surf, path.c_str());
    SDL_DestroySurface(surf);
    return ok;
}

void launch_game(const std::string& root_dir, const LauncherConfig& cfg) {
    std::string exe = std::filesystem::exists(root_dir + "Sonic1_Recomp.exe") ? (root_dir + "Sonic1_Recomp.exe") : (root_dir + "build\\Sonic1_Recomp.exe");
    std::string args = "\"" + exe + "\"";
    args += " --res=" + std::string(kResCli[std::clamp(cfg.resolution_idx, 0, kResCount - 1)]);
    args += (cfg.filter_idx == 0) ? " --upscaled" : " --native";
    if (cfg.display_idx == 1) args += " --fullscreen";
    args += (cfg.vsync_idx == 0) ? " --vsync=on" : " --vsync=off";

#ifdef _WIN32
    STARTUPINFOA si{};
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi{};
    std::vector<char> cmd(args.begin(), args.end());
    cmd.push_back('\0');
    if (CreateProcessA(exe.c_str(), cmd.data(), nullptr, nullptr, FALSE, 0, nullptr, root_dir.c_str(), &si, &pi)) {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    }
#endif
}

} // namespace

int main(int argc, char** argv) {
    bool hidden_test = false;
    std::string out_dir = ".";
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--hidden-test") == 0) hidden_test = true;
        else if (std::strcmp(argv[i], "--out-dir") == 0 && i + 1 < argc) out_dir = argv[++i];
    }

    if (!SDL_Init(SDL_INIT_VIDEO)) return 1;

    const char* base = SDL_GetBasePath();
    std::string root_dir = base ? base : ".\\";
    // If launched from build/, step up to project root
    if (!std::filesystem::exists(root_dir + "assets\\title_bg.bmp") &&
        std::filesystem::exists(root_dir + "..\\assets\\title_bg.bmp")) {
        root_dir += "..\\";
    }

    std::string cfg_path = root_dir + "launcher_config.json";
    LauncherConfig cfg;
    load_config(cfg_path, cfg);

    // Load clean viewport-only Title Screen BMP (960x672)
    std::vector<uint32_t> bg_pixels(size_t(kWinW) * size_t(kWinH), 0xFF001080u);
    if (SDL_Surface* raw = SDL_LoadBMP((root_dir + "assets\\title_bg.bmp").c_str())) {
        SDL_Surface* conv = SDL_ConvertSurface(raw, SDL_PIXELFORMAT_ARGB8888);
        SDL_DestroySurface(raw);
        if (conv) {
            int cw = std::min(kWinW, conv->w);
            int ch = std::min(kWinH, conv->h);
            for (int y = 0; y < ch; ++y) {
                const uint32_t* srow = reinterpret_cast<const uint32_t*>(
                    static_cast<const uint8_t*>(conv->pixels) + y * conv->pitch);
                std::memcpy(&bg_pixels[y * kWinW], srow, size_t(cw) * sizeof(uint32_t));
            }
            SDL_DestroySurface(conv);
        }
    }

    SDL_WindowFlags flags = hidden_test ? SDL_WINDOW_HIDDEN : 0;
    SDL_Window* win = SDL_CreateWindow("Sonic the Hedgehog (1991) - Launcher", kWinW, kWinH, flags);
    if (!win) { SDL_Quit(); return 1; }
    SDL_Renderer* ren = SDL_CreateRenderer(win, nullptr);
    SDL_Texture* tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, kWinW, kWinH);

    std::vector<uint32_t> fb(size_t(kWinW) * size_t(kWinH));

    // Layout: PLAY + BUILD centered horizontally underneath the red SONIC THE HEDGEHOG ribbon,
    // with OPTIONS centered directly underneath PLAY and BUILD.
    const int play_x = 300, play_y = 504, play_w = 172, play_h = 52;
    const int bld_x  = 488, bld_y  = 504, bld_w  = 172, bld_h  = 52;
    const int opt_x  = 300, opt_y  = 570, opt_w  = 360, opt_h  = 46;

    bool show_options = false;
    int opt_sel = 0;
    int mx = -1, my = -1;
    std::atomic<bool> building{false};
    std::mutex status_mtx;
    std::string build_status;
    std::thread build_thread;

    auto start_build = [&]() {
        if (building.load()) return;
        if (build_thread.joinable()) build_thread.join();
        building.store(true);
        {
            std::lock_guard<std::mutex> lk(status_mtx);
            build_status = "BUILDING SONIC1_RECOMP...";
        }
        build_thread = std::thread([root_dir, &building, &status_mtx, &build_status]() {
            int rc = -1;
#ifdef _WIN32
            if (std::filesystem::exists(root_dir + "CMakeLists.txt")) {
                std::string cmd = "cmd.exe /c cmake --build \"" + root_dir + "build\" -j";
                std::vector<char> cbuf(cmd.begin(), cmd.end()); cbuf.push_back('\0');
                STARTUPINFOA si{}; si.cb = sizeof(si); PROCESS_INFORMATION pi{};
                if (CreateProcessA(nullptr, cbuf.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, root_dir.c_str(), &si, &pi)) {
                    WaitForSingleObject(pi.hProcess, INFINITE);
                    DWORD code = 1; GetExitCodeProcess(pi.hProcess, &code); rc = int(code);
                    CloseHandle(pi.hThread); CloseHandle(pi.hProcess);
                }
            }
            if (rc != 0 && std::filesystem::exists(root_dir + "Sonic1_AutoBuilder.exe")) {
                std::string ab = "\"" + root_dir + "Sonic1_AutoBuilder.exe\"";
                std::vector<char> abuf(ab.begin(), ab.end()); abuf.push_back('\0');
                STARTUPINFOA si{}; si.cb = sizeof(si); PROCESS_INFORMATION pi{};
                if (CreateProcessA(nullptr, abuf.data(), nullptr, nullptr, FALSE, 0, nullptr, root_dir.c_str(), &si, &pi)) {
                    WaitForSingleObject(pi.hProcess, INFINITE);
                    DWORD code = 1; GetExitCodeProcess(pi.hProcess, &code); rc = int(code);
                    CloseHandle(pi.hThread); CloseHandle(pi.hProcess);
                }
            }
#endif
            {
                std::lock_guard<std::mutex> lk(status_mtx);
                build_status = (rc == 0) ? "BUILD SUCCEEDED!" : "BUILD FAILED!";
            }
            building.store(false);
        });
    };

    auto render_ui = [&](bool options_mode) {
        std::memcpy(fb.data(), bg_pixels.data(), fb.size() * sizeof(uint32_t));

        if (!options_mode) {
            draw_button(fb.data(), kWinW, kWinH, play_x, play_y, play_w, play_h,
                        "PLAY", 0xFF1888FFu, 0xFF0038B8u, 0xFFFFD830u,
                        hit_rect(mx, my, play_x, play_y, play_w, play_h));
            draw_button(fb.data(), kWinW, kWinH, bld_x, bld_y, bld_w, bld_h,
                        building.load() ? "BUILD..." : "BUILD", 0xFFE83820u, 0xFF981008u, 0xFFFFD830u,
                        hit_rect(mx, my, bld_x, bld_y, bld_w, bld_h));
            draw_button(fb.data(), kWinW, kWinH, opt_x, opt_y, opt_w, opt_h,
                        "OPTIONS", 0xFF1848A8u, 0xFF0A2060u, 0xFFFFD830u,
                        hit_rect(mx, my, opt_x, opt_y, opt_w, opt_h));

            std::string st;
            {
                std::lock_guard<std::mutex> lk(status_mtx);
                st = build_status;
            }
            if (!st.empty()) {
                fill_rect(fb.data(), kWinW, kWinH, 64, 628, 420, 28, 0xFF081430u, 8, 10);
                uint32_t sc = (st.find("FAILED") != std::string::npos) ? 0xFFFF6060u : 0xFF60FF80u;
                draw_text_scaled(fb.data(), kWinW, kWinH, 76, 635, 2, st, sc);
            }
        } else {
            // Sonic-themed Options Window overlay (4:3 Authentic)
            fill_rect(fb.data(), kWinW, kWinH, 0, 0, kWinW, kWinH, 0xFF000818u, 6, 10);
            const int px = 160, py = 114, pw = 640, ph = 444;
            fill_rect(fb.data(), kWinW, kWinH, px, py, pw, ph, 0xFF0A1840u, 9, 10);
            fill_rect(fb.data(), kWinW, kWinH, px, py, pw, 4, 0xFFFFD830u);
            fill_rect(fb.data(), kWinW, kWinH, px, py + ph - 4, pw, 4, 0xFFFFD830u);
            fill_rect(fb.data(), kWinW, kWinH, px, py, 4, ph, 0xFFFFD830u);
            fill_rect(fb.data(), kWinW, kWinH, px + pw - 4, py, 4, ph, 0xFFFFD830u);

            // Header bar
            fill_rect(fb.data(), kWinW, kWinH, px + 4, py + 4, pw - 8, 56, 0xFF0040C0u);
            draw_text_scaled(fb.data(), kWinW, kWinH, px + 32, py + 18, 4, "SONIC 1 OPTIONS", 0xFFFFD830u);

            const char* names[4] = {
                "RESOLUTION", "GRAPHICS FILTER", "DISPLAY MODE", "V-SYNC"
            };
            const char* vals[4] = {
                kResLabels[cfg.resolution_idx],
                kFilterLabels[cfg.filter_idx],
                kDisplayLabels[cfg.display_idx],
                kVsyncLabels[cfg.vsync_idx]
            };

            for (int i = 0; i < 4; ++i) {
                int ry = py + 86 + i * 66;
                bool hov = (i == opt_sel) || hit_rect(mx, my, px + 24, ry, pw - 48, 52);
                fill_rect(fb.data(), kWinW, kWinH, px + 24, ry, pw - 48, 52,
                          hov ? 0xFF1A3A88u : 0xFF102254u);
                draw_text_scaled(fb.data(), kWinW, kWinH, px + 40, ry + 15, 3, names[i], 0xFFE0ECFFu);
                std::string vstr = std::string("< ") + vals[i] + " >";
                draw_text_scaled(fb.data(), kWinW, kWinH, px + 336, ry + 15, 3, vstr, 0xFFFFE040u);
            }

            draw_button(fb.data(), kWinW, kWinH, px + 180, py + 366, 280, 52,
                        "SAVE & BACK", 0xFF188838u, 0xFF0C5420u, 0xFFFFD830u,
                        hit_rect(mx, my, px + 180, py + 366, 280, 52));
        }
    };

    if (hidden_test) {
        save_config(cfg_path, cfg);
        LauncherConfig reload_cfg;
        load_config(cfg_path, reload_cfg);
        render_ui(false);
        save_argb_bmp(out_dir + "/launcher_main.bmp", fb.data(), kWinW, kWinH);
        render_ui(true);
        save_argb_bmp(out_dir + "/launcher_options.bmp", fb.data(), kWinW, kWinH);
        std::printf("[LAUNCHER_TEST] Saved launcher_main.bmp + launcher_options.bmp (cfg ok=%d)\n",
                    (reload_cfg.resolution_idx == cfg.resolution_idx && reload_cfg.filter_idx == cfg.filter_idx) ? 1 : 0);
        SDL_DestroyTexture(tex);
        SDL_DestroyRenderer(ren);
        SDL_DestroyWindow(win);
        SDL_Quit();
        return 0;
    }

    auto cycle_option = [&](int row, int dir) {
        if (row == 0) cfg.resolution_idx = (cfg.resolution_idx + dir + kResCount) % kResCount;
        else if (row == 1) cfg.filter_idx = (cfg.filter_idx + dir + kFilterCount) % kFilterCount;
        else if (row == 2) cfg.display_idx = (cfg.display_idx + dir + kDisplayCount) % kDisplayCount;
        else if (row == 3) cfg.vsync_idx = (cfg.vsync_idx + dir + kVsyncCount) % kVsyncCount;
    };

    bool running = true;
    while (running) {
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_EVENT_QUIT) {
                running = false;
            } else if (ev.type == SDL_EVENT_MOUSE_MOTION) {
                mx = int(ev.motion.x);
                my = int(ev.motion.y);
            } else if (ev.type == SDL_EVENT_MOUSE_BUTTON_DOWN && ev.button.button == SDL_BUTTON_LEFT) {
                mx = int(ev.button.x);
                my = int(ev.button.y);
                if (!show_options) {
                    if (hit_rect(mx, my, play_x, play_y, play_w, play_h)) {
                        save_config(cfg_path, cfg);
                        launch_game(root_dir, cfg);
                    } else if (hit_rect(mx, my, bld_x, bld_y, bld_w, bld_h)) {
                        start_build();
                    } else if (hit_rect(mx, my, opt_x, opt_y, opt_w, opt_h)) {
                        show_options = true;
                    }
                } else {
                    const int px = 160, py = 114, pw = 640;
                    for (int i = 0; i < 4; ++i) {
                        int ry = py + 86 + i * 66;
                        if (hit_rect(mx, my, px + 24, ry, pw - 48, 52)) {
                            opt_sel = i;
                            cycle_option(i, (mx < px + 460) ? -1 : 1);
                        }
                    }
                    if (hit_rect(mx, my, px + 180, py + 366, 280, 52)) {
                        save_config(cfg_path, cfg);
                        show_options = false;
                    }
                }
            } else if (ev.type == SDL_EVENT_KEY_DOWN && !ev.key.repeat) {
                if (show_options) {
                    if (ev.key.scancode == SDL_SCANCODE_ESCAPE) { save_config(cfg_path, cfg); show_options = false; }
                    else if (ev.key.scancode == SDL_SCANCODE_UP)    opt_sel = (opt_sel + 3) % 4;
                    else if (ev.key.scancode == SDL_SCANCODE_DOWN)  opt_sel = (opt_sel + 1) % 4;
                    else if (ev.key.scancode == SDL_SCANCODE_LEFT)  cycle_option(opt_sel, -1);
                    else if (ev.key.scancode == SDL_SCANCODE_RIGHT) cycle_option(opt_sel, 1);
                    else if (ev.key.scancode == SDL_SCANCODE_RETURN) { save_config(cfg_path, cfg); show_options = false; }
                } else {
                    if (ev.key.scancode == SDL_SCANCODE_ESCAPE) running = false;
                    else if (ev.key.scancode == SDL_SCANCODE_RETURN) { save_config(cfg_path, cfg); launch_game(root_dir, cfg); }
                }
            }
        }

        render_ui(show_options);
        SDL_UpdateTexture(tex, nullptr, fb.data(), kWinW * 4);
        SDL_RenderClear(ren);
        SDL_RenderTexture(ren, tex, nullptr, nullptr);
        SDL_RenderPresent(ren);
        SDL_Delay(16);
    }

    if (build_thread.joinable()) build_thread.join();
    SDL_DestroyTexture(tex);
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
