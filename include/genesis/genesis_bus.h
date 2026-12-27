#pragma once
#include "genesis/genesis_vdp.h"
#include "genesis/genesis_audio.h"
#include <array>
#include <cstdint>
#include <iosfwd>
#include <string>
#include <vector>

struct GenesisPadState {
    bool up = false, down = false, left = false, right = false;
    bool a = false, b = false, c = false, start = false;
    bool x = false, y = false, z = false, mode = false;
};

class GenesisBus {
public:
    bool load_rom(const std::string& path);
    void load_rom_bytes(const std::vector<uint8_t>& data);
    void reset();

    uint8_t  read8(uint32_t addr);
    uint16_t read16(uint32_t addr);
    uint32_t read32(uint32_t addr);

    void write8(uint32_t addr, uint8_t val);
    void write16(uint32_t addr, uint16_t val);
    void write32(uint32_t addr, uint32_t val);

    GenesisVDP& vdp() { return vdp_; }
    const GenesisVDP& vdp() const { return vdp_; }

    GenesisAudio& audio() { return audio_; }
    const GenesisAudio& audio() const { return audio_; }

    GenesisPadState& pad(int idx) { return pads_[idx & 1]; }
    uint8_t* work_ram() { return wram_.data(); }
    const std::vector<uint8_t>& rom() const { return rom_; }

    void save_state(std::ostream& out) const;
    bool load_state(std::istream& in);

private:
    uint8_t read_pad_port(int idx);

    std::vector<uint8_t> rom_;
    std::array<uint8_t, 0x10000> wram_{}; // 64 KB 68000 Work RAM
    std::array<uint8_t, 0x2000>  zram_{}; // 8 KB Z80 RAM
    std::array<uint8_t, 0x10000> sram_{}; // 64 KB Battery SRAM

    GenesisVDP vdp_;
    GenesisAudio audio_;
    GenesisPadState pads_[2]{};
    uint8_t pad_ctrl_[2]{};
    uint8_t pad_data_[2]{0x7F, 0x7F};
    uint8_t pad_counter_[2]{};
    bool z80_bus_req_ = false;
    bool z80_reset_ = false;
    bool sram_enabled_ = false;
};
