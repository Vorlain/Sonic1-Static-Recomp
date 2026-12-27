#pragma once
#include <cstdint>
#include <cstring>

struct M68kContext {
    uint32_t d[8]{};
    uint32_t a[8]{}; // a[7] = USP/SSP
    uint32_t pc = 0;
    uint16_t sr = 0x2700; // Supervisor mode, interrupts masked

    // SR condition flags: Bit 4=X, 3=N, 2=Z, 1=V, 0=C
    bool flag_c() const { return (sr & 0x01u) != 0; }
    bool flag_v() const { return (sr & 0x02u) != 0; }
    bool flag_z() const { return (sr & 0x04u) != 0; }
    bool flag_n() const { return (sr & 0x08u) != 0; }
    bool flag_x() const { return (sr & 0x10u) != 0; }

    void set_nz(uint32_t val, int bits) {
        uint32_t mask = (bits == 8) ? 0xFFu : (bits == 16 ? 0xFFFFu : 0xFFFFFFFFu);
        uint32_t sign = (bits == 8) ? 0x80u : (bits == 16 ? 0x8000u : 0x80000000u);
        val &= mask;
        sr &= ~0x0Cu;
        if (val == 0) sr |= 0x04u;
        if (val & sign) sr |= 0x08u;
    }

    uint8_t irq_mask() const { return (sr >> 8) & 7u; }
};
