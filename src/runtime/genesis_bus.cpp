#include "genesis/genesis_bus.h"
#include <fstream>
#include <cstdio>
#include <iterator>

bool GenesisBus::load_rom(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    if (!f.is_open()) return false;
    std::vector<uint8_t> data((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
    load_rom_bytes(data);
    return true;
}

void GenesisBus::load_rom_bytes(const std::vector<uint8_t>& data) {
    rom_ = data;
    if (rom_.size() < 0x400000u) rom_.resize(0x400000u, 0);
    reset();
}

void GenesisBus::reset() {
    wram_.fill(0);
    zram_.fill(0);
    vdp_.attach_bus(this);
    vdp_.reset();
    audio_.reset();
    pad_ctrl_[0] = pad_ctrl_[1] = 0;
    pad_data_[0] = pad_data_[1] = 0x7F;
    pad_counter_[0] = pad_counter_[1] = 0;
    z80_bus_req_ = false;
    z80_reset_ = false;
    sram_enabled_ = false;
}

uint8_t GenesisBus::read_pad_port(int idx) {
    const auto& p = pads_[idx & 1];
    bool th = (pad_data_[idx & 1] & 0x40u) != 0;
    uint8_t val = th ? 0x40u : 0x00u;
    if (!p.up)   val |= 0x01u;
    if (!p.down) val |= 0x02u;
    if (th) {
        if (!p.left)  val |= 0x04u;
        if (!p.right) val |= 0x08u;
        if (!p.b)     val |= 0x10u;
        if (!p.c)     val |= 0x20u;
    } else {
        if (!p.a)     val |= 0x10u;
        if (!p.start) val |= 0x20u;
    }
    return val;
}

uint8_t GenesisBus::read8(uint32_t addr) {
    addr &= 0xFFFFFFu;
    if (addr < 0x400000u) {
        if (sram_enabled_ && addr >= 0x200000u && addr < 0x210000u) return sram_[addr & 0xFFFFu];
        return (addr < rom_.size()) ? rom_[addr] : 0;
    }
    if (addr >= 0xE00000u) return wram_[addr & 0xFFFFu];
    if (addr >= 0xA00000u && addr < 0xA02000u) return zram_[addr & 0x1FFFu];
    if (addr >= 0xA04000u && addr <= 0xA04003u) return audio_.ym_read_status();
    if (addr >= 0xA10000u && addr <= 0xA1001Fu) {
        switch (addr & 0x1Eu) {
            case 0x00: return 0xA0u;
            case 0x02: return read_pad_port(0);
            case 0x04: return read_pad_port(1);
            case 0x08: return pad_ctrl_[0];
            case 0x0A: return pad_ctrl_[1];
            default:   return 0x00u;
        }
    }
    if (addr == 0xA11100u) return z80_bus_req_ ? 0x00u : 0x01u;
    if (addr >= 0xC00000u && addr <= 0xC0001Fu) {
        uint16_t w = read16(addr & ~1u);
        return (addr & 1u) ? uint8_t(w & 0xFFu) : uint8_t(w >> 8);
    }
    return 0;
}

uint16_t GenesisBus::read16(uint32_t addr) {
    addr &= 0xFFFFFEu;
    if (addr >= 0xC00000u && addr <= 0xC0001Fu) {
        switch (addr & 0x1Eu) {
            case 0x00: case 0x02: return vdp_.read_data();
            case 0x04: case 0x06: return vdp_.read_control();
            case 0x08: case 0x0A: return vdp_.read_hv_counter();
            default: return 0xFFFFu;
        }
    }
    return (uint16_t(read8(addr)) << 8) | read8(addr + 1u);
}

uint32_t GenesisBus::read32(uint32_t addr) {
    return (uint32_t(read16(addr)) << 16) | read16(addr + 2u);
}

void GenesisBus::write8(uint32_t addr, uint8_t val) {
    addr &= 0xFFFFFFu;
    if (addr >= 0xE00000u) { wram_[addr & 0xFFFFu] = val; return; }
    if (addr >= 0x200000u && addr < 0x210000u && sram_enabled_) { sram_[addr & 0xFFFFu] = val; return; }
    if (addr >= 0xA00000u && addr < 0xA02000u) {
        uint32_t zoff = addr & 0x1FFFu;
        zram_[zoff] = val;
        if (zoff == 0x1FFFu && (val & 0x80u)) {
            audio_.trigger_z80_dac(val, rom_.data(), rom_.size());
            zram_[0x1FFFu] = 0;
        }
        return;
    }
    if (addr >= 0xA04000u && addr <= 0xA04003u) {
        audio_.ym_write(addr & 3u, val);
        return;
    }
    if (addr >= 0xA10000u && addr <= 0xA1001Fu) {
        switch (addr & 0x1Eu) {
            case 0x02: pad_data_[0] = val; break;
            case 0x04: pad_data_[1] = val; break;
            case 0x08: pad_ctrl_[0] = val; break;
            case 0x0A: pad_ctrl_[1] = val; break;
        }
        return;
    }
    if (addr == 0xA11100u) { z80_bus_req_ = (val & 1u) != 0; return; }
    if (addr == 0xA11200u) { z80_reset_   = (val & 1u) != 0; return; }
    if (addr == 0xA130F1u) { sram_enabled_ = (val & 1u) != 0; return; }
    if (addr >= 0xC00000u && addr <= 0xC0001Fu) {
        if (addr >= 0xC00010u && (addr & 1u)) {
            audio_.psg_write(val);
            return;
        }
        write16(addr & ~1u, (uint16_t(val) << 8) | val);
    }
}

void GenesisBus::write16(uint32_t addr, uint16_t val) {
    addr &= 0xFFFFFEu;
    if (addr >= 0xC00000u && addr <= 0xC0001Fu) {
        switch (addr & 0x1Eu) {
            case 0x00: case 0x02: vdp_.write_data(val); break;
            case 0x04: case 0x06: vdp_.write_control(val); break;
            case 0x10: case 0x12: case 0x14: case 0x16: audio_.psg_write(uint8_t(val & 0xFFu)); break;
        }
        return;
    }
    write8(addr, uint8_t(val >> 8));
    write8(addr + 1u, uint8_t(val & 0xFFu));
}

void GenesisBus::write32(uint32_t addr, uint32_t val) {
    write16(addr, uint16_t(val >> 16));
    write16(addr + 2u, uint16_t(val & 0xFFFFu));
}

void GenesisBus::save_state(std::ostream& out) const {
    out.write(reinterpret_cast<const char*>(wram_.data()), wram_.size());
    out.write(reinterpret_cast<const char*>(zram_.data()), zram_.size());
    out.write(reinterpret_cast<const char*>(sram_.data()), sram_.size());
    out.write(reinterpret_cast<const char*>(pad_ctrl_), sizeof(pad_ctrl_));
    out.write(reinterpret_cast<const char*>(pad_data_), sizeof(pad_data_));
    out.write(reinterpret_cast<const char*>(pad_counter_), sizeof(pad_counter_));
    out.write(reinterpret_cast<const char*>(&z80_bus_req_), sizeof(z80_bus_req_));
    out.write(reinterpret_cast<const char*>(&z80_reset_), sizeof(z80_reset_));
    out.write(reinterpret_cast<const char*>(&sram_enabled_), sizeof(sram_enabled_));
    vdp_.save_state(out);
    audio_.save_state(out);
}

bool GenesisBus::load_state(std::istream& in) {
    in.read(reinterpret_cast<char*>(wram_.data()), wram_.size());
    in.read(reinterpret_cast<char*>(zram_.data()), zram_.size());
    in.read(reinterpret_cast<char*>(sram_.data()), sram_.size());
    in.read(reinterpret_cast<char*>(pad_ctrl_), sizeof(pad_ctrl_));
    in.read(reinterpret_cast<char*>(pad_data_), sizeof(pad_data_));
    in.read(reinterpret_cast<char*>(pad_counter_), sizeof(pad_counter_));
    in.read(reinterpret_cast<char*>(&z80_bus_req_), sizeof(z80_bus_req_));
    in.read(reinterpret_cast<char*>(&z80_reset_), sizeof(z80_reset_));
    in.read(reinterpret_cast<char*>(&sram_enabled_), sizeof(sram_enabled_));
    if (!vdp_.load_state(in)) return false;
    if (!audio_.load_state(in)) return false;
    return bool(in);
}





