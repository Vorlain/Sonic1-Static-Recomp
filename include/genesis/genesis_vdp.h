#pragma once
#include <array>
#include <cstdint>
#include <functional>
#include <iosfwd>

class GenesisBus;

class GenesisVDP {
public:
    static constexpr int kMaxWidth  = 320;
    static constexpr int kMaxHeight = 240;

    void reset();
    void attach_bus(GenesisBus* bus) { bus_ = bus; }

    uint16_t read_data();
    uint16_t read_control();
    uint16_t read_hv_counter() const;

    void write_data(uint16_t val);
    void write_control(uint16_t val);

    void render_frame();
    const uint32_t* framebuffer() const { return fb_.data(); }

    int screen_width() const { return (regs_[12] & 0x01) ? 320 : 256; }
    int screen_height() const { return (regs_[1] & 0x08) ? 240 : 224; }

    bool display_enabled() const { return (regs_[1] & 0x40) != 0; }
    bool vblank_irq_enabled() const { return (regs_[1] & 0x20) != 0; }
    bool hblank_irq_enabled() const { return (regs_[0] & 0x10) != 0; }
    uint8_t hblank_interval() const { return regs_[10]; }

    void set_vblank_flag(bool v);
    void set_scanline(uint16_t line) { scanline_ = line; }

    // Direct accessors for tools/debug
    uint8_t* vram() { return vram_.data(); }
    uint16_t* cram() { return cram_.data(); }
    uint16_t* vsram() { return vsram_.data(); }
    void set_auto_inc(uint8_t inc) { regs_[15] = inc; }

    void save_state(std::ostream& out) const;
    bool load_state(std::istream& in);

private:
    void execute_dma(uint16_t fill_data = 0, bool has_fill = false);
    uint32_t cram_to_argb(uint16_t entry) const;
    void draw_plane(bool is_plane_b, int line, bool high_prio_pass);
    void eval_sprites_line(int line, uint32_t* spr_color, bool* spr_prio, bool* spr_filled);

    GenesisBus* bus_ = nullptr;
    std::array<uint8_t,  0x10000> vram_{};
    std::array<uint16_t, 64>      cram_{};
    std::array<uint16_t, 40>      vsram_{};
    std::array<uint8_t,  24>      regs_{};
    std::array<uint32_t, kMaxWidth * kMaxHeight> fb_{};

    uint8_t  cd_ = 0;        // 6-bit command code (CD0..CD5)
    uint32_t addr_ = 0;      // 17-bit VDP address register
    bool     cmd_pending_ = false;
    uint16_t cmd_latch_ = 0;
    uint16_t status_ = 0x3400; // FIFO empty, NTSC
    uint16_t scanline_ = 0;
};
