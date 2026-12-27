#pragma once
#include "genesis/m68k_ctx.h"
#include "genesis/genesis_bus.h"
#include <SDL3/SDL.h>
#include <array>
#include <cstdint>
#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

struct SaveSlotInfo {
    bool     occupied  = false;
    uint8_t  game_mode = 0;
    uint8_t  zone      = 0;
    uint8_t  act       = 0;
    uint8_t  lives     = 0;
    uint16_t rings     = 0;
    uint32_t score     = 0;
    char     timestamp[24]{};
};

class GenesisRuntime {
public:
    using LiftedFn = void (*)(M68kContext&, GenesisBus&);

    bool init(const std::string& title = "Genesis Recomp (SDL3)", int scale = 3, bool hidden = false);
    void shutdown();

    void register_function(uint32_t pc, LiftedFn fn);
    void call(uint32_t pc);
    void trigger_irq(uint8_t level);

    // Called by lifted code on VBlank wait loops or end-of-frame sync
    void step_frame();
    bool poll_events();

    using FrameCallback = std::function<void(GenesisRuntime&, uint64_t)>;
    void set_frame_callback(FrameCallback cb) { frame_cb_ = std::move(cb); }
    void request_quit() { quit_ = true; }
    bool save_framebuffer_bmp(const std::string& path) const;
    bool save_display_bmp(const std::string& path);
    bool save_menu_overlay_bmp(const std::string& path);

    // Display toggles (F2: Upscaled, F11/Alt+Enter: Fullscreen)
    void set_upscaled(bool enabled);
    bool is_upscaled() const { return upscaled_; }
    void toggle_upscaled() { set_upscaled(!upscaled_); }

    void set_fullscreen(bool enabled);
    bool is_fullscreen() const { return fullscreen_; }
    void toggle_fullscreen() { set_fullscreen(!fullscreen_); }

    void set_window_size(int w, int h);
    void set_vsync(bool enabled);

    // Save / Load States (F5 menu, 5 slots in <exe_dir>/states/slot_<1..5>.state)
    static constexpr int kNumSaveSlots = 5;
    std::string slot_path(int slot) const;
    SaveSlotInfo read_slot_info(int slot) const;
    bool save_slot(int slot);
    bool load_slot(int slot);
    void open_save_menu();

    M68kContext& cpu() { return cpu_; }
    GenesisBus& bus() { return bus_; }
    uint64_t frame_count() const { return frame_count_; }
    bool quit_requested() const { return quit_; }

private:
    void update_input();
    void present_frame(const uint32_t* custom_src = nullptr);
    void render_upscaled_3x(const uint32_t* src, int w, int h);
    void update_window_title();
    void open_first_gamepad();
    void render_save_menu_overlay(uint32_t* dst, int w, int h, int sel_slot, int sel_action, const std::string& status_msg) const;

    M68kContext cpu_{};
    GenesisBus  bus_{};
    std::unordered_map<uint32_t, LiftedFn> fn_table_;
    FrameCallback frame_cb_;

    std::string      base_title_;
    std::string      states_dir_;
    SDL_Window*      window_           = nullptr;
    SDL_Renderer*    renderer_         = nullptr;
    SDL_Texture*     texture_          = nullptr;
    SDL_Texture*     upscaled_texture_ = nullptr;
    SDL_AudioStream* audio_stream_     = nullptr;
    SDL_Gamepad*     gamepad_          = nullptr;
    SDL_JoystickID   gamepad_id_       = 0;

    std::vector<uint32_t> upscaled_buf_;
    std::vector<uint32_t> overlay_buf_;
    uint64_t      frame_count_    = 0;
    uint64_t      last_ticks_     = 0;
    bool          hidden_         = false;
    bool          upscaled_       = false;
    bool          fullscreen_     = false;
    bool          in_step_        = false;
    bool          quit_           = false;
    bool          menu_requested_ = false;
    bool          audio_primed_   = false;
    bool          prev_gp_menu_   = false;
    int           menu_slot_      = 0; // 0..4
    int           menu_action_    = 0; // 0=SAVE, 1=LOAD
};
