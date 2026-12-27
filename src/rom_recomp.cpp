#include "genesis/genesis_runtime.h"
#include "genesis/m68k_fallback.h"

static inline bool m68k_cc(const M68kContext& c, uint8_t cc) {
    switch (cc) {
        case 0x0: return true; case 0x1: return false;
        case 0x2: return !c.flag_c() && !c.flag_z(); case 0x3: return c.flag_c() || c.flag_z();
        case 0x4: return !c.flag_c(); case 0x5: return c.flag_c();
        case 0x6: return !c.flag_z(); case 0x7: return c.flag_z();
        case 0x8: return !c.flag_v(); case 0x9: return c.flag_v();
        case 0xA: return !c.flag_n(); case 0xB: return c.flag_n();
        case 0xC: return c.flag_n() == c.flag_v(); case 0xD: return c.flag_n() != c.flag_v();
        case 0xE: return !c.flag_z() && (c.flag_n() == c.flag_v());
        case 0xF: return c.flag_z() || (c.flag_n() != c.flag_v());
        default: return true;
    }
}

void sub_000206(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_000206:;
    ctx.pc = 0x000206u; m68k::step_one(ctx, bus, &rt); // op=0x4AB9
    if (m68k_cc(ctx, 0x6u)) goto L_000214; // 0x00020C: Bcc
    ctx.pc = 0x00020Eu; m68k::step_one(ctx, bus, &rt); // op=0x4A79
L_000214:;
    if (m68k_cc(ctx, 0x6u)) goto L_000292; // 0x000214: Bcc
    ctx.pc = 0x000216u; m68k::step_one(ctx, bus, &rt); // op=0x4BFA
    ctx.pc = 0x00021Au; m68k::step_one(ctx, bus, &rt); // op=0x4C9D
    ctx.pc = 0x00021Eu; m68k::step_one(ctx, bus, &rt); // op=0x4CDD
    ctx.pc = 0x000222u; m68k::step_one(ctx, bus, &rt); // op=0x1029
    ctx.pc = 0x000226u; m68k::step_one(ctx, bus, &rt); // op=0x0200
    if (m68k_cc(ctx, 0x7u)) goto L_000234; // 0x00022A: Bcc
    ctx.pc = 0x00022Cu; m68k::step_one(ctx, bus, &rt); // op=0x237C
L_000234:;
    ctx.pc = 0x000234u; m68k::step_one(ctx, bus, &rt); // op=0x3014
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x000236: MOVEQ
    ctx.pc = 0x000238u; m68k::step_one(ctx, bus, &rt); // op=0x2C40
    ctx.pc = 0x00023Au; m68k::step_one(ctx, bus, &rt); // op=0x4E66
    ctx.d[1] = uint32_t(int32_t(23)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x00023C: MOVEQ
L_00023E:;
    ctx.pc = 0x00023Eu; m68k::step_one(ctx, bus, &rt); // op=0x1A1D
    ctx.pc = 0x000240u; m68k::step_one(ctx, bus, &rt); // op=0x3885
    ctx.pc = 0x000242u; m68k::step_one(ctx, bus, &rt); // op=0xDA47
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00023E; } // 0x000244: DBcc
    ctx.pc = 0x000248u; m68k::step_one(ctx, bus, &rt); // op=0x289D
    ctx.pc = 0x00024Au; m68k::step_one(ctx, bus, &rt); // op=0x3680
    ctx.pc = 0x00024Cu; m68k::step_one(ctx, bus, &rt); // op=0x3287
    ctx.pc = 0x00024Eu; m68k::step_one(ctx, bus, &rt); // op=0x3487
L_000250:;
    ctx.pc = 0x000250u; m68k::step_one(ctx, bus, &rt); // op=0x0111
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_000250; } // 0x000252: Bcc
    ctx.d[2] = uint32_t(int32_t(37)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x000254: MOVEQ
L_000256:;
    ctx.pc = 0x000256u; m68k::step_one(ctx, bus, &rt); // op=0x10DD
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[2] & 0xFFFFu) - 1u; ctx.d[2] = (ctx.d[2] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_000256; } // 0x000258: DBcc
    ctx.pc = 0x00025Cu; m68k::step_one(ctx, bus, &rt); // op=0x3480
    ctx.pc = 0x00025Eu; m68k::step_one(ctx, bus, &rt); // op=0x3280
    ctx.pc = 0x000260u; m68k::step_one(ctx, bus, &rt); // op=0x3487
L_000262:;
    ctx.pc = 0x000262u; m68k::step_one(ctx, bus, &rt); // op=0x2D00
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[6] & 0xFFFFu) - 1u; ctx.d[6] = (ctx.d[6] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_000262; } // 0x000264: DBcc
    ctx.pc = 0x000268u; m68k::step_one(ctx, bus, &rt); // op=0x289D
    ctx.pc = 0x00026Au; m68k::step_one(ctx, bus, &rt); // op=0x289D
    ctx.d[3] = uint32_t(int32_t(31)); ctx.set_nz(ctx.d[3], 32); ctx.sr &= ~0x03u; // 0x00026C: MOVEQ
L_00026E:;
    ctx.pc = 0x00026Eu; m68k::step_one(ctx, bus, &rt); // op=0x2680
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[3] & 0xFFFFu) - 1u; ctx.d[3] = (ctx.d[3] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00026E; } // 0x000270: DBcc
    ctx.pc = 0x000274u; m68k::step_one(ctx, bus, &rt); // op=0x289D
    ctx.d[4] = uint32_t(int32_t(19)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x000276: MOVEQ
L_000278:;
    ctx.pc = 0x000278u; m68k::step_one(ctx, bus, &rt); // op=0x2680
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[4] & 0xFFFFu) - 1u; ctx.d[4] = (ctx.d[4] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_000278; } // 0x00027A: DBcc
    ctx.d[5] = uint32_t(int32_t(3)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x00027E: MOVEQ
L_000280:;
    ctx.pc = 0x000280u; m68k::step_one(ctx, bus, &rt); // op=0x175D
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[5] & 0xFFFFu) - 1u; ctx.d[5] = (ctx.d[5] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_000280; } // 0x000284: DBcc
    ctx.pc = 0x000288u; m68k::step_one(ctx, bus, &rt); // op=0x3480
    ctx.pc = 0x00028Au; m68k::step_one(ctx, bus, &rt); // op=0x4CD6
    ctx.pc = 0x00028Eu; m68k::step_one(ctx, bus, &rt); // op=0x46FC
L_000292:;
    goto L_000300; // 0x000292: BRA
L_000300:;
    ctx.pc = 0x000300u; m68k::step_one(ctx, bus, &rt); // op=0x4A79
    ctx.pc = 0x000306u; m68k::step_one(ctx, bus, &rt); // op=0x0839
    if (m68k_cc(ctx, 0x7u)) goto L_00031C; // 0x00030E: Bcc
    ctx.pc = 0x000310u; m68k::step_one(ctx, bus, &rt); // op=0x0CB8
    if (m68k_cc(ctx, 0x7u)) goto L_000364; // 0x000318: Bcc
L_00031C:;
    ctx.pc = 0x00031Cu; m68k::step_one(ctx, bus, &rt); // op=0x207C
    ctx.pc = 0x000322u; m68k::step_one(ctx, bus, &rt); // op=0x227C
    ctx.pc = 0x000328u; m68k::step_one(ctx, bus, &rt); // op=0x2011
    ctx.d[1] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x00032A: MOVEQ
L_00032C:;
    ctx.pc = 0x00032Cu; m68k::step_one(ctx, bus, &rt); // op=0xD258
    ctx.pc = 0x00032Eu; m68k::step_one(ctx, bus, &rt); // op=0xB088
    if (m68k_cc(ctx, 0x4u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_00032C; } // 0x000330: Bcc
    ctx.pc = 0x000332u; m68k::step_one(ctx, bus, &rt); // op=0x227C
    ctx.pc = 0x000338u; m68k::step_one(ctx, bus, &rt); // op=0xB251
    if (m68k_cc(ctx, 0x6u)) goto L_0003B8; // 0x00033A: Bcc
    ctx.pc = 0x00033Eu; m68k::step_one(ctx, bus, &rt); // op=0x4DF8
    ctx.d[7] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[7], 32); ctx.sr &= ~0x03u; // 0x000342: MOVEQ
    ctx.pc = 0x000344u; m68k::step_one(ctx, bus, &rt); // op=0x3C3C
L_000348:;
    ctx.pc = 0x000348u; m68k::step_one(ctx, bus, &rt); // op=0x2CC7
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[6] & 0xFFFFu) - 1u; ctx.d[6] = (ctx.d[6] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_000348; } // 0x00034A: DBcc
    ctx.pc = 0x00034Eu; m68k::step_one(ctx, bus, &rt); // op=0x1039
    ctx.pc = 0x000354u; m68k::step_one(ctx, bus, &rt); // op=0x0200
    ctx.pc = 0x000358u; m68k::step_one(ctx, bus, &rt); // op=0x11C0
    ctx.pc = 0x00035Cu; m68k::step_one(ctx, bus, &rt); // op=0x21FC
L_000364:;
    ctx.pc = 0x000364u; m68k::step_one(ctx, bus, &rt); // op=0x4DF9
    ctx.d[7] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[7], 32); ctx.sr &= ~0x03u; // 0x00036A: MOVEQ
    ctx.pc = 0x00036Cu; m68k::step_one(ctx, bus, &rt); // op=0x3C3C
L_000370:;
    ctx.pc = 0x000370u; m68k::step_one(ctx, bus, &rt); // op=0x2CC7
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[6] & 0xFFFFu) - 1u; ctx.d[6] = (ctx.d[6] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_000370; } // 0x000372: DBcc
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00037Au); rt.call(0x001222u); // 0x000376: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00037Eu); rt.call(0x00134Au); // 0x00037A: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x000382u); rt.call(0x0011B6u); // 0x00037E: BSR
    ctx.pc = 0x000382u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
L_000388:;
    ctx.pc = 0x000388u; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x00038Cu; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.pc = 0x000390u; m68k::step_one(ctx, bus, &rt);  // 0x000390: jump table
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_000388; // 0x000394: BRA
L_0003B8:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0003BCu); rt.call(0x001222u); // 0x0003B8: BSR
    ctx.pc = 0x0003BCu; m68k::step_one(ctx, bus, &rt); // op=0x23FC
    ctx.d[7] = uint32_t(int32_t(63)); ctx.set_nz(ctx.d[7], 32); ctx.sr &= ~0x03u; // 0x0003C6: MOVEQ
L_0003C8:;
    ctx.pc = 0x0003C8u; m68k::step_one(ctx, bus, &rt); // op=0x33FC
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[7] & 0xFFFFu) - 1u; ctx.d[7] = (ctx.d[7] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_0003C8; } // 0x0003D0: DBcc
L_0003D4:;
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_0003D4; // 0x0003D4: BRA
}

void sub_000396(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_000396:;
    goto L_002DC4; // 0x000396: BRA
L_002DC4:;
    ctx.pc = 0x002DC4u; m68k::step_one(ctx, bus, &rt); // op=0x103C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002DCCu); rt.call(0x001394u); // 0x002DC8: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002DD0u); rt.call(0x0015D6u); // 0x002DCC: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002DD4u); rt.call(0x001E26u); // 0x002DD0: BSR
    ctx.pc = 0x002DD4u; m68k::step_one(ctx, bus, &rt); // op=0x4DF9
    ctx.pc = 0x002DDAu; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x002DDEu; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x002DE2u; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x002DE6u; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x002DEAu; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x002DEEu; m68k::step_one(ctx, bus, &rt); // op=0x4238
    ctx.pc = 0x002DF2u; m68k::step_one(ctx, bus, &rt); // op=0x46FC
    ctx.pc = 0x002DF6u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x002DFAu; m68k::step_one(ctx, bus, &rt); // op=0x0200
    ctx.pc = 0x002DFEu; m68k::step_one(ctx, bus, &rt); // op=0x33C0
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002E08u); rt.call(0x0012C4u); // 0x002E04: BSR
    ctx.pc = 0x002E08u; m68k::step_one(ctx, bus, &rt); // op=0x23FC
    ctx.pc = 0x002E12u; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002E1Cu); rt.call(0x001438u); // 0x002E18: BSR
    ctx.pc = 0x002E1Cu; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x002E22u; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.pc = 0x002E28u; m68k::step_one(ctx, bus, &rt); // op=0x303C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002E30u); rt.call(0x001716u); // 0x002E2C: BSR
    ctx.pc = 0x002E30u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x002E36u; m68k::step_one(ctx, bus, &rt); // op=0x203C
    ctx.d[1] = uint32_t(int32_t(23)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x002E3C: MOVEQ
    ctx.d[2] = uint32_t(int32_t(7)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x002E3E: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002E44u); rt.call(0x001418u); // 0x002E40: BSR
    ctx.pc = 0x002E44u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x002E4Au; m68k::step_one(ctx, bus, &rt); // op=0x203C
    ctx.d[1] = uint32_t(int32_t(39)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x002E50: MOVEQ
    ctx.d[2] = uint32_t(int32_t(27)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x002E52: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002E58u); rt.call(0x001418u); // 0x002E54: BSR
    ctx.pc = 0x002E58u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0xBu)) goto L_002E74; // 0x002E5C: Bcc
    ctx.pc = 0x002E60u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x002E66u; m68k::step_one(ctx, bus, &rt); // op=0x203C
    ctx.d[1] = uint32_t(int32_t(2)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x002E6C: MOVEQ
    ctx.d[2] = uint32_t(int32_t(1)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x002E6E: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002E74u); rt.call(0x001418u); // 0x002E70: BSR
L_002E74:;
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x002E74: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002E7Au); rt.call(0x0020ECu); // 0x002E76: BSR
    ctx.pc = 0x002E7Au; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x002E80u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x002E86u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x002E8Cu; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x002E92u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x002E96u; m68k::step_one(ctx, bus, &rt); // op=0x0000
    ctx.pc = 0x002E9Au; m68k::step_one(ctx, bus, &rt); // op=0x33C0
L_002EA0:;
    ctx.pc = 0x002EA0u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002EAAu); rt.call(0x002984u); // 0x002EA6: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002EAEu); rt.call(0x001FDEu); // 0x002EAA: BSR
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_002EA0; } // 0x002EAE: Bcc
    ctx.pc = 0x002EB0u; m68k::step_one(ctx, bus, &rt); // op=0x103C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002EB8u); rt.call(0x001394u); // 0x002EB4: BSR
    ctx.pc = 0x002EB8u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002EC2u); rt.call(0x00297Cu); // 0x002EBE: BSR
    ctx.pc = 0x002EC2u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
L_002EC8:;
    ctx.pc = 0x002EC8u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002ED2u); rt.call(0x00297Cu); // 0x002ECE: BSR
    ctx.pc = 0x002ED2u; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x7u)) goto L_002EE0; // 0x002ED6: Bcc
    ctx.pc = 0x002ED8u; m68k::step_one(ctx, bus, &rt); // op=0x0238
    if (m68k_cc(ctx, 0x7u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_002EC8; } // 0x002EDE: Bcc
L_002EE0:;
    ctx.pc = 0x002EE0u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    // 0x002EE6: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_000B10(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_000B10:;
    ctx.pc = 0x000B10u; m68k::step_one(ctx, bus, &rt); // op=0x48E7
    ctx.pc = 0x000B14u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x7u)) goto L_000B88; // 0x000B18: Bcc
    ctx.pc = 0x000B1Au; m68k::step_one(ctx, bus, &rt); // op=0x3039
    ctx.pc = 0x000B20u; m68k::step_one(ctx, bus, &rt); // op=0x23FC
    ctx.pc = 0x000B2Au; m68k::step_one(ctx, bus, &rt); // op=0x23F8
    ctx.pc = 0x000B32u; m68k::step_one(ctx, bus, &rt); // op=0x0838
    if (m68k_cc(ctx, 0x7u)) goto L_000B42; // 0x000B38: Bcc
    ctx.pc = 0x000B3Au; m68k::step_one(ctx, bus, &rt); // op=0x303C
L_000B3E:;
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[0] & 0xFFFFu) - 1u; ctx.d[0] = (ctx.d[0] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_000B3E; } // 0x000B3E: DBcc
L_000B42:;
    ctx.pc = 0x000B42u; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x000B46u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x000B4Cu; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x000B52u; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.pc = 0x000B56u; m68k::step_one(ctx, bus, &rt); // op=0x303B
    ctx.pc = 0x000B5Au; m68k::step_one(ctx, bus, &rt);  // 0x000B5A: jump table
L_000B5E:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x000B64u); rt.call(0x0705E2u); // 0x000B5E: JSR
    ctx.pc = 0x000B64u; m68k::step_one(ctx, bus, &rt); // op=0x52B8
    ctx.pc = 0x000B68u; m68k::step_one(ctx, bus, &rt); // op=0x4CDF
    // 0x000B6C: RTE
    ctx.sr = bus.read16(ctx.a[7]); ctx.a[7] += 2u; ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_000B88:;
    ctx.pc = 0x000B88u; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x7u)) goto L_000B9A; // 0x000B8E: Bcc
    ctx.pc = 0x000B90u; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_000B5E; } // 0x000B96: Bcc
L_000B9A:;
    ctx.pc = 0x000B9Au; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_000B5E; } // 0x000BA0: Bcc
    ctx.pc = 0x000BA4u; m68k::step_one(ctx, bus, &rt); // op=0x3039
    ctx.pc = 0x000BAAu; m68k::step_one(ctx, bus, &rt); // op=0x0838
    if (m68k_cc(ctx, 0x7u)) goto L_000BBA; // 0x000BB0: Bcc
    ctx.pc = 0x000BB2u; m68k::step_one(ctx, bus, &rt); // op=0x303C
L_000BB6:;
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[0] & 0xFFFFu) - 1u; ctx.d[0] = (ctx.d[0] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_000BB6; } // 0x000BB6: DBcc
L_000BBA:;
    ctx.pc = 0x000BBAu; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x000BC0u; m68k::step_one(ctx, bus, &rt); // op=0x33FC
L_000BC8:;
    ctx.pc = 0x000BC8u; m68k::step_one(ctx, bus, &rt); // op=0x0839
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_000BC8; } // 0x000BD0: Bcc
    ctx.pc = 0x000BD2u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x6u)) goto L_000BFE; // 0x000BD6: Bcc
    ctx.pc = 0x000BD8u; m68k::step_one(ctx, bus, &rt); // op=0x4BF9
    ctx.pc = 0x000BDEu; m68k::step_one(ctx, bus, &rt); // op=0x2ABC
    ctx.pc = 0x000BE4u; m68k::step_one(ctx, bus, &rt); // op=0x2ABC
    ctx.pc = 0x000BEAu; m68k::step_one(ctx, bus, &rt); // op=0x3ABC
    ctx.pc = 0x000BEEu; m68k::step_one(ctx, bus, &rt); // op=0x3ABC
    ctx.pc = 0x000BF2u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x000BF8u; m68k::step_one(ctx, bus, &rt); // op=0x3AB8
    goto L_000C22; // 0x000BFC: BRA
L_000BFE:;
    ctx.pc = 0x000BFEu; m68k::step_one(ctx, bus, &rt); // op=0x4BF9
    ctx.pc = 0x000C04u; m68k::step_one(ctx, bus, &rt); // op=0x2ABC
    ctx.pc = 0x000C0Au; m68k::step_one(ctx, bus, &rt); // op=0x2ABC
    ctx.pc = 0x000C10u; m68k::step_one(ctx, bus, &rt); // op=0x3ABC
    ctx.pc = 0x000C14u; m68k::step_one(ctx, bus, &rt); // op=0x3ABC
    ctx.pc = 0x000C18u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x000C1Eu; m68k::step_one(ctx, bus, &rt); // op=0x3AB8
L_000C22:;
    ctx.pc = 0x000C22u; m68k::step_one(ctx, bus, &rt); // op=0x3AB8
    ctx.pc = 0x000C26u; m68k::step_one(ctx, bus, &rt); // op=0x33FC
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_000B5E; // 0x000C2E: BRA
}

void sub_000B6E(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
    goto L_000B6E;
L_000B5E:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x000B64u); rt.call(0x0705E2u); // 0x000B5E: JSR
    ctx.pc = 0x000B64u; m68k::step_one(ctx, bus, &rt); // op=0x52B8
    ctx.pc = 0x000B68u; m68k::step_one(ctx, bus, &rt); // op=0x4CDF
    // 0x000B6C: RTE
    ctx.sr = bus.read16(ctx.a[7]); ctx.a[7] += 2u; ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_000B6E:;
    ctx.pc = 0x000B6Eu; m68k::step_one(ctx, bus, &rt); // op=0x001A
    ctx.pc = 0x000B72u; m68k::step_one(ctx, bus, &rt); // op=0x00D6
    ctx.pc = 0x000B78u; m68k::step_one(ctx, bus, &rt); // op=0x0238
    ctx.pc = 0x000B7Eu; m68k::step_one(ctx, bus, &rt); // op=0x00F6
    ctx.pc = 0x000B86u; m68k::step_one(ctx, bus, &rt); // op=0x0304
    ctx.pc = 0x000B88u; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x7u)) goto L_000B9A; // 0x000B8E: Bcc
    ctx.pc = 0x000B90u; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_000B5E; } // 0x000B96: Bcc
L_000B9A:;
    ctx.pc = 0x000B9Au; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_000B5E; } // 0x000BA0: Bcc
    ctx.pc = 0x000BA4u; m68k::step_one(ctx, bus, &rt); // op=0x3039
    ctx.pc = 0x000BAAu; m68k::step_one(ctx, bus, &rt); // op=0x0838
    if (m68k_cc(ctx, 0x7u)) goto L_000BBA; // 0x000BB0: Bcc
    ctx.pc = 0x000BB2u; m68k::step_one(ctx, bus, &rt); // op=0x303C
L_000BB6:;
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[0] & 0xFFFFu) - 1u; ctx.d[0] = (ctx.d[0] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_000BB6; } // 0x000BB6: DBcc
L_000BBA:;
    ctx.pc = 0x000BBAu; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x000BC0u; m68k::step_one(ctx, bus, &rt); // op=0x33FC
L_000BC8:;
    ctx.pc = 0x000BC8u; m68k::step_one(ctx, bus, &rt); // op=0x0839
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_000BC8; } // 0x000BD0: Bcc
    ctx.pc = 0x000BD2u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x6u)) goto L_000BFE; // 0x000BD6: Bcc
    ctx.pc = 0x000BD8u; m68k::step_one(ctx, bus, &rt); // op=0x4BF9
    ctx.pc = 0x000BDEu; m68k::step_one(ctx, bus, &rt); // op=0x2ABC
    ctx.pc = 0x000BE4u; m68k::step_one(ctx, bus, &rt); // op=0x2ABC
    ctx.pc = 0x000BEAu; m68k::step_one(ctx, bus, &rt); // op=0x3ABC
    ctx.pc = 0x000BEEu; m68k::step_one(ctx, bus, &rt); // op=0x3ABC
    ctx.pc = 0x000BF2u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x000BF8u; m68k::step_one(ctx, bus, &rt); // op=0x3AB8
    goto L_000C22; // 0x000BFC: BRA
L_000BFE:;
    ctx.pc = 0x000BFEu; m68k::step_one(ctx, bus, &rt); // op=0x4BF9
    ctx.pc = 0x000C04u; m68k::step_one(ctx, bus, &rt); // op=0x2ABC
    ctx.pc = 0x000C0Au; m68k::step_one(ctx, bus, &rt); // op=0x2ABC
    ctx.pc = 0x000C10u; m68k::step_one(ctx, bus, &rt); // op=0x3ABC
    ctx.pc = 0x000C14u; m68k::step_one(ctx, bus, &rt); // op=0x3ABC
    ctx.pc = 0x000C18u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x000C1Eu; m68k::step_one(ctx, bus, &rt); // op=0x3AB8
L_000C22:;
    ctx.pc = 0x000C22u; m68k::step_one(ctx, bus, &rt); // op=0x3AB8
    ctx.pc = 0x000C26u; m68k::step_one(ctx, bus, &rt); // op=0x33FC
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_000B5E; // 0x000C2E: BRA
}

void sub_000D84(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_000D84:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x000D88u); rt.call(0x006D5Cu); // 0x000D84: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x000D8Eu); rt.call(0x01CCF4u); // 0x000D88: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x000D94u); rt.call(0x01D382u); // 0x000D8E: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x000D98u); rt.call(0x001656u); // 0x000D94: BSR
    ctx.pc = 0x000D98u; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x7u)) goto L_000DA4; // 0x000D9C: Bcc
    ctx.pc = 0x000DA0u; m68k::step_one(ctx, bus, &rt); // op=0x5378
L_000DA4:;
    // 0x000DA4: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_001126(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_001126:;
    ctx.pc = 0x001126u; m68k::step_one(ctx, bus, &rt); // op=0x46FC
    ctx.pc = 0x00112Au; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x7u)) goto L_00119C; // 0x00112E: Bcc
    ctx.pc = 0x001130u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x001136u; m68k::step_one(ctx, bus, &rt); // op=0x48E7
    ctx.pc = 0x00113Au; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x001140u; m68k::step_one(ctx, bus, &rt); // op=0x41F8
    ctx.pc = 0x001144u; m68k::step_one(ctx, bus, &rt); // op=0x237C
    ctx.pc = 0x00114Cu; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x00114Eu; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x001150u; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x001152u; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x001154u; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x001156u; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x001158u; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x00115Au; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x00115Cu; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x00115Eu; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x001160u; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x001162u; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x001164u; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x001166u; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x001168u; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x00116Au; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x00116Cu; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x00116Eu; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x001170u; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x001172u; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x001174u; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x001176u; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x001178u; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x00117Au; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x00117Cu; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x00117Eu; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x001180u; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x001182u; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x001184u; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x001186u; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x001188u; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x00118Au; m68k::step_one(ctx, bus, &rt); // op=0x2298
    ctx.pc = 0x00118Cu; m68k::step_one(ctx, bus, &rt); // op=0x337C
    ctx.pc = 0x001192u; m68k::step_one(ctx, bus, &rt); // op=0x4CDF
    ctx.pc = 0x001196u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x6u)) goto L_00119E; // 0x00119A: Bcc
L_00119C:;
    // 0x00119C: RTE
    ctx.sr = bus.read16(ctx.a[7]); ctx.a[7] += 2u; ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_00119E:;
    ctx.pc = 0x00119Eu; m68k::step_one(ctx, bus, &rt); // op=0x4238
    ctx.pc = 0x0011A2u; m68k::step_one(ctx, bus, &rt); // op=0x48E7
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0011AAu); rt.call(0x000D84u); // 0x0011A6: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0011B0u); rt.call(0x0705E2u); // 0x0011AA: JSR
    ctx.pc = 0x0011B0u; m68k::step_one(ctx, bus, &rt); // op=0x4CDF
    // 0x0011B4: RTE
    ctx.sr = bus.read16(ctx.a[7]); ctx.a[7] += 2u; ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_0011B6(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_0011B6:;
    ctx.pc = 0x0011B6u; m68k::step_one(ctx, bus, &rt); // op=0x33FC
L_0011BE:;
    ctx.pc = 0x0011BEu; m68k::step_one(ctx, bus, &rt); // op=0x0839
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_0011BE; } // 0x0011C6: Bcc
    ctx.d[0] = uint32_t(int32_t(64)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0011C8: MOVEQ
    ctx.pc = 0x0011CAu; m68k::step_one(ctx, bus, &rt); // op=0x13C0
    ctx.pc = 0x0011D0u; m68k::step_one(ctx, bus, &rt); // op=0x13C0
    ctx.pc = 0x0011D6u; m68k::step_one(ctx, bus, &rt); // op=0x13C0
    ctx.pc = 0x0011DCu; m68k::step_one(ctx, bus, &rt); // op=0x33FC
    // 0x0011E4: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_001222(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_001222:;
    ctx.pc = 0x001222u; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.pc = 0x001228u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x00122Eu; m68k::step_one(ctx, bus, &rt); // op=0x45F9
    ctx.d[7] = uint32_t(int32_t(18)); ctx.set_nz(ctx.d[7], 32); ctx.sr &= ~0x03u; // 0x001234: MOVEQ
L_001236:;
    ctx.pc = 0x001236u; m68k::step_one(ctx, bus, &rt); // op=0x309A
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[7] & 0xFFFFu) - 1u; ctx.d[7] = (ctx.d[7] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_001236; } // 0x001238: DBcc
    ctx.pc = 0x00123Cu; m68k::step_one(ctx, bus, &rt); // op=0x3039
    ctx.pc = 0x001242u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x001246u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x00124C: MOVEQ
    ctx.pc = 0x00124Eu; m68k::step_one(ctx, bus, &rt); // op=0x23FC
    ctx.pc = 0x001258u; m68k::step_one(ctx, bus, &rt); // op=0x3E3C
L_00125C:;
    ctx.pc = 0x00125Cu; m68k::step_one(ctx, bus, &rt); // op=0x3280
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[7] & 0xFFFFu) - 1u; ctx.d[7] = (ctx.d[7] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00125C; } // 0x00125E: DBcc
    ctx.pc = 0x001262u; m68k::step_one(ctx, bus, &rt); // op=0x42B8
    ctx.pc = 0x001266u; m68k::step_one(ctx, bus, &rt); // op=0x42B8
    ctx.pc = 0x00126Au; m68k::step_one(ctx, bus, &rt); // op=0x2F01
    ctx.pc = 0x00126Cu; m68k::step_one(ctx, bus, &rt); // op=0x4BF9
    ctx.pc = 0x001272u; m68k::step_one(ctx, bus, &rt); // op=0x3ABC
    ctx.pc = 0x001276u; m68k::step_one(ctx, bus, &rt); // op=0x2ABC
    ctx.pc = 0x00127Cu; m68k::step_one(ctx, bus, &rt); // op=0x3ABC
    ctx.pc = 0x001280u; m68k::step_one(ctx, bus, &rt); // op=0x2ABC
    ctx.pc = 0x001286u; m68k::step_one(ctx, bus, &rt); // op=0x33FC
L_00128E:;
    ctx.pc = 0x00128Eu; m68k::step_one(ctx, bus, &rt); // op=0x3215
    ctx.pc = 0x001290u; m68k::step_one(ctx, bus, &rt); // op=0x0801
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_00128E; } // 0x001294: Bcc
    ctx.pc = 0x001296u; m68k::step_one(ctx, bus, &rt); // op=0x3ABC
    ctx.pc = 0x00129Au; m68k::step_one(ctx, bus, &rt); // op=0x221F
    // 0x00129C: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_0012C4(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_0012C4:;
    ctx.pc = 0x0012C4u; m68k::step_one(ctx, bus, &rt); // op=0x4BF9
    ctx.pc = 0x0012CAu; m68k::step_one(ctx, bus, &rt); // op=0x3ABC
    ctx.pc = 0x0012CEu; m68k::step_one(ctx, bus, &rt); // op=0x2ABC
    ctx.pc = 0x0012D4u; m68k::step_one(ctx, bus, &rt); // op=0x3ABC
    ctx.pc = 0x0012D8u; m68k::step_one(ctx, bus, &rt); // op=0x2ABC
    ctx.pc = 0x0012DEu; m68k::step_one(ctx, bus, &rt); // op=0x33FC
L_0012E6:;
    ctx.pc = 0x0012E6u; m68k::step_one(ctx, bus, &rt); // op=0x3215
    ctx.pc = 0x0012E8u; m68k::step_one(ctx, bus, &rt); // op=0x0801
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_0012E6; } // 0x0012EC: Bcc
    ctx.pc = 0x0012EEu; m68k::step_one(ctx, bus, &rt); // op=0x3ABC
    ctx.pc = 0x0012F2u; m68k::step_one(ctx, bus, &rt); // op=0x4BF9
    ctx.pc = 0x0012F8u; m68k::step_one(ctx, bus, &rt); // op=0x3ABC
    ctx.pc = 0x0012FCu; m68k::step_one(ctx, bus, &rt); // op=0x2ABC
    ctx.pc = 0x001302u; m68k::step_one(ctx, bus, &rt); // op=0x3ABC
    ctx.pc = 0x001306u; m68k::step_one(ctx, bus, &rt); // op=0x2ABC
    ctx.pc = 0x00130Cu; m68k::step_one(ctx, bus, &rt); // op=0x33FC
L_001314:;
    ctx.pc = 0x001314u; m68k::step_one(ctx, bus, &rt); // op=0x3215
    ctx.pc = 0x001316u; m68k::step_one(ctx, bus, &rt); // op=0x0801
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_001314; } // 0x00131A: Bcc
    ctx.pc = 0x00131Cu; m68k::step_one(ctx, bus, &rt); // op=0x3ABC
    ctx.pc = 0x001320u; m68k::step_one(ctx, bus, &rt); // op=0x42B8
    ctx.pc = 0x001324u; m68k::step_one(ctx, bus, &rt); // op=0x42B8
    ctx.pc = 0x001328u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x00132C: MOVEQ
    ctx.pc = 0x00132Eu; m68k::step_one(ctx, bus, &rt); // op=0x323C
L_001332:;
    ctx.pc = 0x001332u; m68k::step_one(ctx, bus, &rt); // op=0x22C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_001332; } // 0x001334: DBcc
    ctx.pc = 0x001338u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x00133C: MOVEQ
    ctx.pc = 0x00133Eu; m68k::step_one(ctx, bus, &rt); // op=0x323C
L_001342:;
    ctx.pc = 0x001342u; m68k::step_one(ctx, bus, &rt); // op=0x22C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_001342; } // 0x001344: DBcc
    // 0x001348: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_00134A(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_00134A:;
    // 0x00134A: NOP
    ctx.pc = 0x00134Cu; m68k::step_one(ctx, bus, &rt); // op=0x33FC
    ctx.pc = 0x001354u; m68k::step_one(ctx, bus, &rt); // op=0x33FC
    ctx.pc = 0x00135Cu; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.pc = 0x001362u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00136Cu); rt.call(0x001894u); // 0x001368: BSR
    ctx.pc = 0x00136Cu; m68k::step_one(ctx, bus, &rt); // op=0x33FC
    // 0x001374: NOP
    // 0x001376: NOP
    // 0x001378: NOP
    // 0x00137A: NOP
    ctx.pc = 0x00137Cu; m68k::step_one(ctx, bus, &rt); // op=0x33FC
    ctx.pc = 0x001384u; m68k::step_one(ctx, bus, &rt); // op=0x33FC
    // 0x00138C: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_00138E(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_00138E:;
    ctx.pc = 0x00138Eu; m68k::step_one(ctx, bus, &rt); // op=0x11C0
    // 0x001392: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_001394(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_001394:;
    ctx.pc = 0x001394u; m68k::step_one(ctx, bus, &rt); // op=0x11C0
    // 0x001398: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_0013A0(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_0013A0:;
    // 0x0013A0: NOP
    ctx.pc = 0x0013A2u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x7u)) goto L_001402; // 0x0013A6: Bcc
    ctx.pc = 0x0013A8u; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x6u)) goto L_0013B6; // 0x0013AC: Bcc
    ctx.pc = 0x0013AEu; m68k::step_one(ctx, bus, &rt); // op=0x0838
    if (m68k_cc(ctx, 0x7u)) goto L_001408; // 0x0013B4: Bcc
L_0013B6:;
    ctx.pc = 0x0013B6u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x0013BCu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
L_0013C2:;
    ctx.pc = 0x0013C2u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0013CCu); rt.call(0x002984u); // 0x0013C8: BSR
    ctx.pc = 0x0013CCu; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x7u)) goto L_0013F4; // 0x0013D0: Bcc
    ctx.pc = 0x0013D2u; m68k::step_one(ctx, bus, &rt); // op=0x0838
    if (m68k_cc(ctx, 0x7u)) goto L_0013E4; // 0x0013D8: Bcc
    ctx.pc = 0x0013DAu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    // 0x0013E0: NOP
    goto L_0013FC; // 0x0013E2: BRA
L_0013E4:;
    ctx.pc = 0x0013E4u; m68k::step_one(ctx, bus, &rt); // op=0x0838
    if (m68k_cc(ctx, 0x6u)) goto L_00140A; // 0x0013EA: Bcc
    ctx.pc = 0x0013ECu; m68k::step_one(ctx, bus, &rt); // op=0x0838
    if (m68k_cc(ctx, 0x6u)) goto L_00140A; // 0x0013F2: Bcc
L_0013F4:;
    ctx.pc = 0x0013F4u; m68k::step_one(ctx, bus, &rt); // op=0x0838
    if (m68k_cc(ctx, 0x7u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_0013C2; } // 0x0013FA: Bcc
L_0013FC:;
    ctx.pc = 0x0013FCu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
L_001402:;
    ctx.pc = 0x001402u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
L_001408:;
    // 0x001408: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_00140A:;
    ctx.pc = 0x00140Au; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x001410u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    // 0x001416: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_001418(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_001418:;
    ctx.pc = 0x001418u; m68k::step_one(ctx, bus, &rt); // op=0x4DF9
    ctx.pc = 0x00141Eu; m68k::step_one(ctx, bus, &rt); // op=0x283C
L_001424:;
    ctx.pc = 0x001424u; m68k::step_one(ctx, bus, &rt); // op=0x2D40
    ctx.pc = 0x001428u; m68k::step_one(ctx, bus, &rt); // op=0x3601
L_00142A:;
    ctx.pc = 0x00142Au; m68k::step_one(ctx, bus, &rt); // op=0x3C99
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[3] & 0xFFFFu) - 1u; ctx.d[3] = (ctx.d[3] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00142A; } // 0x00142C: DBcc
    ctx.pc = 0x001430u; m68k::step_one(ctx, bus, &rt); // op=0xD084
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[2] & 0xFFFFu) - 1u; ctx.d[2] = (ctx.d[2] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_001424; } // 0x001432: DBcc
    // 0x001436: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_001438(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_001438:;
    ctx.pc = 0x001438u; m68k::step_one(ctx, bus, &rt); // op=0x48E7
    ctx.pc = 0x00143Cu; m68k::step_one(ctx, bus, &rt); // op=0x47F9
    ctx.pc = 0x001442u; m68k::step_one(ctx, bus, &rt); // op=0x49F9
    goto L_001454; // 0x001448: BRA
L_001454:;
    ctx.pc = 0x001454u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.pc = 0x001458u; m68k::step_one(ctx, bus, &rt); // op=0x3418
    ctx.pc = 0x00145Au; m68k::step_one(ctx, bus, &rt); // op=0xE34A
    if (m68k_cc(ctx, 0x4u)) goto L_001462; // 0x00145C: Bcc
    ctx.pc = 0x00145Eu; m68k::step_one(ctx, bus, &rt); // op=0xD6FC
L_001462:;
    ctx.pc = 0x001462u; m68k::step_one(ctx, bus, &rt); // op=0xE54A
    ctx.pc = 0x001464u; m68k::step_one(ctx, bus, &rt); // op=0x3A42
    ctx.d[3] = uint32_t(int32_t(8)); ctx.set_nz(ctx.d[3], 32); ctx.sr &= ~0x03u; // 0x001466: MOVEQ
    ctx.d[2] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x001468: MOVEQ
    ctx.d[4] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x00146A: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x001470u); rt.call(0x001526u); // 0x00146C: BSR
    ctx.pc = 0x001470u; m68k::step_one(ctx, bus, &rt); // op=0x1A18
    ctx.pc = 0x001472u; m68k::step_one(ctx, bus, &rt); // op=0xE145
    ctx.pc = 0x001474u; m68k::step_one(ctx, bus, &rt); // op=0x1A18
    ctx.pc = 0x001476u; m68k::step_one(ctx, bus, &rt); // op=0x3C3C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00147Cu); rt.call(0x001482u); // 0x00147A: BSR
    ctx.pc = 0x00147Cu; m68k::step_one(ctx, bus, &rt); // op=0x4CDF
    // 0x001480: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_001482(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_001482:;
    ctx.pc = 0x001482u; m68k::step_one(ctx, bus, &rt); // op=0x3E06
    ctx.pc = 0x001484u; m68k::step_one(ctx, bus, &rt); // op=0x5147
    ctx.pc = 0x001486u; m68k::step_one(ctx, bus, &rt); // op=0x3205
    ctx.pc = 0x001488u; m68k::step_one(ctx, bus, &rt); // op=0xEE69
    ctx.pc = 0x00148Au; m68k::step_one(ctx, bus, &rt); // op=0x0C01
    if (m68k_cc(ctx, 0x4u)) goto L_0014CE; // 0x00148E: Bcc
    ctx.pc = 0x001490u; m68k::step_one(ctx, bus, &rt); // op=0x0241
    ctx.pc = 0x001494u; m68k::step_one(ctx, bus, &rt); // op=0xD241
    ctx.pc = 0x001496u; m68k::step_one(ctx, bus, &rt); // op=0x1031
    ctx.pc = 0x00149Au; m68k::step_one(ctx, bus, &rt); // op=0x4880
    ctx.pc = 0x00149Cu; m68k::step_one(ctx, bus, &rt); // op=0x9C40
    ctx.pc = 0x00149Eu; m68k::step_one(ctx, bus, &rt); // op=0x0C46
    if (m68k_cc(ctx, 0x4u)) goto L_0014AA; // 0x0014A2: Bcc
    ctx.pc = 0x0014A4u; m68k::step_one(ctx, bus, &rt); // op=0x5046
    ctx.pc = 0x0014A6u; m68k::step_one(ctx, bus, &rt); // op=0xE145
    ctx.pc = 0x0014A8u; m68k::step_one(ctx, bus, &rt); // op=0x1A18
L_0014AA:;
    ctx.pc = 0x0014AAu; m68k::step_one(ctx, bus, &rt); // op=0x1231
    ctx.pc = 0x0014AEu; m68k::step_one(ctx, bus, &rt); // op=0x3001
    ctx.pc = 0x0014B0u; m68k::step_one(ctx, bus, &rt); // op=0x0241
    ctx.pc = 0x0014B4u; m68k::step_one(ctx, bus, &rt); // op=0x0240
L_0014B8:;
    ctx.pc = 0x0014B8u; m68k::step_one(ctx, bus, &rt); // op=0xE848
L_0014BA:;
    ctx.pc = 0x0014BAu; m68k::step_one(ctx, bus, &rt); // op=0xE98C
    ctx.pc = 0x0014BCu; m68k::step_one(ctx, bus, &rt); // op=0x8801
    ctx.pc = 0x0014BEu; m68k::step_one(ctx, bus, &rt); // op=0x5343
    if (m68k_cc(ctx, 0x6u)) goto L_0014C8; // 0x0014C0: Bcc
    ctx.pc = 0x0014C2u; m68k::step_one(ctx, bus, &rt); return; // 0x0014C2: indirect
L_0014C8:;
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[0] & 0xFFFFu) - 1u; ctx.d[0] = (ctx.d[0] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_0014BA; } // 0x0014C8: DBcc
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_001482; // 0x0014CC: BRA
L_0014CE:;
    ctx.pc = 0x0014CEu; m68k::step_one(ctx, bus, &rt); // op=0x5D46
    ctx.pc = 0x0014D0u; m68k::step_one(ctx, bus, &rt); // op=0x0C46
    if (m68k_cc(ctx, 0x4u)) goto L_0014DC; // 0x0014D4: Bcc
    ctx.pc = 0x0014D6u; m68k::step_one(ctx, bus, &rt); // op=0x5046
    ctx.pc = 0x0014D8u; m68k::step_one(ctx, bus, &rt); // op=0xE145
    ctx.pc = 0x0014DAu; m68k::step_one(ctx, bus, &rt); // op=0x1A18
L_0014DC:;
    ctx.pc = 0x0014DCu; m68k::step_one(ctx, bus, &rt); // op=0x5F46
    ctx.pc = 0x0014DEu; m68k::step_one(ctx, bus, &rt); // op=0x3205
    ctx.pc = 0x0014E0u; m68k::step_one(ctx, bus, &rt); // op=0xEC69
    ctx.pc = 0x0014E2u; m68k::step_one(ctx, bus, &rt); // op=0x3001
    ctx.pc = 0x0014E4u; m68k::step_one(ctx, bus, &rt); // op=0x0241
    ctx.pc = 0x0014E8u; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.pc = 0x0014ECu; m68k::step_one(ctx, bus, &rt); // op=0x0C46
    if (m68k_cc(ctx, 0x4u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_0014B8; } // 0x0014F0: Bcc
    ctx.pc = 0x0014F2u; m68k::step_one(ctx, bus, &rt); // op=0x5046
    ctx.pc = 0x0014F4u; m68k::step_one(ctx, bus, &rt); // op=0xE145
    ctx.pc = 0x0014F6u; m68k::step_one(ctx, bus, &rt); // op=0x1A18
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_0014B8; // 0x0014F8: BRA
}

void sub_0014C4(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
    goto L_0014C4;
L_001482:;
    ctx.pc = 0x001482u; m68k::step_one(ctx, bus, &rt); // op=0x3E06
    ctx.pc = 0x001484u; m68k::step_one(ctx, bus, &rt); // op=0x5147
    ctx.pc = 0x001486u; m68k::step_one(ctx, bus, &rt); // op=0x3205
    ctx.pc = 0x001488u; m68k::step_one(ctx, bus, &rt); // op=0xEE69
    ctx.pc = 0x00148Au; m68k::step_one(ctx, bus, &rt); // op=0x0C01
    if (m68k_cc(ctx, 0x4u)) goto L_0014CE; // 0x00148E: Bcc
    ctx.pc = 0x001490u; m68k::step_one(ctx, bus, &rt); // op=0x0241
    ctx.pc = 0x001494u; m68k::step_one(ctx, bus, &rt); // op=0xD241
    ctx.pc = 0x001496u; m68k::step_one(ctx, bus, &rt); // op=0x1031
    ctx.pc = 0x00149Au; m68k::step_one(ctx, bus, &rt); // op=0x4880
    ctx.pc = 0x00149Cu; m68k::step_one(ctx, bus, &rt); // op=0x9C40
    ctx.pc = 0x00149Eu; m68k::step_one(ctx, bus, &rt); // op=0x0C46
    if (m68k_cc(ctx, 0x4u)) goto L_0014AA; // 0x0014A2: Bcc
    ctx.pc = 0x0014A4u; m68k::step_one(ctx, bus, &rt); // op=0x5046
    ctx.pc = 0x0014A6u; m68k::step_one(ctx, bus, &rt); // op=0xE145
    ctx.pc = 0x0014A8u; m68k::step_one(ctx, bus, &rt); // op=0x1A18
L_0014AA:;
    ctx.pc = 0x0014AAu; m68k::step_one(ctx, bus, &rt); // op=0x1231
    ctx.pc = 0x0014AEu; m68k::step_one(ctx, bus, &rt); // op=0x3001
    ctx.pc = 0x0014B0u; m68k::step_one(ctx, bus, &rt); // op=0x0241
    ctx.pc = 0x0014B4u; m68k::step_one(ctx, bus, &rt); // op=0x0240
L_0014B8:;
    ctx.pc = 0x0014B8u; m68k::step_one(ctx, bus, &rt); // op=0xE848
L_0014BA:;
    ctx.pc = 0x0014BAu; m68k::step_one(ctx, bus, &rt); // op=0xE98C
    ctx.pc = 0x0014BCu; m68k::step_one(ctx, bus, &rt); // op=0x8801
    ctx.pc = 0x0014BEu; m68k::step_one(ctx, bus, &rt); // op=0x5343
    if (m68k_cc(ctx, 0x6u)) goto L_0014C8; // 0x0014C0: Bcc
    ctx.pc = 0x0014C2u; m68k::step_one(ctx, bus, &rt); return; // 0x0014C2: indirect
L_0014C4:;
    ctx.d[4] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x0014C4: MOVEQ
    ctx.d[3] = uint32_t(int32_t(8)); ctx.set_nz(ctx.d[3], 32); ctx.sr &= ~0x03u; // 0x0014C6: MOVEQ
L_0014C8:;
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[0] & 0xFFFFu) - 1u; ctx.d[0] = (ctx.d[0] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_0014BA; } // 0x0014C8: DBcc
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_001482; // 0x0014CC: BRA
L_0014CE:;
    ctx.pc = 0x0014CEu; m68k::step_one(ctx, bus, &rt); // op=0x5D46
    ctx.pc = 0x0014D0u; m68k::step_one(ctx, bus, &rt); // op=0x0C46
    if (m68k_cc(ctx, 0x4u)) goto L_0014DC; // 0x0014D4: Bcc
    ctx.pc = 0x0014D6u; m68k::step_one(ctx, bus, &rt); // op=0x5046
    ctx.pc = 0x0014D8u; m68k::step_one(ctx, bus, &rt); // op=0xE145
    ctx.pc = 0x0014DAu; m68k::step_one(ctx, bus, &rt); // op=0x1A18
L_0014DC:;
    ctx.pc = 0x0014DCu; m68k::step_one(ctx, bus, &rt); // op=0x5F46
    ctx.pc = 0x0014DEu; m68k::step_one(ctx, bus, &rt); // op=0x3205
    ctx.pc = 0x0014E0u; m68k::step_one(ctx, bus, &rt); // op=0xEC69
    ctx.pc = 0x0014E2u; m68k::step_one(ctx, bus, &rt); // op=0x3001
    ctx.pc = 0x0014E4u; m68k::step_one(ctx, bus, &rt); // op=0x0241
    ctx.pc = 0x0014E8u; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.pc = 0x0014ECu; m68k::step_one(ctx, bus, &rt); // op=0x0C46
    if (m68k_cc(ctx, 0x4u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_0014B8; } // 0x0014F0: Bcc
    ctx.pc = 0x0014F2u; m68k::step_one(ctx, bus, &rt); // op=0x5046
    ctx.pc = 0x0014F4u; m68k::step_one(ctx, bus, &rt); // op=0xE145
    ctx.pc = 0x0014F6u; m68k::step_one(ctx, bus, &rt); // op=0x1A18
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_0014B8; // 0x0014F8: BRA
}

void sub_001526(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_001526:;
    ctx.pc = 0x001526u; m68k::step_one(ctx, bus, &rt); // op=0x1018
L_001528:;
    ctx.pc = 0x001528u; m68k::step_one(ctx, bus, &rt); // op=0x0C00
    if (m68k_cc(ctx, 0x6u)) goto L_001530; // 0x00152C: Bcc
    // 0x00152E: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_001530:;
    ctx.pc = 0x001530u; m68k::step_one(ctx, bus, &rt); // op=0x3E00
L_001532:;
    ctx.pc = 0x001532u; m68k::step_one(ctx, bus, &rt); // op=0x1018
    ctx.pc = 0x001534u; m68k::step_one(ctx, bus, &rt); // op=0x0C00
    if (m68k_cc(ctx, 0x4u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_001528; } // 0x001538: Bcc
    ctx.pc = 0x00153Au; m68k::step_one(ctx, bus, &rt); // op=0x1200
    ctx.pc = 0x00153Cu; m68k::step_one(ctx, bus, &rt); // op=0x0247
    ctx.pc = 0x001540u; m68k::step_one(ctx, bus, &rt); // op=0x0241
    ctx.pc = 0x001544u; m68k::step_one(ctx, bus, &rt); // op=0x8E41
    ctx.pc = 0x001546u; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.pc = 0x00154Au; m68k::step_one(ctx, bus, &rt); // op=0x1200
    ctx.pc = 0x00154Cu; m68k::step_one(ctx, bus, &rt); // op=0xE149
    ctx.pc = 0x00154Eu; m68k::step_one(ctx, bus, &rt); // op=0x8E41
    ctx.d[1] = uint32_t(int32_t(8)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x001550: MOVEQ
    ctx.pc = 0x001552u; m68k::step_one(ctx, bus, &rt); // op=0x9240
    if (m68k_cc(ctx, 0x6u)) goto L_001560; // 0x001554: Bcc
    ctx.pc = 0x001556u; m68k::step_one(ctx, bus, &rt); // op=0x1018
    ctx.pc = 0x001558u; m68k::step_one(ctx, bus, &rt); // op=0xD040
    ctx.pc = 0x00155Au; m68k::step_one(ctx, bus, &rt); // op=0x3387
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_001532; // 0x00155E: BRA
L_001560:;
    ctx.pc = 0x001560u; m68k::step_one(ctx, bus, &rt); // op=0x1018
    ctx.pc = 0x001562u; m68k::step_one(ctx, bus, &rt); // op=0xE368
    ctx.pc = 0x001564u; m68k::step_one(ctx, bus, &rt); // op=0xD040
    ctx.d[5] = uint32_t(int32_t(1)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x001566: MOVEQ
    ctx.pc = 0x001568u; m68k::step_one(ctx, bus, &rt); // op=0xE36D
    ctx.pc = 0x00156Au; m68k::step_one(ctx, bus, &rt); // op=0x5345
L_00156C:;
    ctx.pc = 0x00156Cu; m68k::step_one(ctx, bus, &rt); // op=0x3387
    ctx.pc = 0x001570u; m68k::step_one(ctx, bus, &rt); // op=0x5440
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[5] & 0xFFFFu) - 1u; ctx.d[5] = (ctx.d[5] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00156C; } // 0x001572: DBcc
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_001532; // 0x001576: BRA
}

void sub_001578(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_001578:;
    ctx.pc = 0x001578u; m68k::step_one(ctx, bus, &rt); // op=0x48E7
    ctx.pc = 0x00157Cu; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x001582u; m68k::step_one(ctx, bus, &rt); // op=0xD040
    ctx.pc = 0x001584u; m68k::step_one(ctx, bus, &rt); // op=0x3031
    ctx.pc = 0x001588u; m68k::step_one(ctx, bus, &rt); // op=0x43F1
    ctx.pc = 0x00158Cu; m68k::step_one(ctx, bus, &rt); // op=0x45F8
L_001590:;
    ctx.pc = 0x001590u; m68k::step_one(ctx, bus, &rt); // op=0x4A92
    if (m68k_cc(ctx, 0x7u)) goto L_001598; // 0x001592: Bcc
    ctx.pc = 0x001594u; m68k::step_one(ctx, bus, &rt); // op=0x5C4A
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_001590; // 0x001596: BRA
L_001598:;
    ctx.pc = 0x001598u; m68k::step_one(ctx, bus, &rt); // op=0x3019
    if (m68k_cc(ctx, 0xBu)) goto L_0015A4; // 0x00159A: Bcc
L_00159C:;
    ctx.pc = 0x00159Cu; m68k::step_one(ctx, bus, &rt); // op=0x24D9
    ctx.pc = 0x00159Eu; m68k::step_one(ctx, bus, &rt); // op=0x34D9
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[0] & 0xFFFFu) - 1u; ctx.d[0] = (ctx.d[0] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00159C; } // 0x0015A0: DBcc
L_0015A4:;
    ctx.pc = 0x0015A4u; m68k::step_one(ctx, bus, &rt); // op=0x4CDF
    // 0x0015A8: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_0015AA(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_0015AA:;
    ctx.pc = 0x0015AAu; m68k::step_one(ctx, bus, &rt); // op=0x48E7
    ctx.pc = 0x0015AEu; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x0015B4u; m68k::step_one(ctx, bus, &rt); // op=0xD040
    ctx.pc = 0x0015B6u; m68k::step_one(ctx, bus, &rt); // op=0x3031
    ctx.pc = 0x0015BAu; m68k::step_one(ctx, bus, &rt); // op=0x43F1
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0015C0u); rt.call(0x0015D6u); // 0x0015BE: BSR
    ctx.pc = 0x0015C0u; m68k::step_one(ctx, bus, &rt); // op=0x45F8
    ctx.pc = 0x0015C4u; m68k::step_one(ctx, bus, &rt); // op=0x3019
    if (m68k_cc(ctx, 0xBu)) goto L_0015D0; // 0x0015C6: Bcc
L_0015C8:;
    ctx.pc = 0x0015C8u; m68k::step_one(ctx, bus, &rt); // op=0x24D9
    ctx.pc = 0x0015CAu; m68k::step_one(ctx, bus, &rt); // op=0x34D9
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[0] & 0xFFFFu) - 1u; ctx.d[0] = (ctx.d[0] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_0015C8; } // 0x0015CC: DBcc
L_0015D0:;
    ctx.pc = 0x0015D0u; m68k::step_one(ctx, bus, &rt); // op=0x4CDF
    // 0x0015D4: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_0015D6(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_0015D6:;
    ctx.pc = 0x0015D6u; m68k::step_one(ctx, bus, &rt); // op=0x45F8
    ctx.d[0] = uint32_t(int32_t(31)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0015DA: MOVEQ
L_0015DC:;
    ctx.pc = 0x0015DCu; m68k::step_one(ctx, bus, &rt); // op=0x429A
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[0] & 0xFFFFu) - 1u; ctx.d[0] = (ctx.d[0] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_0015DC; } // 0x0015DE: DBcc
    // 0x0015E2: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_0015E4(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_0015E4:;
    ctx.pc = 0x0015E4u; m68k::step_one(ctx, bus, &rt); // op=0x4AB8
    if (m68k_cc(ctx, 0x7u)) goto L_001638; // 0x0015E8: Bcc
    ctx.pc = 0x0015EAu; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x6u)) goto L_001638; // 0x0015EE: Bcc
    ctx.pc = 0x0015F0u; m68k::step_one(ctx, bus, &rt); // op=0x2078
    ctx.pc = 0x0015F4u; m68k::step_one(ctx, bus, &rt); // op=0x47F9
    ctx.pc = 0x0015FAu; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.pc = 0x0015FEu; m68k::step_one(ctx, bus, &rt); // op=0x3418
    if (m68k_cc(ctx, 0xAu)) goto L_001606; // 0x001600: Bcc
    ctx.pc = 0x001602u; m68k::step_one(ctx, bus, &rt); // op=0xD6FC
L_001606:;
    ctx.pc = 0x001606u; m68k::step_one(ctx, bus, &rt); // op=0x0242
    ctx.pc = 0x00160Au; m68k::step_one(ctx, bus, &rt); // op=0x31C2
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x001612u); rt.call(0x001526u); // 0x00160E: BSR
    ctx.pc = 0x001612u; m68k::step_one(ctx, bus, &rt); // op=0x1A18
    ctx.pc = 0x001614u; m68k::step_one(ctx, bus, &rt); // op=0xE145
    ctx.pc = 0x001616u; m68k::step_one(ctx, bus, &rt); // op=0x1A18
    ctx.d[6] = uint32_t(int32_t(16)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x001618: MOVEQ
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x00161A: MOVEQ
    ctx.pc = 0x00161Cu; m68k::step_one(ctx, bus, &rt); // op=0x21C8
    ctx.pc = 0x001620u; m68k::step_one(ctx, bus, &rt); // op=0x21CB
    ctx.pc = 0x001624u; m68k::step_one(ctx, bus, &rt); // op=0x21C0
    ctx.pc = 0x001628u; m68k::step_one(ctx, bus, &rt); // op=0x21C0
    ctx.pc = 0x00162Cu; m68k::step_one(ctx, bus, &rt); // op=0x21C0
    ctx.pc = 0x001630u; m68k::step_one(ctx, bus, &rt); // op=0x21C5
    ctx.pc = 0x001634u; m68k::step_one(ctx, bus, &rt); // op=0x21C6
L_001638:;
    // 0x001638: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_001656(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_001656:;
    ctx.pc = 0x001656u; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x7u)) goto L_0016D2; // 0x00165A: Bcc
    ctx.pc = 0x00165Cu; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x001662: MOVEQ
    ctx.pc = 0x001664u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x001668u; m68k::step_one(ctx, bus, &rt); // op=0x0678
    ctx.pc = 0x00166Eu; m68k::step_one(ctx, bus, &rt); // op=0x49F9
    ctx.pc = 0x001674u; m68k::step_one(ctx, bus, &rt); // op=0xE588
    ctx.pc = 0x001676u; m68k::step_one(ctx, bus, &rt); // op=0xE448
    ctx.pc = 0x001678u; m68k::step_one(ctx, bus, &rt); // op=0x0040
    ctx.pc = 0x00167Cu; m68k::step_one(ctx, bus, &rt); // op=0x4840
    ctx.pc = 0x00167Eu; m68k::step_one(ctx, bus, &rt); // op=0x2880
    ctx.pc = 0x001680u; m68k::step_one(ctx, bus, &rt); // op=0x594C
    ctx.pc = 0x001682u; m68k::step_one(ctx, bus, &rt); // op=0x2078
    ctx.pc = 0x001686u; m68k::step_one(ctx, bus, &rt); // op=0x2678
    ctx.pc = 0x00168Au; m68k::step_one(ctx, bus, &rt); // op=0x2038
    ctx.pc = 0x00168Eu; m68k::step_one(ctx, bus, &rt); // op=0x2238
    ctx.pc = 0x001692u; m68k::step_one(ctx, bus, &rt); // op=0x2438
    ctx.pc = 0x001696u; m68k::step_one(ctx, bus, &rt); // op=0x2A38
    ctx.pc = 0x00169Au; m68k::step_one(ctx, bus, &rt); // op=0x2C38
    ctx.pc = 0x00169Eu; m68k::step_one(ctx, bus, &rt); // op=0x43F8
L_0016A2:;
    ctx.pc = 0x0016A2u; m68k::step_one(ctx, bus, &rt); // op=0x3A7C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0016AAu); rt.call(0x0014C4u); // 0x0016A6: BSR
    ctx.pc = 0x0016AAu; m68k::step_one(ctx, bus, &rt); // op=0x5378
    if (m68k_cc(ctx, 0x7u)) goto L_0016D4; // 0x0016AE: Bcc
    ctx.pc = 0x0016B0u; m68k::step_one(ctx, bus, &rt); // op=0x5378
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_0016A2; } // 0x0016B4: Bcc
    ctx.pc = 0x0016B6u; m68k::step_one(ctx, bus, &rt); // op=0x21C8
    ctx.pc = 0x0016BAu; m68k::step_one(ctx, bus, &rt); // op=0x21CB
    ctx.pc = 0x0016BEu; m68k::step_one(ctx, bus, &rt); // op=0x21C0
    ctx.pc = 0x0016C2u; m68k::step_one(ctx, bus, &rt); // op=0x21C1
    ctx.pc = 0x0016C6u; m68k::step_one(ctx, bus, &rt); // op=0x21C2
    ctx.pc = 0x0016CAu; m68k::step_one(ctx, bus, &rt); // op=0x21C5
    ctx.pc = 0x0016CEu; m68k::step_one(ctx, bus, &rt); // op=0x21C6
L_0016D2:;
    // 0x0016D2: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_0016D4:;
    ctx.pc = 0x0016D4u; m68k::step_one(ctx, bus, &rt); // op=0x41F8
    ctx.d[0] = uint32_t(int32_t(21)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0016D8: MOVEQ
L_0016DA:;
    ctx.pc = 0x0016DAu; m68k::step_one(ctx, bus, &rt); // op=0x20E8
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[0] & 0xFFFFu) - 1u; ctx.d[0] = (ctx.d[0] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_0016DA; } // 0x0016DE: DBcc
    // 0x0016E2: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_0016E4(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_0016E4:;
    ctx.pc = 0x0016E4u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x0016EAu; m68k::step_one(ctx, bus, &rt); // op=0xD040
    ctx.pc = 0x0016ECu; m68k::step_one(ctx, bus, &rt); // op=0x3031
    ctx.pc = 0x0016F0u; m68k::step_one(ctx, bus, &rt); // op=0x43F1
    ctx.pc = 0x0016F4u; m68k::step_one(ctx, bus, &rt); // op=0x3219
L_0016F6:;
    ctx.pc = 0x0016F6u; m68k::step_one(ctx, bus, &rt); // op=0x2059
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0016F8: MOVEQ
    ctx.pc = 0x0016FAu; m68k::step_one(ctx, bus, &rt); // op=0x3019
    ctx.pc = 0x0016FCu; m68k::step_one(ctx, bus, &rt); // op=0xE588
    ctx.pc = 0x0016FEu; m68k::step_one(ctx, bus, &rt); // op=0xE448
    ctx.pc = 0x001700u; m68k::step_one(ctx, bus, &rt); // op=0x0040
    ctx.pc = 0x001704u; m68k::step_one(ctx, bus, &rt); // op=0x4840
    ctx.pc = 0x001706u; m68k::step_one(ctx, bus, &rt); // op=0x23C0
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x001710u); rt.call(0x001438u); // 0x00170C: BSR
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_0016F6; } // 0x001710: DBcc
    // 0x001714: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_001716(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_001716:;
    ctx.pc = 0x001716u; m68k::step_one(ctx, bus, &rt); // op=0x48E7
    ctx.pc = 0x00171Au; m68k::step_one(ctx, bus, &rt); // op=0x3640
    ctx.pc = 0x00171Cu; m68k::step_one(ctx, bus, &rt); // op=0x1018
    ctx.pc = 0x00171Eu; m68k::step_one(ctx, bus, &rt); // op=0x4880
    ctx.pc = 0x001720u; m68k::step_one(ctx, bus, &rt); // op=0x3A40
    ctx.pc = 0x001722u; m68k::step_one(ctx, bus, &rt); // op=0x1818
    ctx.pc = 0x001724u; m68k::step_one(ctx, bus, &rt); // op=0xE70C
    ctx.pc = 0x001726u; m68k::step_one(ctx, bus, &rt); // op=0x3458
    ctx.pc = 0x001728u; m68k::step_one(ctx, bus, &rt); // op=0xD4CB
    ctx.pc = 0x00172Au; m68k::step_one(ctx, bus, &rt); // op=0x3858
    ctx.pc = 0x00172Cu; m68k::step_one(ctx, bus, &rt); // op=0xD8CB
    ctx.pc = 0x00172Eu; m68k::step_one(ctx, bus, &rt); // op=0x1A18
    ctx.pc = 0x001730u; m68k::step_one(ctx, bus, &rt); // op=0xE145
    ctx.pc = 0x001732u; m68k::step_one(ctx, bus, &rt); // op=0x1A18
    ctx.d[6] = uint32_t(int32_t(16)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x001734: MOVEQ
    ctx.d[0] = uint32_t(int32_t(7)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x001736: MOVEQ
    ctx.pc = 0x001738u; m68k::step_one(ctx, bus, &rt); // op=0x3E06
    ctx.pc = 0x00173Au; m68k::step_one(ctx, bus, &rt); // op=0x9E40
    ctx.pc = 0x00173Cu; m68k::step_one(ctx, bus, &rt); // op=0x3205
    ctx.pc = 0x00173Eu; m68k::step_one(ctx, bus, &rt); // op=0xEE69
    ctx.pc = 0x001740u; m68k::step_one(ctx, bus, &rt); // op=0x0241
    ctx.pc = 0x001744u; m68k::step_one(ctx, bus, &rt); // op=0x3401
    ctx.pc = 0x001746u; m68k::step_one(ctx, bus, &rt); // op=0x0C41
    if (m68k_cc(ctx, 0x4u)) goto L_001750; // 0x00174A: Bcc
    ctx.d[0] = uint32_t(int32_t(6)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x00174C: MOVEQ
    ctx.pc = 0x00174Eu; m68k::step_one(ctx, bus, &rt); // op=0xE24A
L_001750:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x001754u); rt.call(0x001884u); // 0x001750: BSR
    ctx.pc = 0x001754u; m68k::step_one(ctx, bus, &rt); // op=0x0242
    ctx.pc = 0x001758u; m68k::step_one(ctx, bus, &rt); // op=0xE849
    ctx.pc = 0x00175Au; m68k::step_one(ctx, bus, &rt); // op=0xD241
    ctx.pc = 0x00175Cu; m68k::step_one(ctx, bus, &rt); rt.call(ctx.pc); return; // 0x00175C: jump table
}

void sub_0017AC(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
    goto L_0017AC;
L_001736:;
    ctx.d[0] = uint32_t(int32_t(7)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x001736: MOVEQ
    ctx.pc = 0x001738u; m68k::step_one(ctx, bus, &rt); // op=0x3E06
    ctx.pc = 0x00173Au; m68k::step_one(ctx, bus, &rt); // op=0x9E40
    ctx.pc = 0x00173Cu; m68k::step_one(ctx, bus, &rt); // op=0x3205
    ctx.pc = 0x00173Eu; m68k::step_one(ctx, bus, &rt); // op=0xEE69
    ctx.pc = 0x001740u; m68k::step_one(ctx, bus, &rt); // op=0x0241
    ctx.pc = 0x001744u; m68k::step_one(ctx, bus, &rt); // op=0x3401
    ctx.pc = 0x001746u; m68k::step_one(ctx, bus, &rt); // op=0x0C41
    if (m68k_cc(ctx, 0x4u)) goto L_001750; // 0x00174A: Bcc
    ctx.d[0] = uint32_t(int32_t(6)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x00174C: MOVEQ
    ctx.pc = 0x00174Eu; m68k::step_one(ctx, bus, &rt); // op=0xE24A
L_001750:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x001754u); rt.call(0x001884u); // 0x001750: BSR
    ctx.pc = 0x001754u; m68k::step_one(ctx, bus, &rt); // op=0x0242
    ctx.pc = 0x001758u; m68k::step_one(ctx, bus, &rt); // op=0xE849
    ctx.pc = 0x00175Au; m68k::step_one(ctx, bus, &rt); // op=0xD241
    ctx.pc = 0x00175Cu; m68k::step_one(ctx, bus, &rt); rt.call(ctx.pc); return; // 0x00175C: jump table
L_001760:;
    ctx.pc = 0x001760u; m68k::step_one(ctx, bus, &rt); // op=0x32CA
    ctx.pc = 0x001762u; m68k::step_one(ctx, bus, &rt); // op=0x524A
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[2] & 0xFFFFu) - 1u; ctx.d[2] = (ctx.d[2] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_001760; } // 0x001764: DBcc
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_001736; // 0x001768: BRA
L_0017AC:;
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_001760; // 0x0017AC: BRA
}

void sub_001884(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_001884:;
    ctx.pc = 0x001884u; m68k::step_one(ctx, bus, &rt); // op=0x9C40
    ctx.pc = 0x001886u; m68k::step_one(ctx, bus, &rt); // op=0x0C46
    if (m68k_cc(ctx, 0x4u)) goto L_001892; // 0x00188A: Bcc
    ctx.pc = 0x00188Cu; m68k::step_one(ctx, bus, &rt); // op=0x5046
    ctx.pc = 0x00188Eu; m68k::step_one(ctx, bus, &rt); // op=0xE145
    ctx.pc = 0x001890u; m68k::step_one(ctx, bus, &rt); // op=0x1A18
L_001892:;
    // 0x001892: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_001894(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_001894:;
    ctx.pc = 0x001894u; m68k::step_one(ctx, bus, &rt); // op=0x558F
    ctx.pc = 0x001896u; m68k::step_one(ctx, bus, &rt); // op=0x1F58
    ctx.pc = 0x00189Au; m68k::step_one(ctx, bus, &rt); // op=0x1E98
    ctx.pc = 0x00189Cu; m68k::step_one(ctx, bus, &rt); // op=0x3A17
    ctx.d[4] = uint32_t(int32_t(15)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x00189E: MOVEQ
L_0018A0:;
    ctx.pc = 0x0018A0u; m68k::step_one(ctx, bus, &rt); // op=0xE24D
    ctx.pc = 0x0018A2u; m68k::step_one(ctx, bus, &rt); // op=0x40C6
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[4] & 0xFFFFu) - 1u; ctx.d[4] = (ctx.d[4] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_0018B2; } // 0x0018A4: DBcc
    ctx.pc = 0x0018A8u; m68k::step_one(ctx, bus, &rt); // op=0x1F58
    ctx.pc = 0x0018ACu; m68k::step_one(ctx, bus, &rt); // op=0x1E98
    ctx.pc = 0x0018AEu; m68k::step_one(ctx, bus, &rt); // op=0x3A17
    ctx.d[4] = uint32_t(int32_t(15)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x0018B0: MOVEQ
L_0018B2:;
    ctx.pc = 0x0018B2u; m68k::step_one(ctx, bus, &rt); // op=0x44C6
    if (m68k_cc(ctx, 0x4u)) goto L_0018BA; // 0x0018B4: Bcc
    ctx.pc = 0x0018B6u; m68k::step_one(ctx, bus, &rt); // op=0x12D8
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_0018A0; // 0x0018B8: BRA
L_0018BA:;
    ctx.d[3] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[3], 32); ctx.sr &= ~0x03u; // 0x0018BA: MOVEQ
    ctx.pc = 0x0018BCu; m68k::step_one(ctx, bus, &rt); // op=0xE24D
    ctx.pc = 0x0018BEu; m68k::step_one(ctx, bus, &rt); // op=0x40C6
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[4] & 0xFFFFu) - 1u; ctx.d[4] = (ctx.d[4] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_0018CE; } // 0x0018C0: DBcc
    ctx.pc = 0x0018C4u; m68k::step_one(ctx, bus, &rt); // op=0x1F58
    ctx.pc = 0x0018C8u; m68k::step_one(ctx, bus, &rt); // op=0x1E98
    ctx.pc = 0x0018CAu; m68k::step_one(ctx, bus, &rt); // op=0x3A17
    ctx.d[4] = uint32_t(int32_t(15)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x0018CC: MOVEQ
L_0018CE:;
    ctx.pc = 0x0018CEu; m68k::step_one(ctx, bus, &rt); // op=0x44C6
    if (m68k_cc(ctx, 0x5u)) goto L_0018FE; // 0x0018D0: Bcc
    ctx.pc = 0x0018D2u; m68k::step_one(ctx, bus, &rt); // op=0xE24D
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[4] & 0xFFFFu) - 1u; ctx.d[4] = (ctx.d[4] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_0018E2; } // 0x0018D4: DBcc
    ctx.pc = 0x0018D8u; m68k::step_one(ctx, bus, &rt); // op=0x1F58
    ctx.pc = 0x0018DCu; m68k::step_one(ctx, bus, &rt); // op=0x1E98
    ctx.pc = 0x0018DEu; m68k::step_one(ctx, bus, &rt); // op=0x3A17
    ctx.d[4] = uint32_t(int32_t(15)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x0018E0: MOVEQ
L_0018E2:;
    ctx.pc = 0x0018E2u; m68k::step_one(ctx, bus, &rt); // op=0xE353
    ctx.pc = 0x0018E4u; m68k::step_one(ctx, bus, &rt); // op=0xE24D
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[4] & 0xFFFFu) - 1u; ctx.d[4] = (ctx.d[4] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_0018F4; } // 0x0018E6: DBcc
    ctx.pc = 0x0018EAu; m68k::step_one(ctx, bus, &rt); // op=0x1F58
    ctx.pc = 0x0018EEu; m68k::step_one(ctx, bus, &rt); // op=0x1E98
    ctx.pc = 0x0018F0u; m68k::step_one(ctx, bus, &rt); // op=0x3A17
    ctx.d[4] = uint32_t(int32_t(15)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x0018F2: MOVEQ
L_0018F4:;
    ctx.pc = 0x0018F4u; m68k::step_one(ctx, bus, &rt); // op=0xE353
    ctx.pc = 0x0018F6u; m68k::step_one(ctx, bus, &rt); // op=0x5243
    ctx.d[2] = uint32_t(int32_t(-1)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x0018F8: MOVEQ
    ctx.pc = 0x0018FAu; m68k::step_one(ctx, bus, &rt); // op=0x1418
    goto L_001914; // 0x0018FC: BRA
L_0018FE:;
    ctx.pc = 0x0018FEu; m68k::step_one(ctx, bus, &rt); // op=0x1018
    ctx.pc = 0x001900u; m68k::step_one(ctx, bus, &rt); // op=0x1218
    ctx.d[2] = uint32_t(int32_t(-1)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x001902: MOVEQ
    ctx.pc = 0x001904u; m68k::step_one(ctx, bus, &rt); // op=0x1401
    ctx.pc = 0x001906u; m68k::step_one(ctx, bus, &rt); // op=0xEB4A
    ctx.pc = 0x001908u; m68k::step_one(ctx, bus, &rt); // op=0x1400
    ctx.pc = 0x00190Au; m68k::step_one(ctx, bus, &rt); // op=0x0241
    if (m68k_cc(ctx, 0x7u)) goto L_001920; // 0x00190E: Bcc
    ctx.pc = 0x001910u; m68k::step_one(ctx, bus, &rt); // op=0x1601
    ctx.pc = 0x001912u; m68k::step_one(ctx, bus, &rt); // op=0x5243
L_001914:;
    ctx.pc = 0x001914u; m68k::step_one(ctx, bus, &rt); // op=0x1031
    ctx.pc = 0x001918u; m68k::step_one(ctx, bus, &rt); // op=0x12C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[3] & 0xFFFFu) - 1u; ctx.d[3] = (ctx.d[3] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_001914; } // 0x00191A: DBcc
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_0018A0; // 0x00191E: BRA
L_001920:;
    ctx.pc = 0x001920u; m68k::step_one(ctx, bus, &rt); // op=0x1218
    if (m68k_cc(ctx, 0x7u)) goto L_001930; // 0x001922: Bcc
    ctx.pc = 0x001924u; m68k::step_one(ctx, bus, &rt); // op=0x0C01
    if (m68k_cc(ctx, 0x7u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_0018A0; } // 0x001928: Bcc
    ctx.pc = 0x00192Cu; m68k::step_one(ctx, bus, &rt); // op=0x1601
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_001914; // 0x00192E: BRA
L_001930:;
    ctx.pc = 0x001930u; m68k::step_one(ctx, bus, &rt); // op=0x548F
    // 0x001932: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_001934(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_001934:;
    ctx.d[2] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x001934: MOVEQ
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x001936: MOVEQ
    ctx.pc = 0x001938u; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x00193Cu; m68k::step_one(ctx, bus, &rt); // op=0xD040
    ctx.pc = 0x00193Eu; m68k::step_one(ctx, bus, &rt); // op=0x303B
    ctx.pc = 0x001942u; m68k::step_one(ctx, bus, &rt); rt.call(ctx.pc); return; // 0x001942: jump table
}

void sub_001946(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_001946:;
    ctx.pc = 0x001946u; m68k::step_one(ctx, bus, &rt); // op=0x0016
    ctx.pc = 0x00194Au; m68k::step_one(ctx, bus, &rt); // op=0x00F6
    ctx.pc = 0x001952u; m68k::step_one(ctx, bus, &rt); // op=0x0016
    ctx.pc = 0x001956u; m68k::step_one(ctx, bus, &rt); // op=0x0000
    goto L_001962; // 0x00195A: BRA
L_001962:;
    ctx.pc = 0x001962u; m68k::step_one(ctx, bus, &rt); // op=0x5378
    if (m68k_cc(ctx, 0xAu)) goto L_001988; // 0x001966: Bcc
    ctx.pc = 0x001968u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x00196Eu; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x001972u; m68k::step_one(ctx, bus, &rt); // op=0x5278
    ctx.pc = 0x001976u; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.pc = 0x00197Au; m68k::step_one(ctx, bus, &rt); // op=0xE748
    ctx.pc = 0x00197Cu; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.pc = 0x001980u; m68k::step_one(ctx, bus, &rt); // op=0x22F0
    ctx.pc = 0x001984u; m68k::step_one(ctx, bus, &rt); // op=0x22B0
L_001988:;
    // 0x001988: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_001954(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_001954:;
    ctx.pc = 0x001954u; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    goto L_001962; // 0x00195A: BRA
L_001962:;
    ctx.pc = 0x001962u; m68k::step_one(ctx, bus, &rt); // op=0x5378
    if (m68k_cc(ctx, 0xAu)) goto L_001988; // 0x001966: Bcc
    ctx.pc = 0x001968u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x00196Eu; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x001972u; m68k::step_one(ctx, bus, &rt); // op=0x5278
    ctx.pc = 0x001976u; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.pc = 0x00197Au; m68k::step_one(ctx, bus, &rt); // op=0xE748
    ctx.pc = 0x00197Cu; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.pc = 0x001980u; m68k::step_one(ctx, bus, &rt); // op=0x22F0
    ctx.pc = 0x001984u; m68k::step_one(ctx, bus, &rt); // op=0x22B0
L_001988:;
    // 0x001988: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_001D80(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_001D80:;
    ctx.pc = 0x001D80u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x001D86: MOVEQ
    ctx.pc = 0x001D88u; m68k::step_one(ctx, bus, &rt); // op=0x41F8
    ctx.pc = 0x001D8Cu; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x001D90u; m68k::step_one(ctx, bus, &rt); // op=0xD0C0
    ctx.d[1] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x001D92: MOVEQ
    ctx.pc = 0x001D94u; m68k::step_one(ctx, bus, &rt); // op=0x1038
L_001D98:;
    ctx.pc = 0x001D98u; m68k::step_one(ctx, bus, &rt); // op=0x30C1
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[0] & 0xFFFFu) - 1u; ctx.d[0] = (ctx.d[0] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_001D98; } // 0x001D9A: DBcc
    ctx.pc = 0x001D9Eu; m68k::step_one(ctx, bus, &rt); // op=0x383C
L_001DA2:;
    ctx.pc = 0x001DA2u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x001DACu); rt.call(0x002984u); // 0x001DA8: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x001DAEu); rt.call(0x001DB8u); // 0x001DAC: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x001DB2u); rt.call(0x0015E4u); // 0x001DAE: BSR
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[4] & 0xFFFFu) - 1u; ctx.d[4] = (ctx.d[4] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_001DA2; } // 0x001DB2: DBcc
    // 0x001DB6: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_001D86(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_001D86:;
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x001D86: MOVEQ
    ctx.pc = 0x001D88u; m68k::step_one(ctx, bus, &rt); // op=0x41F8
    ctx.pc = 0x001D8Cu; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x001D90u; m68k::step_one(ctx, bus, &rt); // op=0xD0C0
    ctx.d[1] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x001D92: MOVEQ
    ctx.pc = 0x001D94u; m68k::step_one(ctx, bus, &rt); // op=0x1038
L_001D98:;
    ctx.pc = 0x001D98u; m68k::step_one(ctx, bus, &rt); // op=0x30C1
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[0] & 0xFFFFu) - 1u; ctx.d[0] = (ctx.d[0] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_001D98; } // 0x001D9A: DBcc
    ctx.pc = 0x001D9Eu; m68k::step_one(ctx, bus, &rt); // op=0x383C
L_001DA2:;
    ctx.pc = 0x001DA2u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x001DACu); rt.call(0x002984u); // 0x001DA8: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x001DAEu); rt.call(0x001DB8u); // 0x001DAC: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x001DB2u); rt.call(0x0015E4u); // 0x001DAE: BSR
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[4] & 0xFFFFu) - 1u; ctx.d[4] = (ctx.d[4] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_001DA2; } // 0x001DB2: DBcc
    // 0x001DB6: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_001DB8(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_001DB8:;
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x001DB8: MOVEQ
    ctx.pc = 0x001DBAu; m68k::step_one(ctx, bus, &rt); // op=0x41F8
    ctx.pc = 0x001DBEu; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.pc = 0x001DC2u; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x001DC6u; m68k::step_one(ctx, bus, &rt); // op=0xD0C0
    ctx.pc = 0x001DC8u; m68k::step_one(ctx, bus, &rt); // op=0xD2C0
    ctx.pc = 0x001DCAu; m68k::step_one(ctx, bus, &rt); // op=0x1038
L_001DCE:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x001DD0u); rt.call(0x001DFAu); // 0x001DCE: BSR
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[0] & 0xFFFFu) - 1u; ctx.d[0] = (ctx.d[0] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_001DCE; } // 0x001DD0: DBcc
    ctx.pc = 0x001DD4u; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x6u)) goto L_001DF8; // 0x001DDA: Bcc
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x001DDC: MOVEQ
    ctx.pc = 0x001DDEu; m68k::step_one(ctx, bus, &rt); // op=0x41F8
    ctx.pc = 0x001DE2u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.pc = 0x001DE6u; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x001DEAu; m68k::step_one(ctx, bus, &rt); // op=0xD0C0
    ctx.pc = 0x001DECu; m68k::step_one(ctx, bus, &rt); // op=0xD2C0
    ctx.pc = 0x001DEEu; m68k::step_one(ctx, bus, &rt); // op=0x1038
L_001DF2:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x001DF4u); rt.call(0x001DFAu); // 0x001DF2: BSR
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[0] & 0xFFFFu) - 1u; ctx.d[0] = (ctx.d[0] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_001DF2; } // 0x001DF4: DBcc
L_001DF8:;
    // 0x001DF8: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_001DFA(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_001DFA:;
    ctx.pc = 0x001DFAu; m68k::step_one(ctx, bus, &rt); // op=0x3419
    ctx.pc = 0x001DFCu; m68k::step_one(ctx, bus, &rt); // op=0x3610
    ctx.pc = 0x001DFEu; m68k::step_one(ctx, bus, &rt); // op=0xB642
    if (m68k_cc(ctx, 0x7u)) goto L_001E22; // 0x001E00: Bcc
    ctx.pc = 0x001E02u; m68k::step_one(ctx, bus, &rt); // op=0x3203
    ctx.pc = 0x001E04u; m68k::step_one(ctx, bus, &rt); // op=0x0641
    ctx.pc = 0x001E08u; m68k::step_one(ctx, bus, &rt); // op=0xB242
    if (m68k_cc(ctx, 0x2u)) goto L_001E10; // 0x001E0A: Bcc
    ctx.pc = 0x001E0Cu; m68k::step_one(ctx, bus, &rt); // op=0x30C1
    // 0x001E0E: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_001E10:;
    ctx.pc = 0x001E10u; m68k::step_one(ctx, bus, &rt); // op=0x3203
    ctx.pc = 0x001E12u; m68k::step_one(ctx, bus, &rt); // op=0x0641
    ctx.pc = 0x001E16u; m68k::step_one(ctx, bus, &rt); // op=0xB242
    if (m68k_cc(ctx, 0x2u)) goto L_001E1E; // 0x001E18: Bcc
    ctx.pc = 0x001E1Au; m68k::step_one(ctx, bus, &rt); // op=0x30C1
    // 0x001E1C: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_001E1E:;
    ctx.pc = 0x001E1Eu; m68k::step_one(ctx, bus, &rt); // op=0x5458
    // 0x001E20: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_001E22:;
    ctx.pc = 0x001E22u; m68k::step_one(ctx, bus, &rt); // op=0x5448
    // 0x001E24: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_001E26(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_001E26:;
    ctx.pc = 0x001E26u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x001E2Cu; m68k::step_one(ctx, bus, &rt); // op=0x383C
L_001E30:;
    ctx.pc = 0x001E30u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x001E3Au); rt.call(0x002984u); // 0x001E36: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x001E3Cu); rt.call(0x001E46u); // 0x001E3A: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x001E40u); rt.call(0x0015E4u); // 0x001E3C: BSR
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[4] & 0xFFFFu) - 1u; ctx.d[4] = (ctx.d[4] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_001E30; } // 0x001E40: DBcc
    // 0x001E44: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_001E46(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_001E46:;
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x001E46: MOVEQ
    ctx.pc = 0x001E48u; m68k::step_one(ctx, bus, &rt); // op=0x41F8
    ctx.pc = 0x001E4Cu; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x001E50u; m68k::step_one(ctx, bus, &rt); // op=0xD0C0
    ctx.pc = 0x001E52u; m68k::step_one(ctx, bus, &rt); // op=0x1038
L_001E56:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x001E58u); rt.call(0x001E74u); // 0x001E56: BSR
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[0] & 0xFFFFu) - 1u; ctx.d[0] = (ctx.d[0] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_001E56; } // 0x001E58: DBcc
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x001E5C: MOVEQ
    ctx.pc = 0x001E5Eu; m68k::step_one(ctx, bus, &rt); // op=0x41F8
    ctx.pc = 0x001E62u; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x001E66u; m68k::step_one(ctx, bus, &rt); // op=0xD0C0
    ctx.pc = 0x001E68u; m68k::step_one(ctx, bus, &rt); // op=0x1038
L_001E6C:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x001E6Eu); rt.call(0x001E74u); // 0x001E6C: BSR
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[0] & 0xFFFFu) - 1u; ctx.d[0] = (ctx.d[0] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_001E6C; } // 0x001E6E: DBcc
    // 0x001E72: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_001E74(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_001E74:;
    ctx.pc = 0x001E74u; m68k::step_one(ctx, bus, &rt); // op=0x3410
    if (m68k_cc(ctx, 0x7u)) goto L_001EA0; // 0x001E76: Bcc
    ctx.pc = 0x001E78u; m68k::step_one(ctx, bus, &rt); // op=0x3202
    ctx.pc = 0x001E7Au; m68k::step_one(ctx, bus, &rt); // op=0x0241
    if (m68k_cc(ctx, 0x7u)) goto L_001E84; // 0x001E7E: Bcc
    ctx.pc = 0x001E80u; m68k::step_one(ctx, bus, &rt); // op=0x5558
    // 0x001E82: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_001E84:;
    ctx.pc = 0x001E84u; m68k::step_one(ctx, bus, &rt); // op=0x3202
    ctx.pc = 0x001E86u; m68k::step_one(ctx, bus, &rt); // op=0x0241
    if (m68k_cc(ctx, 0x7u)) goto L_001E92; // 0x001E8A: Bcc
    ctx.pc = 0x001E8Cu; m68k::step_one(ctx, bus, &rt); // op=0x0458
    // 0x001E90: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_001E92:;
    ctx.pc = 0x001E92u; m68k::step_one(ctx, bus, &rt); // op=0x3202
    ctx.pc = 0x001E94u; m68k::step_one(ctx, bus, &rt); // op=0x0241
    if (m68k_cc(ctx, 0x7u)) goto L_001EA0; // 0x001E98: Bcc
    ctx.pc = 0x001E9Au; m68k::step_one(ctx, bus, &rt); // op=0x0458
    // 0x001E9E: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_001EA0:;
    ctx.pc = 0x001EA0u; m68k::step_one(ctx, bus, &rt); // op=0x5448
    // 0x001EA2: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_001EA4(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_001EA4:;
    ctx.pc = 0x001EA4u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x001EAA: MOVEQ
    ctx.pc = 0x001EACu; m68k::step_one(ctx, bus, &rt); // op=0x41F8
    ctx.pc = 0x001EB0u; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x001EB4u; m68k::step_one(ctx, bus, &rt); // op=0xD0C0
    ctx.pc = 0x001EB6u; m68k::step_one(ctx, bus, &rt); // op=0x323C
    ctx.pc = 0x001EBAu; m68k::step_one(ctx, bus, &rt); // op=0x1038
L_001EBE:;
    ctx.pc = 0x001EBEu; m68k::step_one(ctx, bus, &rt); // op=0x30C1
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[0] & 0xFFFFu) - 1u; ctx.d[0] = (ctx.d[0] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_001EBE; } // 0x001EC0: DBcc
    ctx.pc = 0x001EC4u; m68k::step_one(ctx, bus, &rt); // op=0x383C
L_001EC8:;
    ctx.pc = 0x001EC8u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x001ED2u); rt.call(0x002984u); // 0x001ECE: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x001ED4u); rt.call(0x001EDEu); // 0x001ED2: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x001ED8u); rt.call(0x0015E4u); // 0x001ED4: BSR
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[4] & 0xFFFFu) - 1u; ctx.d[4] = (ctx.d[4] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_001EC8; } // 0x001ED8: DBcc
    // 0x001EDC: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_001EDE(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_001EDE:;
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x001EDE: MOVEQ
    ctx.pc = 0x001EE0u; m68k::step_one(ctx, bus, &rt); // op=0x41F8
    ctx.pc = 0x001EE4u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.pc = 0x001EE8u; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x001EECu; m68k::step_one(ctx, bus, &rt); // op=0xD0C0
    ctx.pc = 0x001EEEu; m68k::step_one(ctx, bus, &rt); // op=0xD2C0
    ctx.pc = 0x001EF0u; m68k::step_one(ctx, bus, &rt); // op=0x1038
L_001EF4:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x001EF6u); rt.call(0x001F20u); // 0x001EF4: BSR
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[0] & 0xFFFFu) - 1u; ctx.d[0] = (ctx.d[0] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_001EF4; } // 0x001EF6: DBcc
    ctx.pc = 0x001EFAu; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x6u)) goto L_001F1E; // 0x001F00: Bcc
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x001F02: MOVEQ
    ctx.pc = 0x001F04u; m68k::step_one(ctx, bus, &rt); // op=0x41F8
    ctx.pc = 0x001F08u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.pc = 0x001F0Cu; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x001F10u; m68k::step_one(ctx, bus, &rt); // op=0xD0C0
    ctx.pc = 0x001F12u; m68k::step_one(ctx, bus, &rt); // op=0xD2C0
    ctx.pc = 0x001F14u; m68k::step_one(ctx, bus, &rt); // op=0x1038
L_001F18:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x001F1Au); rt.call(0x001F20u); // 0x001F18: BSR
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[0] & 0xFFFFu) - 1u; ctx.d[0] = (ctx.d[0] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_001F18; } // 0x001F1A: DBcc
L_001F1E:;
    // 0x001F1E: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_001F20(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_001F20:;
    ctx.pc = 0x001F20u; m68k::step_one(ctx, bus, &rt); // op=0x3419
    ctx.pc = 0x001F22u; m68k::step_one(ctx, bus, &rt); // op=0x3610
    ctx.pc = 0x001F24u; m68k::step_one(ctx, bus, &rt); // op=0xB642
    if (m68k_cc(ctx, 0x7u)) goto L_001F4C; // 0x001F26: Bcc
    ctx.pc = 0x001F28u; m68k::step_one(ctx, bus, &rt); // op=0x3203
    ctx.pc = 0x001F2Au; m68k::step_one(ctx, bus, &rt); // op=0x0441
    if (m68k_cc(ctx, 0x5u)) goto L_001F38; // 0x001F2E: Bcc
    ctx.pc = 0x001F30u; m68k::step_one(ctx, bus, &rt); // op=0xB242
    if (m68k_cc(ctx, 0x5u)) goto L_001F38; // 0x001F32: Bcc
    ctx.pc = 0x001F34u; m68k::step_one(ctx, bus, &rt); // op=0x30C1
    // 0x001F36: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_001F38:;
    ctx.pc = 0x001F38u; m68k::step_one(ctx, bus, &rt); // op=0x3203
    ctx.pc = 0x001F3Au; m68k::step_one(ctx, bus, &rt); // op=0x0441
    if (m68k_cc(ctx, 0x5u)) goto L_001F48; // 0x001F3E: Bcc
    ctx.pc = 0x001F40u; m68k::step_one(ctx, bus, &rt); // op=0xB242
    if (m68k_cc(ctx, 0x5u)) goto L_001F48; // 0x001F42: Bcc
    ctx.pc = 0x001F44u; m68k::step_one(ctx, bus, &rt); // op=0x30C1
    // 0x001F46: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_001F48:;
    ctx.pc = 0x001F48u; m68k::step_one(ctx, bus, &rt); // op=0x5558
    // 0x001F4A: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_001F4C:;
    ctx.pc = 0x001F4Cu; m68k::step_one(ctx, bus, &rt); // op=0x5448
    // 0x001F4E: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_001F50(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_001F50:;
    ctx.pc = 0x001F50u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x001F56u; m68k::step_one(ctx, bus, &rt); // op=0x383C
L_001F5A:;
    ctx.pc = 0x001F5Au; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x001F64u); rt.call(0x002984u); // 0x001F60: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x001F66u); rt.call(0x001F70u); // 0x001F64: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x001F6Au); rt.call(0x0015E4u); // 0x001F66: BSR
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[4] & 0xFFFFu) - 1u; ctx.d[4] = (ctx.d[4] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_001F5A; } // 0x001F6A: DBcc
    // 0x001F6E: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_001F70(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_001F70:;
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x001F70: MOVEQ
    ctx.pc = 0x001F72u; m68k::step_one(ctx, bus, &rt); // op=0x41F8
    ctx.pc = 0x001F76u; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x001F7Au; m68k::step_one(ctx, bus, &rt); // op=0xD0C0
    ctx.pc = 0x001F7Cu; m68k::step_one(ctx, bus, &rt); // op=0x1038
L_001F80:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x001F82u); rt.call(0x001F9Eu); // 0x001F80: BSR
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[0] & 0xFFFFu) - 1u; ctx.d[0] = (ctx.d[0] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_001F80; } // 0x001F82: DBcc
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x001F86: MOVEQ
    ctx.pc = 0x001F88u; m68k::step_one(ctx, bus, &rt); // op=0x41F8
    ctx.pc = 0x001F8Cu; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x001F90u; m68k::step_one(ctx, bus, &rt); // op=0xD0C0
    ctx.pc = 0x001F92u; m68k::step_one(ctx, bus, &rt); // op=0x1038
L_001F96:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x001F98u); rt.call(0x001F9Eu); // 0x001F96: BSR
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[0] & 0xFFFFu) - 1u; ctx.d[0] = (ctx.d[0] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_001F96; } // 0x001F98: DBcc
    // 0x001F9C: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_001F9E(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_001F9E:;
    ctx.pc = 0x001F9Eu; m68k::step_one(ctx, bus, &rt); // op=0x3410
    ctx.pc = 0x001FA0u; m68k::step_one(ctx, bus, &rt); // op=0x0C42
    if (m68k_cc(ctx, 0x7u)) goto L_001FDA; // 0x001FA4: Bcc
    ctx.pc = 0x001FA6u; m68k::step_one(ctx, bus, &rt); // op=0x3202
    ctx.pc = 0x001FA8u; m68k::step_one(ctx, bus, &rt); // op=0x0241
    ctx.pc = 0x001FACu; m68k::step_one(ctx, bus, &rt); // op=0x0C41
    if (m68k_cc(ctx, 0x7u)) goto L_001FB6; // 0x001FB0: Bcc
    ctx.pc = 0x001FB2u; m68k::step_one(ctx, bus, &rt); // op=0x5458
    // 0x001FB4: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_001FB6:;
    ctx.pc = 0x001FB6u; m68k::step_one(ctx, bus, &rt); // op=0x3202
    ctx.pc = 0x001FB8u; m68k::step_one(ctx, bus, &rt); // op=0x0241
    ctx.pc = 0x001FBCu; m68k::step_one(ctx, bus, &rt); // op=0x0C41
    if (m68k_cc(ctx, 0x7u)) goto L_001FC8; // 0x001FC0: Bcc
    ctx.pc = 0x001FC2u; m68k::step_one(ctx, bus, &rt); // op=0x0658
    // 0x001FC6: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_001FC8:;
    ctx.pc = 0x001FC8u; m68k::step_one(ctx, bus, &rt); // op=0x3202
    ctx.pc = 0x001FCAu; m68k::step_one(ctx, bus, &rt); // op=0x0241
    ctx.pc = 0x001FCEu; m68k::step_one(ctx, bus, &rt); // op=0x0C41
    if (m68k_cc(ctx, 0x7u)) goto L_001FDA; // 0x001FD2: Bcc
    ctx.pc = 0x001FD4u; m68k::step_one(ctx, bus, &rt); // op=0x0658
    // 0x001FD8: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_001FDA:;
    ctx.pc = 0x001FDAu; m68k::step_one(ctx, bus, &rt); // op=0x5448
    // 0x001FDC: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_001FDE(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_001FDE:;
    ctx.pc = 0x001FDEu; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x6u)) goto L_00203E; // 0x001FE2: Bcc
    ctx.pc = 0x001FE4u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.pc = 0x001FE8u; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.d[1] = uint32_t(int32_t(5)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x001FEE: MOVEQ
    ctx.pc = 0x001FF0u; m68k::step_one(ctx, bus, &rt); // op=0x3038
L_001FF4:;
    if (m68k_cc(ctx, 0xAu)) goto L_001FFE; // 0x001FF4: Bcc
    ctx.pc = 0x001FF6u; m68k::step_one(ctx, bus, &rt); // op=0x5448
    ctx.pc = 0x001FF8u; m68k::step_one(ctx, bus, &rt); // op=0x5341
    ctx.pc = 0x001FFAu; m68k::step_one(ctx, bus, &rt); // op=0x5440
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_001FF4; // 0x001FFC: BRA
L_001FFE:;
    ctx.pc = 0x001FFEu; m68k::step_one(ctx, bus, &rt); // op=0x3400
    ctx.pc = 0x002000u; m68k::step_one(ctx, bus, &rt); // op=0x0242
    if (m68k_cc(ctx, 0x6u)) goto L_002008; // 0x002004: Bcc
    ctx.pc = 0x002006u; m68k::step_one(ctx, bus, &rt); // op=0x5440
L_002008:;
    ctx.pc = 0x002008u; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0x4u)) goto L_002012; // 0x00200C: Bcc
    ctx.pc = 0x00200Eu; m68k::step_one(ctx, bus, &rt); // op=0x3398
L_002012:;
    ctx.pc = 0x002012u; m68k::step_one(ctx, bus, &rt); // op=0x5440
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_001FFE; } // 0x002014: DBcc
    ctx.pc = 0x002018u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x00201Cu; m68k::step_one(ctx, bus, &rt); // op=0x5440
    ctx.pc = 0x00201Eu; m68k::step_one(ctx, bus, &rt); // op=0x3400
    ctx.pc = 0x002020u; m68k::step_one(ctx, bus, &rt); // op=0x0242
    if (m68k_cc(ctx, 0x6u)) goto L_002028; // 0x002024: Bcc
    ctx.pc = 0x002026u; m68k::step_one(ctx, bus, &rt); // op=0x5440
L_002028:;
    ctx.pc = 0x002028u; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0xDu)) goto L_002036; // 0x00202C: Bcc
    ctx.pc = 0x00202Eu; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.d[0] = uint32_t(int32_t(-12)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x002034: MOVEQ
L_002036:;
    ctx.pc = 0x002036u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.d[0] = uint32_t(int32_t(1)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x00203A: MOVEQ
    // 0x00203C: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_00203E:;
    ctx.pc = 0x00203Eu; m68k::step_one(ctx, bus, &rt); // op=0x5338
    if (m68k_cc(ctx, 0xAu)) goto L_002090; // 0x002042: Bcc
    ctx.pc = 0x002044u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x00204Au; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x00204Eu; m68k::step_one(ctx, bus, &rt); // op=0x0640
    ctx.pc = 0x002052u; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0x5u)) goto L_00205C; // 0x002056: Bcc
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x002058: MOVEQ
    // 0x00205A: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_00205C:;
    ctx.pc = 0x00205Cu; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x002060u; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.pc = 0x002066u; m68k::step_one(ctx, bus, &rt); // op=0x41F0
    ctx.pc = 0x00206Au; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.pc = 0x00206Eu; m68k::step_one(ctx, bus, &rt); // op=0x22D8
    ctx.pc = 0x002070u; m68k::step_one(ctx, bus, &rt); // op=0x22D8
    ctx.pc = 0x002072u; m68k::step_one(ctx, bus, &rt); // op=0x3298
    ctx.pc = 0x002074u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x002078: MOVEQ
    ctx.d[1] = uint32_t(int32_t(44)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x00207A: MOVEQ
L_00207C:;
    ctx.pc = 0x00207Cu; m68k::step_one(ctx, bus, &rt); // op=0x3400
    ctx.pc = 0x00207Eu; m68k::step_one(ctx, bus, &rt); // op=0x0242
    if (m68k_cc(ctx, 0x6u)) goto L_002086; // 0x002082: Bcc
    ctx.pc = 0x002084u; m68k::step_one(ctx, bus, &rt); // op=0x5440
L_002086:;
    ctx.pc = 0x002086u; m68k::step_one(ctx, bus, &rt); // op=0x3390
    ctx.pc = 0x00208Au; m68k::step_one(ctx, bus, &rt); // op=0x5440
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00207C; } // 0x00208C: DBcc
L_002090:;
    ctx.d[0] = uint32_t(int32_t(1)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x002090: MOVEQ
    // 0x002092: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_0020D0(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_0020D0:;
    ctx.pc = 0x0020D0u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x0020D6u; m68k::step_one(ctx, bus, &rt); // op=0xE748
    ctx.pc = 0x0020D8u; m68k::step_one(ctx, bus, &rt); // op=0xD2C0
    ctx.pc = 0x0020DAu; m68k::step_one(ctx, bus, &rt); // op=0x2459
    ctx.pc = 0x0020DCu; m68k::step_one(ctx, bus, &rt); // op=0x3659
    ctx.pc = 0x0020DEu; m68k::step_one(ctx, bus, &rt); // op=0xD6FC
    ctx.pc = 0x0020E2u; m68k::step_one(ctx, bus, &rt); // op=0x3E19
L_0020E4:;
    ctx.pc = 0x0020E4u; m68k::step_one(ctx, bus, &rt); // op=0x26DA
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[7] & 0xFFFFu) - 1u; ctx.d[7] = (ctx.d[7] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_0020E4; } // 0x0020E6: DBcc
    // 0x0020EA: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_0020EC(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_0020EC:;
    ctx.pc = 0x0020ECu; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x0020F2u; m68k::step_one(ctx, bus, &rt); // op=0xE748
    ctx.pc = 0x0020F4u; m68k::step_one(ctx, bus, &rt); // op=0xD2C0
    ctx.pc = 0x0020F6u; m68k::step_one(ctx, bus, &rt); // op=0x2459
    ctx.pc = 0x0020F8u; m68k::step_one(ctx, bus, &rt); // op=0x3659
    ctx.pc = 0x0020FAu; m68k::step_one(ctx, bus, &rt); // op=0x3E19
L_0020FC:;
    ctx.pc = 0x0020FCu; m68k::step_one(ctx, bus, &rt); // op=0x26DA
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[7] & 0xFFFFu) - 1u; ctx.d[7] = (ctx.d[7] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_0020FC; } // 0x0020FE: DBcc
    // 0x002102: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_002104(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_002104:;
    ctx.pc = 0x002104u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x00210Au; m68k::step_one(ctx, bus, &rt); // op=0xE748
    ctx.pc = 0x00210Cu; m68k::step_one(ctx, bus, &rt); // op=0xD2C0
    ctx.pc = 0x00210Eu; m68k::step_one(ctx, bus, &rt); // op=0x2459
    ctx.pc = 0x002110u; m68k::step_one(ctx, bus, &rt); // op=0x3659
    ctx.pc = 0x002112u; m68k::step_one(ctx, bus, &rt); // op=0x96FC
    ctx.pc = 0x002116u; m68k::step_one(ctx, bus, &rt); // op=0x3E19
L_002118:;
    ctx.pc = 0x002118u; m68k::step_one(ctx, bus, &rt); // op=0x26DA
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[7] & 0xFFFFu) - 1u; ctx.d[7] = (ctx.d[7] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_002118; } // 0x00211A: DBcc
    // 0x00211E: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_002120(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_002120:;
    ctx.pc = 0x002120u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x002126u; m68k::step_one(ctx, bus, &rt); // op=0xE748
    ctx.pc = 0x002128u; m68k::step_one(ctx, bus, &rt); // op=0xD2C0
    ctx.pc = 0x00212Au; m68k::step_one(ctx, bus, &rt); // op=0x2459
    ctx.pc = 0x00212Cu; m68k::step_one(ctx, bus, &rt); // op=0x3659
    ctx.pc = 0x00212Eu; m68k::step_one(ctx, bus, &rt); // op=0x96FC
    ctx.pc = 0x002132u; m68k::step_one(ctx, bus, &rt); // op=0x3E19
L_002134:;
    ctx.pc = 0x002134u; m68k::step_one(ctx, bus, &rt); // op=0x26DA
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[7] & 0xFFFFu) - 1u; ctx.d[7] = (ctx.d[7] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_002134; } // 0x002136: DBcc
    // 0x00213A: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_00297C(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_00297C:;
    ctx.pc = 0x00297Cu; m68k::step_one(ctx, bus, &rt); // op=0x0238
    if (m68k_cc(ctx, 0x6u)) goto L_00298E; // 0x002982: Bcc
    ctx.pc = 0x002984u; m68k::step_one(ctx, bus, &rt); // op=0x46FC
L_002988:;
    ctx.pc = 0x002988u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_002988; } // 0x00298C: Bcc
L_00298E:;
    // 0x00298E: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_002984(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_002984:;
    ctx.pc = 0x002984u; m68k::step_one(ctx, bus, &rt); // op=0x46FC
L_002988:;
    ctx.pc = 0x002988u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_002988; } // 0x00298C: Bcc
    // 0x00298E: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_0029B6(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_0029B6:;
    ctx.pc = 0x0029B6u; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.pc = 0x0029BAu; m68k::step_one(ctx, bus, &rt); // op=0xD040
    ctx.pc = 0x0029BCu; m68k::step_one(ctx, bus, &rt); // op=0x0640
    ctx.pc = 0x0029C0u; m68k::step_one(ctx, bus, &rt); // op=0x323B
    ctx.pc = 0x0029C4u; m68k::step_one(ctx, bus, &rt); // op=0x0440
    ctx.pc = 0x0029C8u; m68k::step_one(ctx, bus, &rt); // op=0x303B
    // 0x0029CC: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_002DC4(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_002DC4:;
    ctx.pc = 0x002DC4u; m68k::step_one(ctx, bus, &rt); // op=0x103C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002DCCu); rt.call(0x001394u); // 0x002DC8: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002DD0u); rt.call(0x0015D6u); // 0x002DCC: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002DD4u); rt.call(0x001E26u); // 0x002DD0: BSR
    ctx.pc = 0x002DD4u; m68k::step_one(ctx, bus, &rt); // op=0x4DF9
    ctx.pc = 0x002DDAu; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x002DDEu; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x002DE2u; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x002DE6u; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x002DEAu; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x002DEEu; m68k::step_one(ctx, bus, &rt); // op=0x4238
    ctx.pc = 0x002DF2u; m68k::step_one(ctx, bus, &rt); // op=0x46FC
    ctx.pc = 0x002DF6u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x002DFAu; m68k::step_one(ctx, bus, &rt); // op=0x0200
    ctx.pc = 0x002DFEu; m68k::step_one(ctx, bus, &rt); // op=0x33C0
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002E08u); rt.call(0x0012C4u); // 0x002E04: BSR
    ctx.pc = 0x002E08u; m68k::step_one(ctx, bus, &rt); // op=0x23FC
    ctx.pc = 0x002E12u; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002E1Cu); rt.call(0x001438u); // 0x002E18: BSR
    ctx.pc = 0x002E1Cu; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x002E22u; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.pc = 0x002E28u; m68k::step_one(ctx, bus, &rt); // op=0x303C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002E30u); rt.call(0x001716u); // 0x002E2C: BSR
    ctx.pc = 0x002E30u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x002E36u; m68k::step_one(ctx, bus, &rt); // op=0x203C
    ctx.d[1] = uint32_t(int32_t(23)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x002E3C: MOVEQ
    ctx.d[2] = uint32_t(int32_t(7)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x002E3E: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002E44u); rt.call(0x001418u); // 0x002E40: BSR
    ctx.pc = 0x002E44u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x002E4Au; m68k::step_one(ctx, bus, &rt); // op=0x203C
    ctx.d[1] = uint32_t(int32_t(39)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x002E50: MOVEQ
    ctx.d[2] = uint32_t(int32_t(27)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x002E52: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002E58u); rt.call(0x001418u); // 0x002E54: BSR
    ctx.pc = 0x002E58u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0xBu)) goto L_002E74; // 0x002E5C: Bcc
    ctx.pc = 0x002E60u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x002E66u; m68k::step_one(ctx, bus, &rt); // op=0x203C
    ctx.d[1] = uint32_t(int32_t(2)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x002E6C: MOVEQ
    ctx.d[2] = uint32_t(int32_t(1)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x002E6E: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002E74u); rt.call(0x001418u); // 0x002E70: BSR
L_002E74:;
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x002E74: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002E7Au); rt.call(0x0020ECu); // 0x002E76: BSR
    ctx.pc = 0x002E7Au; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x002E80u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x002E86u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x002E8Cu; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x002E92u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x002E96u; m68k::step_one(ctx, bus, &rt); // op=0x0000
    ctx.pc = 0x002E9Au; m68k::step_one(ctx, bus, &rt); // op=0x33C0
L_002EA0:;
    ctx.pc = 0x002EA0u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002EAAu); rt.call(0x002984u); // 0x002EA6: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002EAEu); rt.call(0x001FDEu); // 0x002EAA: BSR
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_002EA0; } // 0x002EAE: Bcc
    ctx.pc = 0x002EB0u; m68k::step_one(ctx, bus, &rt); // op=0x103C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002EB8u); rt.call(0x001394u); // 0x002EB4: BSR
    ctx.pc = 0x002EB8u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002EC2u); rt.call(0x00297Cu); // 0x002EBE: BSR
    ctx.pc = 0x002EC2u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
L_002EC8:;
    ctx.pc = 0x002EC8u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002ED2u); rt.call(0x00297Cu); // 0x002ECE: BSR
    ctx.pc = 0x002ED2u; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x7u)) goto L_002EE0; // 0x002ED6: Bcc
    ctx.pc = 0x002ED8u; m68k::step_one(ctx, bus, &rt); // op=0x0238
    if (m68k_cc(ctx, 0x7u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_002EC8; } // 0x002EDE: Bcc
L_002EE0:;
    ctx.pc = 0x002EE0u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    // 0x002EE6: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_002EE8(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_002EE8:;
    ctx.pc = 0x002EE8u; m68k::step_one(ctx, bus, &rt); // op=0x103C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002EF0u); rt.call(0x001394u); // 0x002EEC: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002EF4u); rt.call(0x0015D6u); // 0x002EF0: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002EF8u); rt.call(0x001E26u); // 0x002EF4: BSR
    ctx.pc = 0x002EF8u; m68k::step_one(ctx, bus, &rt); // op=0x46FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002F00u); rt.call(0x00134Au); // 0x002EFC: BSR
    ctx.pc = 0x002F00u; m68k::step_one(ctx, bus, &rt); // op=0x4DF9
    ctx.pc = 0x002F06u; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x002F0Au; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x002F0Eu; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x002F12u; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x002F16u; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x002F1Au; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x002F1Eu; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x002F22u; m68k::step_one(ctx, bus, &rt); // op=0x4238
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002F2Au); rt.call(0x0012C4u); // 0x002F26: BSR
    ctx.pc = 0x002F2Au; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x002F2E: MOVEQ
    ctx.pc = 0x002F30u; m68k::step_one(ctx, bus, &rt); // op=0x323C
L_002F34:;
    ctx.pc = 0x002F34u; m68k::step_one(ctx, bus, &rt); // op=0x22C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_002F34; } // 0x002F36: DBcc
    ctx.pc = 0x002F3Au; m68k::step_one(ctx, bus, &rt); // op=0x23FC
    ctx.pc = 0x002F44u; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002F4Eu); rt.call(0x001438u); // 0x002F4A: BSR
    ctx.pc = 0x002F4Eu; m68k::step_one(ctx, bus, &rt); // op=0x23FC
    ctx.pc = 0x002F58u; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002F62u); rt.call(0x001438u); // 0x002F5E: BSR
    ctx.pc = 0x002F62u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x002F68u; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.pc = 0x002F6Eu; m68k::step_one(ctx, bus, &rt); // op=0x303C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002F76u); rt.call(0x001716u); // 0x002F72: BSR
    ctx.pc = 0x002F76u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x002F7Cu; m68k::step_one(ctx, bus, &rt); // op=0x203C
    ctx.d[1] = uint32_t(int32_t(39)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x002F82: MOVEQ
    ctx.d[2] = uint32_t(int32_t(27)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x002F84: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002F8Au); rt.call(0x001418u); // 0x002F86: BSR
    ctx.pc = 0x002F8Au; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x002F8E: MOVEQ
    ctx.pc = 0x002F90u; m68k::step_one(ctx, bus, &rt); // op=0x323C
L_002F94:;
    ctx.pc = 0x002F94u; m68k::step_one(ctx, bus, &rt); // op=0x22C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_002F94; } // 0x002F96: DBcc
    ctx.d[0] = uint32_t(int32_t(3)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x002F9A: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002FA0u); rt.call(0x0020D0u); // 0x002F9C: BSR
    ctx.pc = 0x002FA0u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002FACu); rt.call(0x00DAE8u); // 0x002FA6: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002FB2u); rt.call(0x00DE12u); // 0x002FAC: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002FB6u); rt.call(0x001D80u); // 0x002FB2: BSR
    ctx.pc = 0x002FB6u; m68k::step_one(ctx, bus, &rt); // op=0x46FC
    ctx.pc = 0x002FBAu; m68k::step_one(ctx, bus, &rt); // op=0x23FC
    ctx.pc = 0x002FC4u; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002FCEu); rt.call(0x001438u); // 0x002FCA: BSR
    ctx.pc = 0x002FCEu; m68k::step_one(ctx, bus, &rt); // op=0x23FC
    ctx.pc = 0x002FD8u; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002FE2u); rt.call(0x001438u); // 0x002FDE: BSR
    ctx.pc = 0x002FE2u; m68k::step_one(ctx, bus, &rt); // op=0x23FC
    ctx.pc = 0x002FECu; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x002FF6u); rt.call(0x001438u); // 0x002FF2: BSR
    ctx.pc = 0x002FF6u; m68k::step_one(ctx, bus, &rt); // op=0x4DF9
    ctx.pc = 0x002FFCu; m68k::step_one(ctx, bus, &rt); // op=0x2D7C
    ctx.pc = 0x003004u; m68k::step_one(ctx, bus, &rt); // op=0x4BF9
    ctx.pc = 0x00300Au; m68k::step_one(ctx, bus, &rt); // op=0x323C
L_00300E:;
    ctx.pc = 0x00300Eu; m68k::step_one(ctx, bus, &rt); // op=0x3C9D
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00300E; } // 0x003010: DBcc
    ctx.pc = 0x003014u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x00301Au; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x003020u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x003026u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x00302Cu; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x003032u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00303Cu); rt.call(0x005F06u); // 0x003038: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003040u); rt.call(0x0062F8u); // 0x00303C: BSR
    ctx.pc = 0x003040u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.pc = 0x003044u; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.pc = 0x00304Au; m68k::step_one(ctx, bus, &rt); // op=0x303C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003052u); rt.call(0x001716u); // 0x00304E: BSR
    ctx.pc = 0x003052u; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.pc = 0x003058u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003062u); rt.call(0x001894u); // 0x00305E: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003066u); rt.call(0x00748Eu); // 0x003062: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00306Au); rt.call(0x001E26u); // 0x003066: BSR
    ctx.pc = 0x00306Au; m68k::step_one(ctx, bus, &rt); // op=0x46FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003072u); rt.call(0x0012C4u); // 0x00306E: BSR
    ctx.pc = 0x003072u; m68k::step_one(ctx, bus, &rt); // op=0x4BF9
    ctx.pc = 0x003078u; m68k::step_one(ctx, bus, &rt); // op=0x4DF9
    ctx.pc = 0x00307Eu; m68k::step_one(ctx, bus, &rt); // op=0x47F8
    ctx.pc = 0x003082u; m68k::step_one(ctx, bus, &rt); // op=0x49F8
    ctx.pc = 0x003086u; m68k::step_one(ctx, bus, &rt); // op=0x343C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00308Eu); rt.call(0x00732Au); // 0x00308A: BSR
    ctx.pc = 0x00308Eu; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x003094u; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.pc = 0x00309Au; m68k::step_one(ctx, bus, &rt); // op=0x303C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0030A2u); rt.call(0x001716u); // 0x00309E: BSR
    ctx.pc = 0x0030A2u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x0030A8u; m68k::step_one(ctx, bus, &rt); // op=0x203C
    ctx.d[1] = uint32_t(int32_t(33)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x0030AE: MOVEQ
    ctx.d[2] = uint32_t(int32_t(21)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x0030B0: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0030B6u); rt.call(0x001418u); // 0x0030B2: BSR
    ctx.pc = 0x0030B6u; m68k::step_one(ctx, bus, &rt); // op=0x23FC
    ctx.pc = 0x0030C0u; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0030CAu); rt.call(0x001438u); // 0x0030C6: BSR
    ctx.d[0] = uint32_t(int32_t(1)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0030CA: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0030D0u); rt.call(0x0020D0u); // 0x0030CC: BSR
    ctx.pc = 0x0030D0u; m68k::step_one(ctx, bus, &rt); // op=0x103C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0030D8u); rt.call(0x001394u); // 0x0030D4: BSR
    ctx.pc = 0x0030D8u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x0030DEu; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x0030E4u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0030E8: MOVEQ
    ctx.pc = 0x0030EAu; m68k::step_one(ctx, bus, &rt); // op=0x323C
L_0030EE:;
    ctx.pc = 0x0030EEu; m68k::step_one(ctx, bus, &rt); // op=0x22C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_0030EE; } // 0x0030F0: DBcc
    ctx.pc = 0x0030F4u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x0030FAu; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0xAu)) goto L_00310E; // 0x0030FE: Bcc
    ctx.pc = 0x003102u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x003108u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
L_00310E:;
    ctx.pc = 0x00310Eu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x003114u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x00311Au; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x003120u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00312Cu); rt.call(0x00DAE8u); // 0x003126: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003130u); rt.call(0x0062F8u); // 0x00312C: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003136u); rt.call(0x00DE12u); // 0x003130: JSR
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x003136: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00313Cu); rt.call(0x0015AAu); // 0x003138: BSR
    ctx.pc = 0x00313Cu; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x003142u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x003148u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x00314Cu; m68k::step_one(ctx, bus, &rt); // op=0x0000
    ctx.pc = 0x003150u; m68k::step_one(ctx, bus, &rt); // op=0x33C0
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00315Au); rt.call(0x001D80u); // 0x003156: BSR
L_00315A:;
    ctx.pc = 0x00315Au; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003164u); rt.call(0x002984u); // 0x003160: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00316Au); rt.call(0x00DAE8u); // 0x003164: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00316Eu); rt.call(0x0062F8u); // 0x00316A: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003174u); rt.call(0x00DE12u); // 0x00316E: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003178u); rt.call(0x001954u); // 0x003174: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00317Cu); rt.call(0x0015E4u); // 0x003178: BSR
    ctx.pc = 0x00317Cu; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x003180u; m68k::step_one(ctx, bus, &rt); // op=0x5440
    ctx.pc = 0x003182u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x003186u; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0x5u)) goto L_003194; // 0x00318A: Bcc
    ctx.pc = 0x00318Cu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    // 0x003192: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_003194:;
    ctx.pc = 0x003194u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0xAu)) goto L_0031A2; // 0x003198: Bcc
    ctx.pc = 0x00319Au; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    goto L_0031A8; // 0x0031A0: BRA
L_0031A2:;
    ctx.pc = 0x0031A2u; m68k::step_one(ctx, bus, &rt); // op=0x41F9
L_0031A8:;
    ctx.pc = 0x0031A8u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x0031ACu; m68k::step_one(ctx, bus, &rt); // op=0xD0C0
    ctx.pc = 0x0031AEu; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x0031B2u; m68k::step_one(ctx, bus, &rt); // op=0x0200
    ctx.pc = 0x0031B6u; m68k::step_one(ctx, bus, &rt); // op=0xB010
    if (m68k_cc(ctx, 0x6u)) goto L_0031EE; // 0x0031B8: Bcc
    ctx.pc = 0x0031BAu; m68k::step_one(ctx, bus, &rt); // op=0x5278
    ctx.pc = 0x0031BEu; m68k::step_one(ctx, bus, &rt); // op=0x4A00
    if (m68k_cc(ctx, 0x6u)) goto L_003200; // 0x0031C0: Bcc
    ctx.pc = 0x0031C2u; m68k::step_one(ctx, bus, &rt); // op=0x41F8
    ctx.pc = 0x0031C6u; m68k::step_one(ctx, bus, &rt); // op=0x3238
    ctx.pc = 0x0031CAu; m68k::step_one(ctx, bus, &rt); // op=0xE249
    ctx.pc = 0x0031CCu; m68k::step_one(ctx, bus, &rt); // op=0x0241
    if (m68k_cc(ctx, 0x7u)) goto L_0031DE; // 0x0031D0: Bcc
    ctx.pc = 0x0031D2u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0xAu)) goto L_0031DE; // 0x0031D6: Bcc
    ctx.d[1] = uint32_t(int32_t(1)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x0031D8: MOVEQ
    ctx.pc = 0x0031DAu; m68k::step_one(ctx, bus, &rt); // op=0x1181
L_0031DE:;
    ctx.pc = 0x0031DEu; m68k::step_one(ctx, bus, &rt); // op=0x11BC
    ctx.pc = 0x0031E4u; m68k::step_one(ctx, bus, &rt); // op=0x103C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0031ECu); rt.call(0x001394u); // 0x0031E8: BSR
    goto L_003200; // 0x0031EC: BRA
L_0031EE:;
    ctx.pc = 0x0031EEu; m68k::step_one(ctx, bus, &rt); // op=0x4A00
    if (m68k_cc(ctx, 0x7u)) goto L_003200; // 0x0031F0: Bcc
    ctx.pc = 0x0031F2u; m68k::step_one(ctx, bus, &rt); // op=0x0C78
    if (m68k_cc(ctx, 0x7u)) goto L_003200; // 0x0031F8: Bcc
    ctx.pc = 0x0031FAu; m68k::step_one(ctx, bus, &rt); // op=0x31FC
L_003200:;
    ctx.pc = 0x003200u; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x003204u; m68k::step_one(ctx, bus, &rt); // op=0x0200
    if (m68k_cc(ctx, 0x7u)) goto L_00320E; // 0x003208: Bcc
    ctx.pc = 0x00320Au; m68k::step_one(ctx, bus, &rt); // op=0x5278
L_00320E:;
    ctx.pc = 0x00320Eu; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x7u)) goto L_0033B6; // 0x003212: Bcc
    ctx.pc = 0x003216u; m68k::step_one(ctx, bus, &rt); // op=0x0238
    if (m68k_cc(ctx, 0x7u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_00315A; } // 0x00321C: Bcc
L_003220:;
    ctx.pc = 0x003220u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x7u)) goto L_00336A; // 0x003224: Bcc
    ctx.pc = 0x003228u; m68k::step_one(ctx, bus, &rt); // op=0x0838
    if (m68k_cc(ctx, 0x7u)) goto L_00336A; // 0x00322E: Bcc
    ctx.d[0] = uint32_t(int32_t(2)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x003232: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003238u); rt.call(0x0020ECu); // 0x003234: BSR
    ctx.pc = 0x003238u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x00323C: MOVEQ
    ctx.pc = 0x00323Eu; m68k::step_one(ctx, bus, &rt); // op=0x323C
L_003242:;
    ctx.pc = 0x003242u; m68k::step_one(ctx, bus, &rt); // op=0x22C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_003242; } // 0x003244: DBcc
    ctx.pc = 0x003248u; m68k::step_one(ctx, bus, &rt); // op=0x21C0
    ctx.pc = 0x00324Cu; m68k::step_one(ctx, bus, &rt); // op=0x46FC
    ctx.pc = 0x003250u; m68k::step_one(ctx, bus, &rt); // op=0x4DF9
    ctx.pc = 0x003256u; m68k::step_one(ctx, bus, &rt); // op=0x23FC
    ctx.pc = 0x003260u; m68k::step_one(ctx, bus, &rt); // op=0x323C
L_003264:;
    ctx.pc = 0x003264u; m68k::step_one(ctx, bus, &rt); // op=0x2C80
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_003264; } // 0x003266: DBcc
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00326Eu); rt.call(0x0034F4u); // 0x00326A: BSR
L_00326E:;
    ctx.pc = 0x00326Eu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003278u); rt.call(0x002984u); // 0x003274: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00327Cu); rt.call(0x00346Eu); // 0x003278: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003280u); rt.call(0x0015E4u); // 0x00327C: BSR
    ctx.pc = 0x003280u; m68k::step_one(ctx, bus, &rt); // op=0x4AB8
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_00326E; } // 0x003284: Bcc
    ctx.pc = 0x003286u; m68k::step_one(ctx, bus, &rt); // op=0x0238
    if (m68k_cc(ctx, 0x7u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_00326E; } // 0x00328C: Bcc
    ctx.pc = 0x00328Eu; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x003292u; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0x6u)) goto L_0032FC; // 0x003296: Bcc
    ctx.pc = 0x003298u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x00329Cu; m68k::step_one(ctx, bus, &rt); // op=0x0640
    ctx.pc = 0x0032A0u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x7u)) goto L_0032B2; // 0x0032A4: Bcc
    ctx.pc = 0x0032A6u; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0x7u)) goto L_0032C4; // 0x0032AA: Bcc
    ctx.pc = 0x0032ACu; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0x7u)) goto L_0032D2; // 0x0032B0: Bcc
L_0032B2:;
    ctx.pc = 0x0032B2u; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0x5u)) goto L_0032BE; // 0x0032B6: Bcc
    ctx.pc = 0x0032B8u; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0x5u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_00326E; } // 0x0032BC: Bcc
L_0032BE:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0032C2u); rt.call(0x001394u); // 0x0032BE: BSR
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_00326E; // 0x0032C2: BRA
L_0032C4:;
    ctx.pc = 0x0032C4u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x0032CAu; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    // 0x0032D0: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_0032D2:;
    ctx.pc = 0x0032D2u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x0032D8u; m68k::step_one(ctx, bus, &rt); // op=0x103C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0032E0u); rt.call(0x001394u); // 0x0032DC: BSR
    ctx.pc = 0x0032E0u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    // 0x0032E6: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_0032FC:;
    ctx.pc = 0x0032FCu; m68k::step_one(ctx, bus, &rt); // op=0x103B
    ctx.pc = 0x003300u; m68k::step_one(ctx, bus, &rt); // op=0xD040
    ctx.pc = 0x003302u; m68k::step_one(ctx, bus, &rt); // op=0x303B
    if (m68k_cc(ctx, 0xBu)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_00326E; } // 0x003306: Bcc
    ctx.pc = 0x00330Au; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0x6u)) goto L_003362; // 0x00330E: Bcc
    ctx.pc = 0x003310u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x003316u; m68k::step_one(ctx, bus, &rt); // op=0x4278
    ctx.pc = 0x00331Au; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x003320: MOVEQ
    ctx.pc = 0x003322u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x003326u; m68k::step_one(ctx, bus, &rt); // op=0x21C0
    ctx.pc = 0x00332Au; m68k::step_one(ctx, bus, &rt); // op=0x21C0
    ctx.pc = 0x00332Eu; m68k::step_one(ctx, bus, &rt); // op=0x21FC
    // 0x003336: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_003362:;
    ctx.pc = 0x003362u; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.pc = 0x003366u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
L_00336A:;
    ctx.pc = 0x00336Au; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x003370u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x003376: MOVEQ
    ctx.pc = 0x003378u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x00337Cu; m68k::step_one(ctx, bus, &rt); // op=0x21C0
    ctx.pc = 0x003380u; m68k::step_one(ctx, bus, &rt); // op=0x21C0
    ctx.pc = 0x003384u; m68k::step_one(ctx, bus, &rt); // op=0x11C0
    ctx.pc = 0x003388u; m68k::step_one(ctx, bus, &rt); // op=0x11C0
    ctx.pc = 0x00338Cu; m68k::step_one(ctx, bus, &rt); // op=0x21C0
    ctx.pc = 0x003390u; m68k::step_one(ctx, bus, &rt); // op=0x21C0
    ctx.pc = 0x003394u; m68k::step_one(ctx, bus, &rt); // op=0x11C0
    ctx.pc = 0x003398u; m68k::step_one(ctx, bus, &rt); // op=0x21FC
    ctx.pc = 0x0033A0u; m68k::step_one(ctx, bus, &rt); // op=0x103C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0033A8u); rt.call(0x001394u); // 0x0033A4: BSR
    // 0x0033A8: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_0033B6:;
    ctx.pc = 0x0033B6u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
L_0033BC:;
    ctx.pc = 0x0033BCu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0033C6u); rt.call(0x002984u); // 0x0033C2: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0033CAu); rt.call(0x0062F8u); // 0x0033C6: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0033CEu); rt.call(0x001934u); // 0x0033CA: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0033D2u); rt.call(0x0015E4u); // 0x0033CE: BSR
    ctx.pc = 0x0033D2u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x0033D6u; m68k::step_one(ctx, bus, &rt); // op=0x5440
    ctx.pc = 0x0033D8u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x0033DCu; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0x5u)) goto L_0033EA; // 0x0033E0: Bcc
    ctx.pc = 0x0033E2u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    // 0x0033E8: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_0033EA:;
    ctx.pc = 0x0033EAu; m68k::step_one(ctx, bus, &rt); // op=0x0238
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_003220; } // 0x0033F0: Bcc
    ctx.pc = 0x0033F4u; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_0033BC; } // 0x0033F8: Bcc
    ctx.pc = 0x0033FCu; m68k::step_one(ctx, bus, &rt); // op=0x103C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003404u); rt.call(0x001394u); // 0x003400: BSR
    ctx.pc = 0x003404u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x003408u; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.pc = 0x00340Cu; m68k::step_one(ctx, bus, &rt); // op=0xD040
    ctx.pc = 0x00340Eu; m68k::step_one(ctx, bus, &rt); // op=0x303B
    ctx.pc = 0x003412u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x003416u; m68k::step_one(ctx, bus, &rt); // op=0x5278
    ctx.pc = 0x00341Au; m68k::step_one(ctx, bus, &rt); // op=0x0C78
    if (m68k_cc(ctx, 0x5u)) goto L_003428; // 0x003420: Bcc
    ctx.pc = 0x003422u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
L_003428:;
    ctx.pc = 0x003428u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x00342Eu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x003434u; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0x6u)) goto L_003448; // 0x003438: Bcc
    ctx.pc = 0x00343Au; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x003440u; m68k::step_one(ctx, bus, &rt); // op=0x4278
    ctx.pc = 0x003444u; m68k::step_one(ctx, bus, &rt); // op=0x4238
L_003448:;
    ctx.pc = 0x003448u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x00344E: MOVEQ
    ctx.pc = 0x003450u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x003454u; m68k::step_one(ctx, bus, &rt); // op=0x21C0
    ctx.pc = 0x003458u; m68k::step_one(ctx, bus, &rt); // op=0x21C0
    ctx.pc = 0x00345Cu; m68k::step_one(ctx, bus, &rt); // op=0x21FC
    // 0x003464: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_00346E(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_00346E:;
    ctx.pc = 0x00346Eu; m68k::step_one(ctx, bus, &rt); // op=0x1238
    ctx.pc = 0x003472u; m68k::step_one(ctx, bus, &rt); // op=0x0201
    if (m68k_cc(ctx, 0x6u)) goto L_00347E; // 0x003476: Bcc
    ctx.pc = 0x003478u; m68k::step_one(ctx, bus, &rt); // op=0x5378
    if (m68k_cc(ctx, 0xAu)) goto L_0034B8; // 0x00347C: Bcc
L_00347E:;
    ctx.pc = 0x00347Eu; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x003484u; m68k::step_one(ctx, bus, &rt); // op=0x1238
    ctx.pc = 0x003488u; m68k::step_one(ctx, bus, &rt); // op=0x0201
    if (m68k_cc(ctx, 0x7u)) goto L_0034B8; // 0x00348C: Bcc
    ctx.pc = 0x00348Eu; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x003492u; m68k::step_one(ctx, bus, &rt); // op=0x0801
    if (m68k_cc(ctx, 0x7u)) goto L_00349E; // 0x003496: Bcc
    ctx.pc = 0x003498u; m68k::step_one(ctx, bus, &rt); // op=0x5340
    if (m68k_cc(ctx, 0x4u)) goto L_00349E; // 0x00349A: Bcc
    ctx.d[0] = uint32_t(int32_t(20)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x00349C: MOVEQ
L_00349E:;
    ctx.pc = 0x00349Eu; m68k::step_one(ctx, bus, &rt); // op=0x0801
    if (m68k_cc(ctx, 0x7u)) goto L_0034AE; // 0x0034A2: Bcc
    ctx.pc = 0x0034A4u; m68k::step_one(ctx, bus, &rt); // op=0x5240
    ctx.pc = 0x0034A6u; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0x5u)) goto L_0034AE; // 0x0034AA: Bcc
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0034AC: MOVEQ
L_0034AE:;
    ctx.pc = 0x0034AEu; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0034B6u); rt.call(0x0034F4u); // 0x0034B2: BSR
    // 0x0034B6: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_0034B8:;
    ctx.pc = 0x0034B8u; m68k::step_one(ctx, bus, &rt); // op=0x0C78
    if (m68k_cc(ctx, 0x6u)) goto L_0034F2; // 0x0034BE: Bcc
    ctx.pc = 0x0034C0u; m68k::step_one(ctx, bus, &rt); // op=0x1238
    ctx.pc = 0x0034C4u; m68k::step_one(ctx, bus, &rt); // op=0x0201
    if (m68k_cc(ctx, 0x7u)) goto L_0034F2; // 0x0034C8: Bcc
    ctx.pc = 0x0034CAu; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x0034CEu; m68k::step_one(ctx, bus, &rt); // op=0x0801
    if (m68k_cc(ctx, 0x7u)) goto L_0034DA; // 0x0034D2: Bcc
    ctx.pc = 0x0034D4u; m68k::step_one(ctx, bus, &rt); // op=0x5340
    if (m68k_cc(ctx, 0x4u)) goto L_0034DA; // 0x0034D6: Bcc
    ctx.d[0] = uint32_t(int32_t(79)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0034D8: MOVEQ
L_0034DA:;
    ctx.pc = 0x0034DAu; m68k::step_one(ctx, bus, &rt); // op=0x0801
    if (m68k_cc(ctx, 0x7u)) goto L_0034EA; // 0x0034DE: Bcc
    ctx.pc = 0x0034E0u; m68k::step_one(ctx, bus, &rt); // op=0x5240
    ctx.pc = 0x0034E2u; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0x5u)) goto L_0034EA; // 0x0034E6: Bcc
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0034E8: MOVEQ
L_0034EA:;
    ctx.pc = 0x0034EAu; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0034F2u); rt.call(0x0034F4u); // 0x0034EE: BSR
L_0034F2:;
    // 0x0034F2: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_0034F4(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_0034F4:;
    ctx.pc = 0x0034F4u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x0034FAu; m68k::step_one(ctx, bus, &rt); // op=0x4DF9
    ctx.pc = 0x003500u; m68k::step_one(ctx, bus, &rt); // op=0x283C
    ctx.pc = 0x003506u; m68k::step_one(ctx, bus, &rt); // op=0x363C
    ctx.d[1] = uint32_t(int32_t(20)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x00350A: MOVEQ
L_00350C:;
    ctx.pc = 0x00350Cu; m68k::step_one(ctx, bus, &rt); // op=0x2D44
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003514u); rt.call(0x003592u); // 0x003510: BSR
    ctx.pc = 0x003514u; m68k::step_one(ctx, bus, &rt); // op=0x0684
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00350C; } // 0x00351A: DBcc
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x00351E: MOVEQ
    ctx.pc = 0x003520u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x003524u; m68k::step_one(ctx, bus, &rt); // op=0x3200
    ctx.pc = 0x003526u; m68k::step_one(ctx, bus, &rt); // op=0x283C
    ctx.pc = 0x00352Cu; m68k::step_one(ctx, bus, &rt); // op=0xEF48
    ctx.pc = 0x00352Eu; m68k::step_one(ctx, bus, &rt); // op=0x4840
    ctx.pc = 0x003530u; m68k::step_one(ctx, bus, &rt); // op=0xD880
    ctx.pc = 0x003532u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x003538u; m68k::step_one(ctx, bus, &rt); // op=0xE749
    ctx.pc = 0x00353Au; m68k::step_one(ctx, bus, &rt); // op=0x3001
    ctx.pc = 0x00353Cu; m68k::step_one(ctx, bus, &rt); // op=0xD241
    ctx.pc = 0x00353Eu; m68k::step_one(ctx, bus, &rt); // op=0xD240
    ctx.pc = 0x003540u; m68k::step_one(ctx, bus, &rt); // op=0xD2C1
    ctx.pc = 0x003542u; m68k::step_one(ctx, bus, &rt); // op=0x363C
    ctx.pc = 0x003546u; m68k::step_one(ctx, bus, &rt); // op=0x2D44
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00354Eu); rt.call(0x003592u); // 0x00354A: BSR
    ctx.pc = 0x00354Eu; m68k::step_one(ctx, bus, &rt); // op=0x363C
    ctx.pc = 0x003552u; m68k::step_one(ctx, bus, &rt); // op=0x0C78
    if (m68k_cc(ctx, 0x6u)) goto L_00355E; // 0x003558: Bcc
    ctx.pc = 0x00355Au; m68k::step_one(ctx, bus, &rt); // op=0x363C
L_00355E:;
    ctx.pc = 0x00355Eu; m68k::step_one(ctx, bus, &rt); // op=0x23FC
    ctx.pc = 0x003568u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x00356Cu; m68k::step_one(ctx, bus, &rt); // op=0x0640
    ctx.pc = 0x003570u; m68k::step_one(ctx, bus, &rt); // op=0x1400
    ctx.pc = 0x003572u; m68k::step_one(ctx, bus, &rt); // op=0xE808
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003578u); rt.call(0x003580u); // 0x003574: BSR
    ctx.pc = 0x003578u; m68k::step_one(ctx, bus, &rt); // op=0x1002
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00357Eu); rt.call(0x003580u); // 0x00357A: BSR
    // 0x00357E: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_003580(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_003580:;
    ctx.pc = 0x003580u; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.pc = 0x003584u; m68k::step_one(ctx, bus, &rt); // op=0x0C00
    if (m68k_cc(ctx, 0x5u)) goto L_00358C; // 0x003588: Bcc
    ctx.pc = 0x00358Au; m68k::step_one(ctx, bus, &rt); // op=0x5E00
L_00358C:;
    ctx.pc = 0x00358Cu; m68k::step_one(ctx, bus, &rt); // op=0xD043
    ctx.pc = 0x00358Eu; m68k::step_one(ctx, bus, &rt); // op=0x3C80
    // 0x003590: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_003592(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_003592:;
    ctx.d[2] = uint32_t(int32_t(23)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x003592: MOVEQ
L_003594:;
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x003594: MOVEQ
    ctx.pc = 0x003596u; m68k::step_one(ctx, bus, &rt); // op=0x1019
    if (m68k_cc(ctx, 0xAu)) goto L_0035A4; // 0x003598: Bcc
    ctx.pc = 0x00359Au; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[2] & 0xFFFFu) - 1u; ctx.d[2] = (ctx.d[2] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_003594; } // 0x00359E: DBcc
    // 0x0035A2: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_0035A4:;
    ctx.pc = 0x0035A4u; m68k::step_one(ctx, bus, &rt); // op=0xD043
    ctx.pc = 0x0035A6u; m68k::step_one(ctx, bus, &rt); // op=0x3C80
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[2] & 0xFFFFu) - 1u; ctx.d[2] = (ctx.d[2] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_003594; } // 0x0035A8: DBcc
    // 0x0035AC: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_0037AE(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_0037AE:;
    ctx.pc = 0x0037AEu; m68k::step_one(ctx, bus, &rt); // op=0x08F8
    ctx.pc = 0x0037B4u; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0xBu)) goto L_0037C2; // 0x0037B8: Bcc
    ctx.pc = 0x0037BAu; m68k::step_one(ctx, bus, &rt); // op=0x103C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0037C2u); rt.call(0x001394u); // 0x0037BE: BSR
L_0037C2:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0037C6u); rt.call(0x0015D6u); // 0x0037C2: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0037CAu); rt.call(0x001E26u); // 0x0037C6: BSR
    ctx.pc = 0x0037CAu; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0xBu)) goto L_00380E; // 0x0037CE: Bcc
    ctx.pc = 0x0037D0u; m68k::step_one(ctx, bus, &rt); // op=0x46FC
    ctx.pc = 0x0037D4u; m68k::step_one(ctx, bus, &rt); // op=0x23FC
    ctx.pc = 0x0037DEu; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0037E8u); rt.call(0x001438u); // 0x0037E4: BSR
    ctx.pc = 0x0037E8u; m68k::step_one(ctx, bus, &rt); // op=0x46FC
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0037EC: MOVEQ
    ctx.pc = 0x0037EEu; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x0037F2u; m68k::step_one(ctx, bus, &rt); // op=0xE948
    ctx.pc = 0x0037F4u; m68k::step_one(ctx, bus, &rt); // op=0x45F9
    ctx.pc = 0x0037FAu; m68k::step_one(ctx, bus, &rt); // op=0x45F2
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0037FE: MOVEQ
    ctx.pc = 0x003800u; m68k::step_one(ctx, bus, &rt); // op=0x1012
    if (m68k_cc(ctx, 0x7u)) goto L_003808; // 0x003802: Bcc
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003808u); rt.call(0x001578u); // 0x003804: BSR
L_003808:;
    ctx.d[0] = uint32_t(int32_t(1)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x003808: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00380Eu); rt.call(0x001578u); // 0x00380A: BSR
L_00380E:;
    ctx.pc = 0x00380Eu; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x003812: MOVEQ
    ctx.pc = 0x003814u; m68k::step_one(ctx, bus, &rt); // op=0x323C
L_003818:;
    ctx.pc = 0x003818u; m68k::step_one(ctx, bus, &rt); // op=0x22C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_003818; } // 0x00381A: DBcc
    ctx.pc = 0x00381Eu; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x003822: MOVEQ
    ctx.pc = 0x003824u; m68k::step_one(ctx, bus, &rt); // op=0x323C
L_003828:;
    ctx.pc = 0x003828u; m68k::step_one(ctx, bus, &rt); // op=0x22C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_003828; } // 0x00382A: DBcc
    ctx.pc = 0x00382Eu; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x003832: MOVEQ
    ctx.pc = 0x003834u; m68k::step_one(ctx, bus, &rt); // op=0x323C
L_003838:;
    ctx.pc = 0x003838u; m68k::step_one(ctx, bus, &rt); // op=0x22C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_003838; } // 0x00383A: DBcc
    ctx.pc = 0x00383Eu; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x003842: MOVEQ
    ctx.pc = 0x003844u; m68k::step_one(ctx, bus, &rt); // op=0x323C
L_003848:;
    ctx.pc = 0x003848u; m68k::step_one(ctx, bus, &rt); // op=0x22C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_003848; } // 0x00384A: DBcc
    ctx.pc = 0x00384Eu; m68k::step_one(ctx, bus, &rt); // op=0x46FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003856u); rt.call(0x0012C4u); // 0x003852: BSR
    ctx.pc = 0x003856u; m68k::step_one(ctx, bus, &rt); // op=0x4DF9
    ctx.pc = 0x00385Cu; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x003860u; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x003864u; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x003868u; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x00386Cu; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x003870u; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x003874u; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x003878u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x00387Eu; m68k::step_one(ctx, bus, &rt); // op=0x3CB8
    ctx.pc = 0x003882u; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x6u)) goto L_0038BA; // 0x003888: Bcc
    ctx.pc = 0x00388Au; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x00388E: MOVEQ
    ctx.pc = 0x003890u; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x003894u; m68k::step_one(ctx, bus, &rt); // op=0xD040
    ctx.pc = 0x003896u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x00389Cu; m68k::step_one(ctx, bus, &rt); // op=0x3031
    ctx.pc = 0x0038A0u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x0038A4u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x0038A8u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x0038ACu; m68k::step_one(ctx, bus, &rt); // op=0x4238
    ctx.pc = 0x0038B0u; m68k::step_one(ctx, bus, &rt); // op=0x4238
    ctx.pc = 0x0038B4u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
L_0038BA:;
    ctx.pc = 0x0038BAu; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x0038C0u; m68k::step_one(ctx, bus, &rt); // op=0x46FC
    ctx.d[0] = uint32_t(int32_t(3)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0038C4: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0038CAu); rt.call(0x0020ECu); // 0x0038C6: BSR
    ctx.pc = 0x0038CAu; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x6u)) goto L_0038EE; // 0x0038D0: Bcc
    ctx.d[0] = uint32_t(int32_t(15)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0038D2: MOVEQ
    ctx.pc = 0x0038D4u; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x6u)) goto L_0038DE; // 0x0038DA: Bcc
    ctx.d[0] = uint32_t(int32_t(16)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0038DC: MOVEQ
L_0038DE:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0038E2u); rt.call(0x002104u); // 0x0038DE: BSR
    ctx.pc = 0x0038E2u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x7u)) goto L_0038EE; // 0x0038E6: Bcc
    ctx.pc = 0x0038E8u; m68k::step_one(ctx, bus, &rt); // op=0x11F8
L_0038EE:;
    ctx.pc = 0x0038EEu; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0xBu)) goto L_003952; // 0x0038F2: Bcc
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0038F4: MOVEQ
    ctx.pc = 0x0038F6u; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x0038FAu; m68k::step_one(ctx, bus, &rt); // op=0x0C78
    if (m68k_cc(ctx, 0x6u)) goto L_003904; // 0x003900: Bcc
    ctx.d[0] = uint32_t(int32_t(5)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x003902: MOVEQ
L_003904:;
    ctx.pc = 0x003904u; m68k::step_one(ctx, bus, &rt); // op=0x0C78
    if (m68k_cc(ctx, 0x6u)) goto L_00390E; // 0x00390A: Bcc
    ctx.d[0] = uint32_t(int32_t(6)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x00390C: MOVEQ
L_00390E:;
    ctx.pc = 0x00390Eu; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x003914u; m68k::step_one(ctx, bus, &rt); // op=0x1031
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00391Cu); rt.call(0x00138Eu); // 0x003918: BSR
    ctx.pc = 0x00391Cu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
L_003922:;
    ctx.pc = 0x003922u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00392Cu); rt.call(0x002984u); // 0x003928: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003932u); rt.call(0x00DAE8u); // 0x00392C: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003938u); rt.call(0x00DE12u); // 0x003932: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00393Cu); rt.call(0x0015E4u); // 0x003938: BSR
    ctx.pc = 0x00393Cu; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x003940u; m68k::step_one(ctx, bus, &rt); // op=0xB078
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_003922; } // 0x003944: Bcc
    ctx.pc = 0x003946u; m68k::step_one(ctx, bus, &rt); // op=0x4AB8
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_003922; } // 0x00394A: Bcc
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003952u); rt.call(0x01D4ECu); // 0x00394C: JSR
L_003952:;
    ctx.d[0] = uint32_t(int32_t(3)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x003952: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003958u); rt.call(0x0020D0u); // 0x003954: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00395Cu); rt.call(0x005F06u); // 0x003958: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003960u); rt.call(0x0062F8u); // 0x00395C: BSR
    ctx.pc = 0x003960u; m68k::step_one(ctx, bus, &rt); // op=0x08F8
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00396Au); rt.call(0x007422u); // 0x003966: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00396Eu); rt.call(0x0072DEu); // 0x00396A: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003974u); rt.call(0x0158DEu); // 0x00396E: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003978u); rt.call(0x004108u); // 0x003974: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00397Cu); rt.call(0x003BE8u); // 0x003978: BSR
    ctx.pc = 0x00397Cu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x003982u; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0xBu)) goto L_003994; // 0x003986: Bcc
    ctx.pc = 0x003988u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x00398Eu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
L_003994:;
    ctx.pc = 0x003994u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x6u)) goto L_0039A0; // 0x003998: Bcc
    ctx.pc = 0x00399Au; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x7u)) goto L_0039AE; // 0x00399E: Bcc
L_0039A0:;
    ctx.pc = 0x0039A0u; m68k::step_one(ctx, bus, &rt); // op=0x0838
    if (m68k_cc(ctx, 0x7u)) goto L_0039AE; // 0x0039A6: Bcc
    ctx.pc = 0x0039A8u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
L_0039AE:;
    ctx.pc = 0x0039AEu; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x0039B4u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x0039BAu; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x6u)) goto L_0039DA; // 0x0039C0: Bcc
    ctx.pc = 0x0039C2u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x0039C8u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x0039CEu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x0039D4u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
L_0039DA:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0039E0u); rt.call(0x00E08Eu); // 0x0039DA: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0039E6u); rt.call(0x00DAE8u); // 0x0039E0: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0039ECu); rt.call(0x00DE12u); // 0x0039E6: JSR
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0039EC: MOVEQ
    ctx.pc = 0x0039EEu; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x6u)) goto L_003A00; // 0x0039F2: Bcc
    ctx.pc = 0x0039F4u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x0039F8u; m68k::step_one(ctx, bus, &rt); // op=0x21C0
    ctx.pc = 0x0039FCu; m68k::step_one(ctx, bus, &rt); // op=0x11C0
L_003A00:;
    ctx.pc = 0x003A00u; m68k::step_one(ctx, bus, &rt); // op=0x11C0
    ctx.pc = 0x003A04u; m68k::step_one(ctx, bus, &rt); // op=0x11C0
    ctx.pc = 0x003A08u; m68k::step_one(ctx, bus, &rt); // op=0x11C0
    ctx.pc = 0x003A0Cu; m68k::step_one(ctx, bus, &rt); // op=0x11C0
    ctx.pc = 0x003A10u; m68k::step_one(ctx, bus, &rt); // op=0x11C0
    ctx.pc = 0x003A14u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x003A18u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x003A1Cu; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003A24u); rt.call(0x004130u); // 0x003A20: BSR
    ctx.pc = 0x003A24u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x003A2Au; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x003A30u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x003A36u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x003A3Cu; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x003A42: MOVEQ
    ctx.pc = 0x003A44u; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x003A48u; m68k::step_one(ctx, bus, &rt); // op=0xE548
    ctx.pc = 0x003A4Au; m68k::step_one(ctx, bus, &rt); // op=0x2271
    ctx.pc = 0x003A4Eu; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0xAu)) goto L_003A66; // 0x003A52: Bcc
    ctx.pc = 0x003A54u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x003A5Au; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x003A5Eu; m68k::step_one(ctx, bus, &rt); // op=0x5340
    ctx.pc = 0x003A60u; m68k::step_one(ctx, bus, &rt); // op=0xE548
    ctx.pc = 0x003A62u; m68k::step_one(ctx, bus, &rt); // op=0x2271
L_003A66:;
    ctx.pc = 0x003A66u; m68k::step_one(ctx, bus, &rt); // op=0x11E9
    ctx.pc = 0x003A6Cu; m68k::step_one(ctx, bus, &rt); // op=0x5338
    ctx.pc = 0x003A70u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x003A76u; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0xAu)) goto L_003A90; // 0x003A7A: Bcc
    ctx.pc = 0x003A7Cu; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x003A82u; m68k::step_one(ctx, bus, &rt); // op=0x0C78
    if (m68k_cc(ctx, 0x6u)) goto L_003A90; // 0x003A88: Bcc
    ctx.pc = 0x003A8Au; m68k::step_one(ctx, bus, &rt); // op=0x31FC
L_003A90:;
    ctx.pc = 0x003A90u; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x6u)) goto L_003AA8; // 0x003A96: Bcc
    ctx.d[0] = uint32_t(int32_t(11)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x003A98: MOVEQ
    ctx.pc = 0x003A9Au; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x6u)) goto L_003AA4; // 0x003AA0: Bcc
    ctx.d[0] = uint32_t(int32_t(13)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x003AA2: MOVEQ
L_003AA4:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003AA8u); rt.call(0x002120u); // 0x003AA4: BSR
L_003AA8:;
    ctx.pc = 0x003AA8u; m68k::step_one(ctx, bus, &rt); // op=0x323C
L_003AAC:;
    ctx.pc = 0x003AACu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003AB6u); rt.call(0x002984u); // 0x003AB2: BSR
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_003AAC; } // 0x003AB6: DBcc
    ctx.pc = 0x003ABAu; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003AC4u); rt.call(0x001D86u); // 0x003AC0: BSR
    ctx.pc = 0x003AC4u; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0xBu)) goto L_003ADC; // 0x003AC8: Bcc
    ctx.pc = 0x003ACAu; m68k::step_one(ctx, bus, &rt); // op=0x5438
    ctx.pc = 0x003ACEu; m68k::step_one(ctx, bus, &rt); // op=0x5838
    ctx.pc = 0x003AD2u; m68k::step_one(ctx, bus, &rt); // op=0x5838
    ctx.pc = 0x003AD6u; m68k::step_one(ctx, bus, &rt); // op=0x5838
    goto L_003AF4; // 0x003ADA: BRA
L_003ADC:;
    ctx.d[0] = uint32_t(int32_t(2)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x003ADC: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003AE4u); rt.call(0x001578u); // 0x003ADE: JSR
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x003AE4: MOVEQ
    ctx.pc = 0x003AE6u; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x003AEAu; m68k::step_one(ctx, bus, &rt); // op=0x0640
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003AF4u); rt.call(0x001578u); // 0x003AEE: JSR
L_003AF4:;
    ctx.pc = 0x003AF4u; m68k::step_one(ctx, bus, &rt); // op=0x08B8
L_003AFA:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003AFEu); rt.call(0x0013A0u); // 0x003AFA: BSR
    ctx.pc = 0x003AFEu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003B08u); rt.call(0x002984u); // 0x003B04: BSR
    ctx.pc = 0x003B08u; m68k::step_one(ctx, bus, &rt); // op=0x5278
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003B10u); rt.call(0x003FE8u); // 0x003B0C: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003B14u); rt.call(0x003BE8u); // 0x003B10: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003B1Au); rt.call(0x00DAE8u); // 0x003B14: JSR
    ctx.pc = 0x003B1Au; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x6u)) goto L_003B28; // 0x003B1E: Bcc
    ctx.pc = 0x003B20u; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x4u)) goto L_003B2C; // 0x003B26: Bcc
L_003B28:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003B2Cu); rt.call(0x0062F8u); // 0x003B28: BSR
L_003B2C:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003B32u); rt.call(0x00DE12u); // 0x003B2C: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003B38u); rt.call(0x00E08Eu); // 0x003B32: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003B3Cu); rt.call(0x001934u); // 0x003B38: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003B40u); rt.call(0x0015E4u); // 0x003B3C: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003B44u); rt.call(0x004186u); // 0x003B40: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003B48u); rt.call(0x004216u); // 0x003B44: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003B4Cu); rt.call(0x004284u); // 0x003B48: BSR
    ctx.pc = 0x003B4Cu; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x7u)) goto L_003B68; // 0x003B52: Bcc
    ctx.pc = 0x003B54u; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_0037AE; } // 0x003B58: Bcc
    ctx.pc = 0x003B5Cu; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x7u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_003AFA; } // 0x003B62: Bcc
    // 0x003B66: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_003B68:;
    ctx.pc = 0x003B68u; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x6u)) goto L_003B86; // 0x003B6C: Bcc
    ctx.pc = 0x003B6Eu; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x7u)) goto L_003B86; // 0x003B72: Bcc
    ctx.pc = 0x003B74u; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x7u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_003AFA; } // 0x003B7A: Bcc
    ctx.pc = 0x003B7Eu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    // 0x003B84: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_003B86:;
    ctx.pc = 0x003B86u; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x6u)) goto L_003BA0; // 0x003B8C: Bcc
    ctx.pc = 0x003B8Eu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x003B94u; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0xAu)) goto L_003BA0; // 0x003B98: Bcc
    ctx.pc = 0x003B9Au; m68k::step_one(ctx, bus, &rt); // op=0x11FC
L_003BA0:;
    ctx.pc = 0x003BA0u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x003BA6u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x003BACu; m68k::step_one(ctx, bus, &rt); // op=0x4278
L_003BB0:;
    ctx.pc = 0x003BB0u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003BBAu); rt.call(0x002984u); // 0x003BB6: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003BBEu); rt.call(0x003FE8u); // 0x003BBA: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003BC4u); rt.call(0x00DAE8u); // 0x003BBE: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003BCAu); rt.call(0x00DE12u); // 0x003BC4: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003BD0u); rt.call(0x00E08Eu); // 0x003BCA: JSR
    ctx.pc = 0x003BD0u; m68k::step_one(ctx, bus, &rt); // op=0x5378
    if (m68k_cc(ctx, 0xAu)) goto L_003BE0; // 0x003BD4: Bcc
    ctx.pc = 0x003BD6u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003BE0u); rt.call(0x001E46u); // 0x003BDC: BSR
L_003BE0:;
    ctx.pc = 0x003BE0u; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_003BB0; } // 0x003BE4: Bcc
    // 0x003BE6: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_003BE8(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_003BE8:;
    ctx.pc = 0x003BE8u; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x6u)) goto L_003C40; // 0x003BEE: Bcc
    ctx.pc = 0x003BF0u; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x4u)) goto L_003C04; // 0x003BF6: Bcc
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003BFCu); rt.call(0x003E4Au); // 0x003BF8: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003C00u); rt.call(0x003F4Cu); // 0x003BFC: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003C04u); rt.call(0x003C4Au); // 0x003C00: BSR
L_003C04:;
    ctx.pc = 0x003C04u; m68k::step_one(ctx, bus, &rt); // op=0x4238
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x003C08: MOVEQ
    ctx.pc = 0x003C0Au; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x003C0Eu; m68k::step_one(ctx, bus, &rt); // op=0xE248
    ctx.pc = 0x003C10u; m68k::step_one(ctx, bus, &rt); // op=0xD078
    ctx.pc = 0x003C14u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x003C18u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x003C1Cu; m68k::step_one(ctx, bus, &rt); // op=0x9078
    if (m68k_cc(ctx, 0x4u)) goto L_003C32; // 0x003C20: Bcc
    ctx.pc = 0x003C22u; m68k::step_one(ctx, bus, &rt); // op=0x4A40
    if (m68k_cc(ctx, 0xAu)) goto L_003C32; // 0x003C24: Bcc
    ctx.pc = 0x003C26u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x003C2Cu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
L_003C32:;
    ctx.pc = 0x003C32u; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0x5u)) goto L_003C3C; // 0x003C36: Bcc
    ctx.pc = 0x003C38u; m68k::step_one(ctx, bus, &rt); // op=0x303C
L_003C3C:;
    ctx.pc = 0x003C3Cu; m68k::step_one(ctx, bus, &rt); // op=0x11C0
L_003C40:;
    // 0x003C40: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_003C4A(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_003C4A:;
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x003C4A: MOVEQ
    ctx.pc = 0x003C4Cu; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x003C50u; m68k::step_one(ctx, bus, &rt); // op=0xD040
    ctx.pc = 0x003C52u; m68k::step_one(ctx, bus, &rt); // op=0x303B
    ctx.pc = 0x003C56u; m68k::step_one(ctx, bus, &rt);  // 0x003C56: jump table
    ctx.d[1] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x003C5A: MOVEQ
    ctx.pc = 0x003C5Cu; m68k::step_one(ctx, bus, &rt); // op=0x1238
    ctx.pc = 0x003C60u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x003C64u; m68k::step_one(ctx, bus, &rt); // op=0x9078
    if (m68k_cc(ctx, 0x7u)) goto L_003C72; // 0x003C68: Bcc
    if (m68k_cc(ctx, 0x4u)) goto L_003C6E; // 0x003C6A: Bcc
    ctx.pc = 0x003C6Cu; m68k::step_one(ctx, bus, &rt); // op=0x4441
L_003C6E:;
    ctx.pc = 0x003C6Eu; m68k::step_one(ctx, bus, &rt); // op=0xD378
L_003C72:;
    // 0x003C72: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_003C74(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_003C74:;
    ctx.pc = 0x003C74u; m68k::step_one(ctx, bus, &rt); // op=0x0008
    ctx.pc = 0x003C78u; m68k::step_one(ctx, bus, &rt); // op=0x00BC
    ctx.pc = 0x003C82u; m68k::step_one(ctx, bus, &rt); // op=0xF64D
    if (m68k_cc(ctx, 0x6u)) goto L_003CE8; // 0x003C84: Bcc
    ctx.pc = 0x003C86u; m68k::step_one(ctx, bus, &rt); // op=0x323C
    ctx.pc = 0x003C8Au; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0x5u)) goto L_003CCC; // 0x003C8E: Bcc
    ctx.pc = 0x003C90u; m68k::step_one(ctx, bus, &rt); // op=0x323C
    ctx.pc = 0x003C94u; m68k::step_one(ctx, bus, &rt); // op=0x0C78
    if (m68k_cc(ctx, 0x5u)) goto L_003CD2; // 0x003C9A: Bcc
    ctx.pc = 0x003C9Cu; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0x5u)) goto L_003CCC; // 0x003CA0: Bcc
    ctx.pc = 0x003CA2u; m68k::step_one(ctx, bus, &rt); // op=0x323C
    ctx.pc = 0x003CA6u; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0x5u)) goto L_003CCC; // 0x003CAA: Bcc
    ctx.pc = 0x003CACu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x003CB2u; m68k::step_one(ctx, bus, &rt); // op=0x323C
    ctx.pc = 0x003CB6u; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0x5u)) goto L_003CCC; // 0x003CBA: Bcc
    ctx.pc = 0x003CBCu; m68k::step_one(ctx, bus, &rt); // op=0x323C
    ctx.pc = 0x003CC0u; m68k::step_one(ctx, bus, &rt); // op=0xB278
    if (m68k_cc(ctx, 0x6u)) goto L_003CCC; // 0x003CC4: Bcc
    ctx.pc = 0x003CC6u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
L_003CCC:;
    ctx.pc = 0x003CCCu; m68k::step_one(ctx, bus, &rt); // op=0x31C1
    // 0x003CD0: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_003CD2:;
    ctx.pc = 0x003CD2u; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0x5u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_003CCC; } // 0x003CD6: Bcc
    ctx.pc = 0x003CD8u; m68k::step_one(ctx, bus, &rt); // op=0x323C
    ctx.pc = 0x003CDCu; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0x5u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_003CCC; } // 0x003CE0: Bcc
    ctx.pc = 0x003CE2u; m68k::step_one(ctx, bus, &rt); // op=0x323C
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_003CCC; // 0x003CE6: BRA
L_003CE8:;
    ctx.pc = 0x003CE8u; m68k::step_one(ctx, bus, &rt); // op=0x5302
    if (m68k_cc(ctx, 0x6u)) goto L_003D0C; // 0x003CEA: Bcc
    ctx.pc = 0x003CECu; m68k::step_one(ctx, bus, &rt); // op=0x0C78
    if (m68k_cc(ctx, 0x4u)) goto L_003D0C; // 0x003CF2: Bcc
    ctx.pc = 0x003CF4u; m68k::step_one(ctx, bus, &rt); // op=0x323C
    ctx.pc = 0x003CF8u; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0x5u)) goto L_003D08; // 0x003CFC: Bcc
    ctx.pc = 0x003CFEu; m68k::step_one(ctx, bus, &rt); // op=0x323C
    ctx.pc = 0x003D02u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
L_003D08:;
    ctx.pc = 0x003D08u; m68k::step_one(ctx, bus, &rt); // op=0x31C1
L_003D0C:;
    // 0x003D0C: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_003E4A(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_003E4A:;
    ctx.pc = 0x003E4Au; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x6u)) goto L_003F22; // 0x003E4E: Bcc
    ctx.pc = 0x003E52u; m68k::step_one(ctx, bus, &rt); // op=0x45F9
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x003E58: MOVEQ
    ctx.pc = 0x003E5Au; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x003E5Eu; m68k::step_one(ctx, bus, &rt); // op=0xE748
    ctx.pc = 0x003E60u; m68k::step_one(ctx, bus, &rt); // op=0xD4C0
    ctx.d[1] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x003E62: MOVEQ
    ctx.pc = 0x003E64u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x6u)) goto L_003E6E; // 0x003E68: Bcc
    ctx.d[1] = uint32_t(int32_t(1)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x003E6A: MOVEQ
    ctx.pc = 0x003E6Cu; m68k::step_one(ctx, bus, &rt); // op=0x514A
L_003E6E:;
    ctx.pc = 0x003E6Eu; m68k::step_one(ctx, bus, &rt); // op=0x43F8
L_003E72:;
    ctx.pc = 0x003E72u; m68k::step_one(ctx, bus, &rt); // op=0x3029
    ctx.pc = 0x003E76u; m68k::step_one(ctx, bus, &rt); // op=0xB052
    if (m68k_cc(ctx, 0x5u)) goto L_003F0C; // 0x003E78: Bcc
    ctx.pc = 0x003E7Cu; m68k::step_one(ctx, bus, &rt); // op=0xB06A
    if (m68k_cc(ctx, 0x4u)) goto L_003F0C; // 0x003E80: Bcc
    ctx.pc = 0x003E84u; m68k::step_one(ctx, bus, &rt); // op=0x3429
    ctx.pc = 0x003E88u; m68k::step_one(ctx, bus, &rt); // op=0xB46A
    if (m68k_cc(ctx, 0x5u)) goto L_003F0C; // 0x003E8C: Bcc
    ctx.pc = 0x003E8Eu; m68k::step_one(ctx, bus, &rt); // op=0xB46A
    if (m68k_cc(ctx, 0x4u)) goto L_003F0C; // 0x003E92: Bcc
    ctx.pc = 0x003E94u; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x003E98u; m68k::step_one(ctx, bus, &rt); // op=0x0200
    if (m68k_cc(ctx, 0x6u)) goto L_003EA8; // 0x003E9C: Bcc
    ctx.pc = 0x003E9Eu; m68k::step_one(ctx, bus, &rt); // op=0x303C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003EA8u); rt.call(0x001394u); // 0x003EA2: JSR
L_003EA8:;
    ctx.pc = 0x003EA8u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x6u)) goto L_003F22; // 0x003EAC: Bcc
    ctx.pc = 0x003EB0u; m68k::step_one(ctx, bus, &rt); // op=0x0C29
    if (m68k_cc(ctx, 0x4u)) goto L_003F1E; // 0x003EB6: Bcc
    ctx.pc = 0x003EB8u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x003EBEu; m68k::step_one(ctx, bus, &rt); // op=0x0440
    ctx.pc = 0x003EC2u; m68k::step_one(ctx, bus, &rt); // op=0xB052
    if (m68k_cc(ctx, 0x4u)) goto L_003ED6; // 0x003EC4: Bcc
    ctx.d[0] = uint32_t(int32_t(2)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x003EC6: MOVEQ
    ctx.pc = 0x003EC8u; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x6u)) goto L_003ED2; // 0x003ECE: Bcc
    ctx.pc = 0x003ED0u; m68k::step_one(ctx, bus, &rt); // op=0x4440
L_003ED2:;
    ctx.pc = 0x003ED2u; m68k::step_one(ctx, bus, &rt); // op=0xD169
L_003ED6:;
    ctx.pc = 0x003ED6u; m68k::step_one(ctx, bus, &rt); // op=0x5869
    ctx.pc = 0x003EDAu; m68k::step_one(ctx, bus, &rt); // op=0x337C
    ctx.pc = 0x003EE0u; m68k::step_one(ctx, bus, &rt); // op=0x337C
    ctx.pc = 0x003EE6u; m68k::step_one(ctx, bus, &rt); // op=0x137C
    ctx.pc = 0x003EECu; m68k::step_one(ctx, bus, &rt); // op=0x08E9
    ctx.pc = 0x003EF2u; m68k::step_one(ctx, bus, &rt); // op=0x0838
    if (m68k_cc(ctx, 0x7u)) goto L_003EFE; // 0x003EF8: Bcc
    ctx.pc = 0x003EFAu; m68k::step_one(ctx, bus, &rt); // op=0x5369
L_003EFE:;
    ctx.pc = 0x003EFEu; m68k::step_one(ctx, bus, &rt); // op=0x0838
    if (m68k_cc(ctx, 0x7u)) goto L_003F0A; // 0x003F04: Bcc
    ctx.pc = 0x003F06u; m68k::step_one(ctx, bus, &rt); // op=0x5269
L_003F0A:;
    // 0x003F0A: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_003F0C:;
    ctx.pc = 0x003F0Cu; m68k::step_one(ctx, bus, &rt); // op=0x504A
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_003E72; } // 0x003F0E: DBcc
    ctx.pc = 0x003F12u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x7u)) goto L_003F22; // 0x003F16: Bcc
    ctx.pc = 0x003F18u; m68k::step_one(ctx, bus, &rt); // op=0x137C
L_003F1E:;
    ctx.pc = 0x003F1Eu; m68k::step_one(ctx, bus, &rt); // op=0x4238
L_003F22:;
    // 0x003F22: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_003F4C(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_003F4C:;
    ctx.pc = 0x003F4Cu; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.pc = 0x003F50u; m68k::step_one(ctx, bus, &rt); // op=0x0829
    if (m68k_cc(ctx, 0x6u)) goto L_003F82; // 0x003F56: Bcc
    ctx.pc = 0x003F58u; m68k::step_one(ctx, bus, &rt); // op=0x3029
    ctx.pc = 0x003F5Cu; m68k::step_one(ctx, bus, &rt); // op=0xE248
    ctx.pc = 0x003F5Eu; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.pc = 0x003F62u; m68k::step_one(ctx, bus, &rt); // op=0x1229
    ctx.pc = 0x003F66u; m68k::step_one(ctx, bus, &rt); // op=0x0241
    ctx.pc = 0x003F6Au; m68k::step_one(ctx, bus, &rt); // op=0xD041
    ctx.pc = 0x003F6Cu; m68k::step_one(ctx, bus, &rt); // op=0x45F8
    ctx.pc = 0x003F70u; m68k::step_one(ctx, bus, &rt); // op=0x1032
    ctx.pc = 0x003F74u; m68k::step_one(ctx, bus, &rt); // op=0x45FA
    ctx.d[1] = uint32_t(int32_t(6)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x003F78: MOVEQ
L_003F7A:;
    ctx.pc = 0x003F7Au; m68k::step_one(ctx, bus, &rt); // op=0xB022
    if (!m68k_cc(ctx, 0x7u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_003F7A; } // 0x003F7C: DBcc
    if (m68k_cc(ctx, 0x7u)) goto L_003F94; // 0x003F80: Bcc
L_003F82:;
    ctx.pc = 0x003F82u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x7u)) goto L_003F92; // 0x003F86: Bcc
    ctx.pc = 0x003F88u; m68k::step_one(ctx, bus, &rt); // op=0x337C
    ctx.pc = 0x003F8Eu; m68k::step_one(ctx, bus, &rt); // op=0x4238
L_003F92:;
    // 0x003F92: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_003F94:;
    ctx.pc = 0x003F94u; m68k::step_one(ctx, bus, &rt); // op=0x0C41
    if (m68k_cc(ctx, 0x4u)) goto L_003F9C; // 0x003F98: Bcc
    // 0x003F9A: NOP
L_003F9C:;
    ctx.pc = 0x003F9Cu; m68k::step_one(ctx, bus, &rt); // op=0x08A9
    ctx.pc = 0x003FA2u; m68k::step_one(ctx, bus, &rt); // op=0x103B
    ctx.pc = 0x003FA6u; m68k::step_one(ctx, bus, &rt); // op=0x1340
    if (m68k_cc(ctx, 0xAu)) goto L_003FB2; // 0x003FAA: Bcc
    ctx.pc = 0x003FACu; m68k::step_one(ctx, bus, &rt); // op=0x08E9
L_003FB2:;
    ctx.pc = 0x003FB2u; m68k::step_one(ctx, bus, &rt); // op=0x4229
    ctx.pc = 0x003FB6u; m68k::step_one(ctx, bus, &rt); // op=0x137C
    ctx.pc = 0x003FBCu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x003FC2u; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x003FC6u; m68k::step_one(ctx, bus, &rt); // op=0x0200
    if (m68k_cc(ctx, 0x6u)) goto L_003FD6; // 0x003FCA: Bcc
    ctx.pc = 0x003FCCu; m68k::step_one(ctx, bus, &rt); // op=0x303C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x003FD6u); rt.call(0x001394u); // 0x003FD0: JSR
L_003FD6:;
    // 0x003FD6: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_003FE8(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_003FE8:;
    ctx.pc = 0x003FE8u; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x6u)) goto L_004028; // 0x003FEC: Bcc
    // 0x003FEE: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_004028:;
    ctx.pc = 0x004028u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0xAu)) goto L_00403A; // 0x00402C: Bcc
    ctx.pc = 0x00402Eu; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0xBu)) goto L_00403A; // 0x004032: Bcc
    ctx.pc = 0x004034u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
L_00403A:;
    ctx.pc = 0x00403Au; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x004040: MOVEQ
    ctx.pc = 0x004042u; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x004046u; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x6u)) goto L_004050; // 0x00404C: Bcc
    ctx.d[0] = uint32_t(int32_t(6)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x00404E: MOVEQ
L_004050:;
    ctx.pc = 0x004050u; m68k::step_one(ctx, bus, &rt); // op=0xE548
    ctx.pc = 0x004052u; m68k::step_one(ctx, bus, &rt); // op=0x2271
    ctx.pc = 0x004056u; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0xAu)) goto L_00406E; // 0x00405A: Bcc
    ctx.pc = 0x00405Cu; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x004062u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x004066u; m68k::step_one(ctx, bus, &rt); // op=0x5340
    ctx.pc = 0x004068u; m68k::step_one(ctx, bus, &rt); // op=0xE548
    ctx.pc = 0x00406Au; m68k::step_one(ctx, bus, &rt); // op=0x2271
L_00406E:;
    ctx.pc = 0x00406Eu; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x004072u; m68k::step_one(ctx, bus, &rt); // op=0xD2C0
    ctx.pc = 0x004074u; m68k::step_one(ctx, bus, &rt); // op=0x1011
    ctx.pc = 0x004076u; m68k::step_one(ctx, bus, &rt); // op=0x41F8
    ctx.pc = 0x00407Au; m68k::step_one(ctx, bus, &rt); // op=0x1200
    ctx.d[2] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x00407C: MOVEQ
    ctx.pc = 0x00407Eu; m68k::step_one(ctx, bus, &rt); // op=0xB500
    ctx.pc = 0x004080u; m68k::step_one(ctx, bus, &rt); // op=0x10C1
    ctx.pc = 0x004082u; m68k::step_one(ctx, bus, &rt); // op=0xC001
    ctx.pc = 0x004084u; m68k::step_one(ctx, bus, &rt); // op=0x10C0
    ctx.pc = 0x004086u; m68k::step_one(ctx, bus, &rt); // op=0x5338
    if (m68k_cc(ctx, 0x4u)) goto L_004096; // 0x00408A: Bcc
    ctx.pc = 0x00408Cu; m68k::step_one(ctx, bus, &rt); // op=0x11E9
    ctx.pc = 0x004092u; m68k::step_one(ctx, bus, &rt); // op=0x5478
L_004096:;
    // 0x004096: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_004108(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_004108:;
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x004108: MOVEQ
    ctx.pc = 0x00410Au; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x00410Eu; m68k::step_one(ctx, bus, &rt); // op=0xE548
    ctx.pc = 0x004110u; m68k::step_one(ctx, bus, &rt); // op=0x21FB
    // 0x004116: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_004130(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_004130:;
    ctx.pc = 0x004130u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.pc = 0x004134u; m68k::step_one(ctx, bus, &rt); // op=0x45F9
    ctx.d[1] = uint32_t(int32_t(32)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x00413A: MOVEQ
L_00413C:;
    ctx.pc = 0x00413Cu; m68k::step_one(ctx, bus, &rt); // op=0x32DA
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00413C; } // 0x00413E: DBcc
    // 0x004142: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_004186(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_004186:;
    ctx.pc = 0x004186u; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x4u)) goto L_0041D4; // 0x00418C: Bcc
    ctx.pc = 0x00418Eu; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.pc = 0x004192u; m68k::step_one(ctx, bus, &rt); // op=0x45F9
    ctx.pc = 0x004198u; m68k::step_one(ctx, bus, &rt); // op=0x3619
    ctx.d[1] = uint32_t(int32_t(15)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x00419A: MOVEQ
L_00419C:;
    ctx.pc = 0x00419Cu; m68k::step_one(ctx, bus, &rt); // op=0x341A
    ctx.pc = 0x00419Eu; m68k::step_one(ctx, bus, &rt); // op=0x381A
    ctx.pc = 0x0041A0u; m68k::step_one(ctx, bus, &rt); // op=0x0303
    if (m68k_cc(ctx, 0x6u)) goto L_0041B8; // 0x0041A2: Bcc
    ctx.pc = 0x0041A4u; m68k::step_one(ctx, bus, &rt); // op=0x3029
    ctx.pc = 0x0041A8u; m68k::step_one(ctx, bus, &rt); // op=0xD042
    ctx.pc = 0x0041AAu; m68k::step_one(ctx, bus, &rt); // op=0x3340
    ctx.pc = 0x0041AEu; m68k::step_one(ctx, bus, &rt); // op=0xD151
    ctx.pc = 0x0041B0u; m68k::step_one(ctx, bus, &rt); // op=0xB811
    if (m68k_cc(ctx, 0x2u)) goto L_0041CA; // 0x0041B2: Bcc
    ctx.pc = 0x0041B4u; m68k::step_one(ctx, bus, &rt); // op=0x03C3
    goto L_0041CA; // 0x0041B6: BRA
L_0041B8:;
    ctx.pc = 0x0041B8u; m68k::step_one(ctx, bus, &rt); // op=0x3029
    ctx.pc = 0x0041BCu; m68k::step_one(ctx, bus, &rt); // op=0x9042
    ctx.pc = 0x0041BEu; m68k::step_one(ctx, bus, &rt); // op=0x3340
    ctx.pc = 0x0041C2u; m68k::step_one(ctx, bus, &rt); // op=0xD151
    ctx.pc = 0x0041C4u; m68k::step_one(ctx, bus, &rt); // op=0xB811
    if (m68k_cc(ctx, 0x3u)) goto L_0041CA; // 0x0041C6: Bcc
    ctx.pc = 0x0041C8u; m68k::step_one(ctx, bus, &rt); // op=0x0383
L_0041CA:;
    ctx.pc = 0x0041CAu; m68k::step_one(ctx, bus, &rt); // op=0x5849
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00419C; } // 0x0041CC: DBcc
    ctx.pc = 0x0041D0u; m68k::step_one(ctx, bus, &rt); // op=0x31C3
L_0041D4:;
    // 0x0041D4: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_004216(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_004216:;
    ctx.pc = 0x004216u; m68k::step_one(ctx, bus, &rt); // op=0x5338
    if (m68k_cc(ctx, 0xAu)) goto L_00422C; // 0x00421A: Bcc
    ctx.pc = 0x00421Cu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x004222u; m68k::step_one(ctx, bus, &rt); // op=0x5338
    ctx.pc = 0x004226u; m68k::step_one(ctx, bus, &rt); // op=0x0238
L_00422C:;
    ctx.pc = 0x00422Cu; m68k::step_one(ctx, bus, &rt); // op=0x5338
    if (m68k_cc(ctx, 0xAu)) goto L_004242; // 0x004230: Bcc
    ctx.pc = 0x004232u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x004238u; m68k::step_one(ctx, bus, &rt); // op=0x5238
    ctx.pc = 0x00423Cu; m68k::step_one(ctx, bus, &rt); // op=0x0238
L_004242:;
    ctx.pc = 0x004242u; m68k::step_one(ctx, bus, &rt); // op=0x5338
    if (m68k_cc(ctx, 0xAu)) goto L_004260; // 0x004246: Bcc
    ctx.pc = 0x004248u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x00424Eu; m68k::step_one(ctx, bus, &rt); // op=0x5238
    ctx.pc = 0x004252u; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x5u)) goto L_004260; // 0x004258: Bcc
    ctx.pc = 0x00425Au; m68k::step_one(ctx, bus, &rt); // op=0x11FC
L_004260:;
    ctx.pc = 0x004260u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x7u)) goto L_004282; // 0x004264: Bcc
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x004266: MOVEQ
    ctx.pc = 0x004268u; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x00426Cu; m68k::step_one(ctx, bus, &rt); // op=0xD078
    ctx.pc = 0x004270u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x004274u; m68k::step_one(ctx, bus, &rt); // op=0xEF58
    ctx.pc = 0x004276u; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.pc = 0x00427Au; m68k::step_one(ctx, bus, &rt); // op=0x11C0
    ctx.pc = 0x00427Eu; m68k::step_one(ctx, bus, &rt); // op=0x5338
L_004282:;
    // 0x004282: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_004284(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
    goto L_004284;
L_0015AA:;
    ctx.pc = 0x0015AAu; m68k::step_one(ctx, bus, &rt); // op=0x48E7
    ctx.pc = 0x0015AEu; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x0015B4u; m68k::step_one(ctx, bus, &rt); // op=0xD040
    ctx.pc = 0x0015B6u; m68k::step_one(ctx, bus, &rt); // op=0x3031
    ctx.pc = 0x0015BAu; m68k::step_one(ctx, bus, &rt); // op=0x43F1
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0015C0u); rt.call(0x0015D6u); // 0x0015BE: BSR
    ctx.pc = 0x0015C0u; m68k::step_one(ctx, bus, &rt); // op=0x45F8
    ctx.pc = 0x0015C4u; m68k::step_one(ctx, bus, &rt); // op=0x3019
    if (m68k_cc(ctx, 0xBu)) goto L_0015D0; // 0x0015C6: Bcc
L_0015C8:;
    ctx.pc = 0x0015C8u; m68k::step_one(ctx, bus, &rt); // op=0x24D9
    ctx.pc = 0x0015CAu; m68k::step_one(ctx, bus, &rt); // op=0x34D9
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[0] & 0xFFFFu) - 1u; ctx.d[0] = (ctx.d[0] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_0015C8; } // 0x0015CC: DBcc
L_0015D0:;
    ctx.pc = 0x0015D0u; m68k::step_one(ctx, bus, &rt); // op=0x4CDF
    // 0x0015D4: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_004284:;
    ctx.pc = 0x004284u; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x6u)) goto L_0042BA; // 0x004288: Bcc
    ctx.pc = 0x00428Cu; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x7u)) goto L_0042BA; // 0x004292: Bcc
    ctx.pc = 0x004294u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x004298u; m68k::step_one(ctx, bus, &rt); // op=0x3238
    ctx.pc = 0x00429Cu; m68k::step_one(ctx, bus, &rt); // op=0x0441
    ctx.pc = 0x0042A0u; m68k::step_one(ctx, bus, &rt); // op=0xB041
    if (m68k_cc(ctx, 0xDu)) goto L_0042BA; // 0x0042A2: Bcc
    ctx.pc = 0x0042A4u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x7u)) goto L_0042BA; // 0x0042A8: Bcc
    ctx.pc = 0x0042AAu; m68k::step_one(ctx, bus, &rt); // op=0xB278
    if (m68k_cc(ctx, 0x7u)) goto L_0042BA; // 0x0042AE: Bcc
    ctx.pc = 0x0042B0u; m68k::step_one(ctx, bus, &rt); // op=0x31C1
    ctx.d[0] = uint32_t(int32_t(18)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0042B4: MOVEQ
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_0015AA; // 0x0042B6: BRA
L_0042BA:;
    // 0x0042BA: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_0045EC(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_0045EC:;
    ctx.pc = 0x0045ECu; m68k::step_one(ctx, bus, &rt); // op=0x303C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0045F4u); rt.call(0x001394u); // 0x0045F0: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0045F8u); rt.call(0x001F50u); // 0x0045F4: BSR
    ctx.pc = 0x0045F8u; m68k::step_one(ctx, bus, &rt); // op=0x46FC
    ctx.pc = 0x0045FCu; m68k::step_one(ctx, bus, &rt); // op=0x4DF9
    ctx.pc = 0x004602u; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x004606u; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x00460Au; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x004610u; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x004614u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x004618u; m68k::step_one(ctx, bus, &rt); // op=0x0200
    ctx.pc = 0x00461Cu; m68k::step_one(ctx, bus, &rt); // op=0x33C0
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004626u); rt.call(0x0012C4u); // 0x004622: BSR
    ctx.pc = 0x004626u; m68k::step_one(ctx, bus, &rt); // op=0x46FC
    ctx.pc = 0x00462Au; m68k::step_one(ctx, bus, &rt); // op=0x4BF9
    ctx.pc = 0x004630u; m68k::step_one(ctx, bus, &rt); // op=0x3ABC
    ctx.pc = 0x004634u; m68k::step_one(ctx, bus, &rt); // op=0x2ABC
    ctx.pc = 0x00463Au; m68k::step_one(ctx, bus, &rt); // op=0x3ABC
    ctx.pc = 0x00463Eu; m68k::step_one(ctx, bus, &rt); // op=0x2ABC
    ctx.pc = 0x004644u; m68k::step_one(ctx, bus, &rt); // op=0x33FC
L_00464C:;
    ctx.pc = 0x00464Cu; m68k::step_one(ctx, bus, &rt); // op=0x3215
    ctx.pc = 0x00464Eu; m68k::step_one(ctx, bus, &rt); // op=0x0801
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_00464C; } // 0x004652: Bcc
    ctx.pc = 0x004654u; m68k::step_one(ctx, bus, &rt); // op=0x3ABC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00465Cu); rt.call(0x0048ACu); // 0x004658: BSR
    ctx.d[0] = uint32_t(int32_t(20)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x00465C: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004662u); rt.call(0x0016E4u); // 0x00465E: BSR
    ctx.pc = 0x004662u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x004666: MOVEQ
    ctx.pc = 0x004668u; m68k::step_one(ctx, bus, &rt); // op=0x323C
L_00466C:;
    ctx.pc = 0x00466Cu; m68k::step_one(ctx, bus, &rt); // op=0x22C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00466C; } // 0x00466E: DBcc
    ctx.pc = 0x004672u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x004676: MOVEQ
    ctx.pc = 0x004678u; m68k::step_one(ctx, bus, &rt); // op=0x323C
L_00467C:;
    ctx.pc = 0x00467Cu; m68k::step_one(ctx, bus, &rt); // op=0x22C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00467C; } // 0x00467E: DBcc
    ctx.pc = 0x004682u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x004686: MOVEQ
    ctx.pc = 0x004688u; m68k::step_one(ctx, bus, &rt); // op=0x323C
L_00468C:;
    ctx.pc = 0x00468Cu; m68k::step_one(ctx, bus, &rt); // op=0x22C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00468C; } // 0x00468E: DBcc
    ctx.pc = 0x004692u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x004696: MOVEQ
    ctx.pc = 0x004698u; m68k::step_one(ctx, bus, &rt); // op=0x323C
L_00469C:;
    ctx.pc = 0x00469Cu; m68k::step_one(ctx, bus, &rt); // op=0x22C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00469C; } // 0x00469E: DBcc
    ctx.pc = 0x0046A2u; m68k::step_one(ctx, bus, &rt); // op=0x4238
    ctx.pc = 0x0046A6u; m68k::step_one(ctx, bus, &rt); // op=0x4278
    ctx.d[0] = uint32_t(int32_t(10)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0046AA: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0046B0u); rt.call(0x0020D0u); // 0x0046AC: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0046B6u); rt.call(0x01C388u); // 0x0046B0: JSR
    ctx.pc = 0x0046B6u; m68k::step_one(ctx, bus, &rt); // op=0x21FC
    ctx.pc = 0x0046BEu; m68k::step_one(ctx, bus, &rt); // op=0x21FC
    ctx.pc = 0x0046C6u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0046D0u); rt.call(0x004972u); // 0x0046CC: BSR
    ctx.pc = 0x0046D0u; m68k::step_one(ctx, bus, &rt); // op=0x4278
    ctx.pc = 0x0046D4u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x0046DAu; m68k::step_one(ctx, bus, &rt); // op=0x303C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0046E2u); rt.call(0x00138Eu); // 0x0046DE: BSR
    ctx.pc = 0x0046E2u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x0046E8u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.d[0] = uint32_t(int32_t(6)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0046EE: MOVEQ
    ctx.pc = 0x0046F0u; m68k::step_one(ctx, bus, &rt); // op=0xE548
    ctx.pc = 0x0046F2u; m68k::step_one(ctx, bus, &rt); // op=0x2271
    ctx.pc = 0x0046F6u; m68k::step_one(ctx, bus, &rt); // op=0x11E9
    ctx.pc = 0x0046FCu; m68k::step_one(ctx, bus, &rt); // op=0x5338
    ctx.pc = 0x004700u; m68k::step_one(ctx, bus, &rt); // op=0x4278
    ctx.pc = 0x004704u; m68k::step_one(ctx, bus, &rt); // op=0x4238
    ctx.pc = 0x004708u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x00470Eu; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x004714u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x7u)) goto L_004728; // 0x004718: Bcc
    ctx.pc = 0x00471Au; m68k::step_one(ctx, bus, &rt); // op=0x0838
    if (m68k_cc(ctx, 0x7u)) goto L_004728; // 0x004720: Bcc
    ctx.pc = 0x004722u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
L_004728:;
    ctx.pc = 0x004728u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x00472Cu; m68k::step_one(ctx, bus, &rt); // op=0x0000
    ctx.pc = 0x004730u; m68k::step_one(ctx, bus, &rt); // op=0x33C0
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00473Au); rt.call(0x001EA4u); // 0x004736: BSR
L_00473A:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00473Eu); rt.call(0x0013A0u); // 0x00473A: BSR
    ctx.pc = 0x00473Eu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004748u); rt.call(0x002984u); // 0x004744: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00474Cu); rt.call(0x003FE8u); // 0x004748: BSR
    ctx.pc = 0x00474Cu; m68k::step_one(ctx, bus, &rt); // op=0x31F8
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004758u); rt.call(0x00DAE8u); // 0x004752: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00475Eu); rt.call(0x00DE12u); // 0x004758: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004764u); rt.call(0x01BE5Au); // 0x00475E: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004768u); rt.call(0x004BF4u); // 0x004764: BSR
    ctx.pc = 0x004768u; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x7u)) goto L_004776; // 0x00476C: Bcc
    ctx.pc = 0x00476Eu; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x7u)) goto L_0048A4; // 0x004772: Bcc
L_004776:;
    ctx.pc = 0x004776u; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x7u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_00473A; } // 0x00477C: Bcc
    ctx.pc = 0x004780u; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x6u)) goto L_0048A4; // 0x004784: Bcc
    ctx.pc = 0x004788u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x00478Eu; m68k::step_one(ctx, bus, &rt); // op=0x0C78
    if (m68k_cc(ctx, 0x5u)) goto L_00479A; // 0x004794: Bcc
    ctx.pc = 0x004796u; m68k::step_one(ctx, bus, &rt); // op=0x4278
L_00479A:;
    ctx.pc = 0x00479Au; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x0047A0u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x0047A6u; m68k::step_one(ctx, bus, &rt); // op=0x4278
L_0047AA:;
    ctx.pc = 0x0047AAu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0047B4u); rt.call(0x002984u); // 0x0047B0: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0047B8u); rt.call(0x003FE8u); // 0x0047B4: BSR
    ctx.pc = 0x0047B8u; m68k::step_one(ctx, bus, &rt); // op=0x31F8
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0047C4u); rt.call(0x00DAE8u); // 0x0047BE: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0047CAu); rt.call(0x00DE12u); // 0x0047C4: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0047D0u); rt.call(0x01BE5Au); // 0x0047CA: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0047D4u); rt.call(0x004BF4u); // 0x0047D0: BSR
    ctx.pc = 0x0047D4u; m68k::step_one(ctx, bus, &rt); // op=0x5378
    if (m68k_cc(ctx, 0xAu)) goto L_0047E4; // 0x0047D8: Bcc
    ctx.pc = 0x0047DAu; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0047E4u); rt.call(0x001F70u); // 0x0047E0: BSR
L_0047E4:;
    ctx.pc = 0x0047E4u; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_0047AA; } // 0x0047E8: Bcc
    ctx.pc = 0x0047EAu; m68k::step_one(ctx, bus, &rt); // op=0x46FC
    ctx.pc = 0x0047EEu; m68k::step_one(ctx, bus, &rt); // op=0x4DF9
    ctx.pc = 0x0047F4u; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x0047F8u; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x0047FCu; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004804u); rt.call(0x0012C4u); // 0x004800: BSR
    ctx.pc = 0x004804u; m68k::step_one(ctx, bus, &rt); // op=0x23FC
    ctx.pc = 0x00480Eu; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004818u); rt.call(0x001438u); // 0x004814: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00481Eu); rt.call(0x01D4ECu); // 0x004818: JSR
    ctx.pc = 0x00481Eu; m68k::step_one(ctx, bus, &rt); // op=0x46FC
    ctx.d[0] = uint32_t(int32_t(17)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x004822: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004828u); rt.call(0x0020ECu); // 0x004824: BSR
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x004828: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00482Eu); rt.call(0x0015AAu); // 0x00482A: BSR
    ctx.d[0] = uint32_t(int32_t(27)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x00482E: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004834u); rt.call(0x001578u); // 0x004830: BSR
    ctx.pc = 0x004834u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x00483Au; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x004840u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x004844u; m68k::step_one(ctx, bus, &rt); // op=0xC0FC
    ctx.pc = 0x004848u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x00484Cu; m68k::step_one(ctx, bus, &rt); // op=0x303C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004856u); rt.call(0x001394u); // 0x004850: JSR
    ctx.pc = 0x004856u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x00485A: MOVEQ
    ctx.pc = 0x00485Cu; m68k::step_one(ctx, bus, &rt); // op=0x323C
L_004860:;
    ctx.pc = 0x004860u; m68k::step_one(ctx, bus, &rt); // op=0x22C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_004860; } // 0x004862: DBcc
    ctx.pc = 0x004866u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
L_00486C:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004870u); rt.call(0x0013A0u); // 0x00486C: BSR
    ctx.pc = 0x004870u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00487Au); rt.call(0x002984u); // 0x004876: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004880u); rt.call(0x00DAE8u); // 0x00487A: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004886u); rt.call(0x00DE12u); // 0x004880: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00488Au); rt.call(0x0015E4u); // 0x004886: BSR
    ctx.pc = 0x00488Au; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x7u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_00486C; } // 0x00488E: Bcc
    ctx.pc = 0x004890u; m68k::step_one(ctx, bus, &rt); // op=0x4AB8
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_00486C; } // 0x004894: Bcc
    ctx.pc = 0x004896u; m68k::step_one(ctx, bus, &rt); // op=0x303C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00489Eu); rt.call(0x001394u); // 0x00489A: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0048A2u); rt.call(0x001F50u); // 0x00489E: BSR
    // 0x0048A2: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_0048A4:;
    ctx.pc = 0x0048A4u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    // 0x0048AA: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_0048AC(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_0048AC:;
    ctx.pc = 0x0048ACu; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x0048B2u; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.pc = 0x0048B8u; m68k::step_one(ctx, bus, &rt); // op=0x303C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0048C0u); rt.call(0x001716u); // 0x0048BC: BSR
    ctx.pc = 0x0048C0u; m68k::step_one(ctx, bus, &rt); // op=0x263C
    ctx.pc = 0x0048C6u; m68k::step_one(ctx, bus, &rt); // op=0x45F9
    ctx.d[7] = uint32_t(int32_t(6)); ctx.set_nz(ctx.d[7], 32); ctx.sr &= ~0x03u; // 0x0048CC: MOVEQ
L_0048CE:;
    ctx.pc = 0x0048CEu; m68k::step_one(ctx, bus, &rt); // op=0x2003
    ctx.d[6] = uint32_t(int32_t(3)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x0048D0: MOVEQ
    ctx.d[4] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x0048D2: MOVEQ
    ctx.pc = 0x0048D4u; m68k::step_one(ctx, bus, &rt); // op=0x0C47
    if (m68k_cc(ctx, 0x4u)) goto L_0048DC; // 0x0048D8: Bcc
    ctx.d[4] = uint32_t(int32_t(1)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x0048DA: MOVEQ
L_0048DC:;
    ctx.d[5] = uint32_t(int32_t(7)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x0048DC: MOVEQ
L_0048DE:;
    ctx.pc = 0x0048DEu; m68k::step_one(ctx, bus, &rt); // op=0x224A
    ctx.pc = 0x0048E0u; m68k::step_one(ctx, bus, &rt); // op=0x0A04
    if (m68k_cc(ctx, 0x6u)) goto L_0048F2; // 0x0048E4: Bcc
    ctx.pc = 0x0048E6u; m68k::step_one(ctx, bus, &rt); // op=0x0C47
    if (m68k_cc(ctx, 0x6u)) goto L_004902; // 0x0048EA: Bcc
    ctx.pc = 0x0048ECu; m68k::step_one(ctx, bus, &rt); // op=0x43F9
L_0048F2:;
    ctx.pc = 0x0048F2u; m68k::step_one(ctx, bus, &rt); // op=0x48E7
    ctx.d[1] = uint32_t(int32_t(7)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x0048F6: MOVEQ
    ctx.d[2] = uint32_t(int32_t(7)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x0048F8: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0048FEu); rt.call(0x001418u); // 0x0048FA: BSR
    ctx.pc = 0x0048FEu; m68k::step_one(ctx, bus, &rt); // op=0x4CDF
L_004902:;
    ctx.pc = 0x004902u; m68k::step_one(ctx, bus, &rt); // op=0x0680
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[5] & 0xFFFFu) - 1u; ctx.d[5] = (ctx.d[5] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_0048DE; } // 0x004908: DBcc
    ctx.pc = 0x00490Cu; m68k::step_one(ctx, bus, &rt); // op=0x0680
    ctx.pc = 0x004912u; m68k::step_one(ctx, bus, &rt); // op=0x0A04
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[6] & 0xFFFFu) - 1u; ctx.d[6] = (ctx.d[6] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_0048DC; } // 0x004916: DBcc
    ctx.pc = 0x00491Au; m68k::step_one(ctx, bus, &rt); // op=0x0683
    if (m68k_cc(ctx, 0xAu)) goto L_00492C; // 0x004920: Bcc
    ctx.pc = 0x004922u; m68k::step_one(ctx, bus, &rt); // op=0x4843
    ctx.pc = 0x004924u; m68k::step_one(ctx, bus, &rt); // op=0x0683
    ctx.pc = 0x00492Au; m68k::step_one(ctx, bus, &rt); // op=0x4843
L_00492C:;
    ctx.pc = 0x00492Cu; m68k::step_one(ctx, bus, &rt); // op=0xD4FC
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[7] & 0xFFFFu) - 1u; ctx.d[7] = (ctx.d[7] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_0048CE; } // 0x004930: DBcc
    ctx.pc = 0x004934u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x00493Au; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.pc = 0x004940u; m68k::step_one(ctx, bus, &rt); // op=0x303C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004948u); rt.call(0x001716u); // 0x004944: BSR
    ctx.pc = 0x004948u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x00494Eu; m68k::step_one(ctx, bus, &rt); // op=0x203C
    ctx.d[1] = uint32_t(int32_t(63)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x004954: MOVEQ
    ctx.d[2] = uint32_t(int32_t(31)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x004956: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00495Cu); rt.call(0x001418u); // 0x004958: BSR
    ctx.pc = 0x00495Cu; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x004962u; m68k::step_one(ctx, bus, &rt); // op=0x203C
    ctx.d[1] = uint32_t(int32_t(63)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x004968: MOVEQ
    ctx.d[2] = uint32_t(int32_t(63)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x00496A: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004970u); rt.call(0x001418u); // 0x00496C: BSR
    // 0x004970: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_004972(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_004972:;
    ctx.pc = 0x004972u; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x6u)) goto L_0049F6; // 0x004976: Bcc
    ctx.pc = 0x004978u; m68k::step_one(ctx, bus, &rt); // op=0x5378
    if (m68k_cc(ctx, 0xAu)) goto L_0049F6; // 0x00497C: Bcc
    ctx.pc = 0x00497Eu; m68k::step_one(ctx, bus, &rt); // op=0x4DF9
    ctx.pc = 0x004984u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x004988u; m68k::step_one(ctx, bus, &rt); // op=0x5278
    ctx.pc = 0x00498Cu; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.pc = 0x004990u; m68k::step_one(ctx, bus, &rt); // op=0xE548
    ctx.pc = 0x004992u; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.pc = 0x004998u; m68k::step_one(ctx, bus, &rt); // op=0xD0C0
    ctx.pc = 0x00499Au; m68k::step_one(ctx, bus, &rt); // op=0x1018
    if (m68k_cc(ctx, 0xAu)) goto L_0049A2; // 0x00499C: Bcc
    ctx.pc = 0x00499Eu; m68k::step_one(ctx, bus, &rt); // op=0x303C
L_0049A2:;
    ctx.pc = 0x0049A2u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0049A6: MOVEQ
    ctx.pc = 0x0049A8u; m68k::step_one(ctx, bus, &rt); // op=0x1018
    ctx.pc = 0x0049AAu; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x0049AEu; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x0049B4u; m68k::step_one(ctx, bus, &rt); // op=0x43F1
    ctx.pc = 0x0049B8u; m68k::step_one(ctx, bus, &rt); // op=0x303C
    ctx.pc = 0x0049BCu; m68k::step_one(ctx, bus, &rt); // op=0x1019
    ctx.pc = 0x0049BEu; m68k::step_one(ctx, bus, &rt); // op=0x3C80
    ctx.pc = 0x0049C0u; m68k::step_one(ctx, bus, &rt); // op=0x11D1
    ctx.pc = 0x0049C4u; m68k::step_one(ctx, bus, &rt); // op=0x303C
    ctx.pc = 0x0049C8u; m68k::step_one(ctx, bus, &rt); // op=0x1018
    ctx.pc = 0x0049CAu; m68k::step_one(ctx, bus, &rt); // op=0x3C80
    ctx.pc = 0x0049CCu; m68k::step_one(ctx, bus, &rt); // op=0x23FC
    ctx.pc = 0x0049D6u; m68k::step_one(ctx, bus, &rt); // op=0x23F8
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0049DE: MOVEQ
    ctx.pc = 0x0049E0u; m68k::step_one(ctx, bus, &rt); // op=0x1018
    if (m68k_cc(ctx, 0xBu)) goto L_0049F8; // 0x0049E2: Bcc
    ctx.pc = 0x0049E4u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x0049EAu; m68k::step_one(ctx, bus, &rt); // op=0xD2C0
    ctx.pc = 0x0049ECu; m68k::step_one(ctx, bus, &rt); // op=0x45F8
    ctx.pc = 0x0049F0u; m68k::step_one(ctx, bus, &rt); // op=0x24D9
    ctx.pc = 0x0049F2u; m68k::step_one(ctx, bus, &rt); // op=0x24D9
    ctx.pc = 0x0049F4u; m68k::step_one(ctx, bus, &rt); // op=0x24D9
L_0049F6:;
    // 0x0049F6: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_0049F8:;
    ctx.pc = 0x0049F8u; m68k::step_one(ctx, bus, &rt); // op=0x3238
    ctx.pc = 0x0049FCu; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0x5u)) goto L_004A04; // 0x004A00: Bcc
    ctx.pc = 0x004A02u; m68k::step_one(ctx, bus, &rt); // op=0x5241
L_004A04:;
    ctx.pc = 0x004A04u; m68k::step_one(ctx, bus, &rt); // op=0xC2FC
    ctx.pc = 0x004A08u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x004A0Eu; m68k::step_one(ctx, bus, &rt); // op=0xD2C1
    ctx.pc = 0x004A10u; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.pc = 0x004A14u; m68k::step_one(ctx, bus, &rt); // op=0x0880
    if (m68k_cc(ctx, 0x7u)) goto L_004A28; // 0x004A18: Bcc
    ctx.pc = 0x004A1Au; m68k::step_one(ctx, bus, &rt); // op=0x45F8
    ctx.pc = 0x004A1Eu; m68k::step_one(ctx, bus, &rt); // op=0x24D1
    ctx.pc = 0x004A20u; m68k::step_one(ctx, bus, &rt); // op=0x24E9
    ctx.pc = 0x004A24u; m68k::step_one(ctx, bus, &rt); // op=0x24E9
L_004A28:;
    ctx.pc = 0x004A28u; m68k::step_one(ctx, bus, &rt); // op=0xD2FC
    ctx.pc = 0x004A2Cu; m68k::step_one(ctx, bus, &rt); // op=0x45F8
    ctx.pc = 0x004A30u; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0x5u)) goto L_004A3E; // 0x004A34: Bcc
    ctx.pc = 0x004A36u; m68k::step_one(ctx, bus, &rt); // op=0x0440
    ctx.pc = 0x004A3Au; m68k::step_one(ctx, bus, &rt); // op=0x45F8
L_004A3E:;
    ctx.pc = 0x004A3Eu; m68k::step_one(ctx, bus, &rt); // op=0x3200
    ctx.pc = 0x004A40u; m68k::step_one(ctx, bus, &rt); // op=0xD040
    ctx.pc = 0x004A42u; m68k::step_one(ctx, bus, &rt); // op=0xD041
    ctx.pc = 0x004A44u; m68k::step_one(ctx, bus, &rt); // op=0xD2C0
    ctx.pc = 0x004A46u; m68k::step_one(ctx, bus, &rt); // op=0x24D9
    ctx.pc = 0x004A48u; m68k::step_one(ctx, bus, &rt); // op=0x34D9
    // 0x004A4A: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_004BF4(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_004BF4:;
    ctx.pc = 0x004BF4u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    if (m68k_cc(ctx, 0x6u)) goto L_004C06; // 0x004BF8: Bcc
    ctx.pc = 0x004BFAu; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x004C00u; m68k::step_one(ctx, bus, &rt); // op=0x31F8
L_004C06:;
    ctx.pc = 0x004C06u; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0x4u)) goto L_004C5E; // 0x004C0A: Bcc
    ctx.pc = 0x004C0Cu; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0x6u)) goto L_004C20; // 0x004C10: Bcc
    ctx.pc = 0x004C12u; m68k::step_one(ctx, bus, &rt); // op=0x5278
    ctx.pc = 0x004C16u; m68k::step_one(ctx, bus, &rt); // op=0x5278
    ctx.pc = 0x004C1Au; m68k::step_one(ctx, bus, &rt); // op=0x31F8
L_004C20:;
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x004C20: MOVEQ
    ctx.pc = 0x004C22u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x004C26u; m68k::step_one(ctx, bus, &rt); // op=0x4440
    ctx.pc = 0x004C28u; m68k::step_one(ctx, bus, &rt); // op=0x4840
    ctx.pc = 0x004C2Au; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x004C30u; m68k::step_one(ctx, bus, &rt); // op=0x47F8
    ctx.d[3] = uint32_t(int32_t(9)); ctx.set_nz(ctx.d[3], 32); ctx.sr &= ~0x03u; // 0x004C34: MOVEQ
L_004C36:;
    ctx.pc = 0x004C36u; m68k::step_one(ctx, bus, &rt); // op=0x302B
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004C3Eu); rt.call(0x0029B6u); // 0x004C3A: BSR
    ctx.d[2] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x004C3E: MOVEQ
    ctx.pc = 0x004C40u; m68k::step_one(ctx, bus, &rt); // op=0x1419
    ctx.pc = 0x004C42u; m68k::step_one(ctx, bus, &rt); // op=0xC1C2
    ctx.pc = 0x004C44u; m68k::step_one(ctx, bus, &rt); // op=0xE080
    ctx.pc = 0x004C46u; m68k::step_one(ctx, bus, &rt); // op=0x36C0
    ctx.pc = 0x004C48u; m68k::step_one(ctx, bus, &rt); // op=0x1419
    ctx.pc = 0x004C4Au; m68k::step_one(ctx, bus, &rt); // op=0x4882
    ctx.pc = 0x004C4Cu; m68k::step_one(ctx, bus, &rt); // op=0xD55B
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[3] & 0xFFFFu) - 1u; ctx.d[3] = (ctx.d[3] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_004C36; } // 0x004C4E: DBcc
    ctx.pc = 0x004C52u; m68k::step_one(ctx, bus, &rt); // op=0x47F8
    ctx.pc = 0x004C56u; m68k::step_one(ctx, bus, &rt); // op=0x45F9
    goto L_004C8E; // 0x004C5C: BRA
L_004C5E:;
    ctx.pc = 0x004C5Eu; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0x6u)) goto L_004C84; // 0x004C62: Bcc
    ctx.pc = 0x004C64u; m68k::step_one(ctx, bus, &rt); // op=0x5378
    ctx.pc = 0x004C68u; m68k::step_one(ctx, bus, &rt); // op=0x47F8
    ctx.pc = 0x004C6Cu; m68k::step_one(ctx, bus, &rt); // op=0x243C
    ctx.d[1] = uint32_t(int32_t(6)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x004C72: MOVEQ
L_004C74:;
    ctx.pc = 0x004C74u; m68k::step_one(ctx, bus, &rt); // op=0x2013
    ctx.pc = 0x004C76u; m68k::step_one(ctx, bus, &rt); // op=0x9082
    ctx.pc = 0x004C78u; m68k::step_one(ctx, bus, &rt); // op=0x26C0
    ctx.pc = 0x004C7Au; m68k::step_one(ctx, bus, &rt); // op=0x0482
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_004C74; } // 0x004C80: DBcc
L_004C84:;
    ctx.pc = 0x004C84u; m68k::step_one(ctx, bus, &rt); // op=0x47F8
    ctx.pc = 0x004C88u; m68k::step_one(ctx, bus, &rt); // op=0x45F9
L_004C8E:;
    ctx.pc = 0x004C8Eu; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.pc = 0x004C92u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x004C96u; m68k::step_one(ctx, bus, &rt); // op=0x4440
    ctx.pc = 0x004C98u; m68k::step_one(ctx, bus, &rt); // op=0x4840
    ctx.d[3] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[3], 32); ctx.sr &= ~0x03u; // 0x004C9A: MOVEQ
    ctx.pc = 0x004C9Cu; m68k::step_one(ctx, bus, &rt); // op=0x161A
    ctx.pc = 0x004C9Eu; m68k::step_one(ctx, bus, &rt); // op=0x3438
    ctx.pc = 0x004CA2u; m68k::step_one(ctx, bus, &rt); // op=0x4442
    ctx.pc = 0x004CA4u; m68k::step_one(ctx, bus, &rt); // op=0x0242
    ctx.pc = 0x004CA8u; m68k::step_one(ctx, bus, &rt); // op=0xE54A
L_004CAA:;
    ctx.pc = 0x004CAAu; m68k::step_one(ctx, bus, &rt); // op=0x301B
    ctx.pc = 0x004CACu; m68k::step_one(ctx, bus, &rt); // op=0x544B
    ctx.d[1] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x004CAE: MOVEQ
    ctx.pc = 0x004CB0u; m68k::step_one(ctx, bus, &rt); // op=0x121A
    ctx.pc = 0x004CB2u; m68k::step_one(ctx, bus, &rt); // op=0x5341
L_004CB4:;
    ctx.pc = 0x004CB4u; m68k::step_one(ctx, bus, &rt); // op=0x2380
    ctx.pc = 0x004CB8u; m68k::step_one(ctx, bus, &rt); // op=0x5842
    ctx.pc = 0x004CBAu; m68k::step_one(ctx, bus, &rt); // op=0x0242
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_004CB4; } // 0x004CBE: DBcc
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[3] & 0xFFFFu) - 1u; ctx.d[3] = (ctx.d[3] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_004CAA; } // 0x004CC2: DBcc
    // 0x004CC6: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_004CF0(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_004CF0:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004CF4u); rt.call(0x001E26u); // 0x004CF0: BSR
    ctx.pc = 0x004CF4u; m68k::step_one(ctx, bus, &rt); // op=0x46FC
    ctx.pc = 0x004CF8u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x004CFCu; m68k::step_one(ctx, bus, &rt); // op=0x0200
    ctx.pc = 0x004D00u; m68k::step_one(ctx, bus, &rt); // op=0x33C0
    ctx.pc = 0x004D06u; m68k::step_one(ctx, bus, &rt); // op=0x4DF9
    ctx.pc = 0x004D0Cu; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x004D10u; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004D18u); rt.call(0x0012C4u); // 0x004D14: BSR
    ctx.pc = 0x004D18u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x004D1C: MOVEQ
    ctx.pc = 0x004D1Eu; m68k::step_one(ctx, bus, &rt); // op=0x323C
L_004D22:;
    ctx.pc = 0x004D22u; m68k::step_one(ctx, bus, &rt); // op=0x22C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_004D22; } // 0x004D24: DBcc
    ctx.pc = 0x004D28u; m68k::step_one(ctx, bus, &rt); // op=0x23FC
    ctx.pc = 0x004D32u; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004D3Cu); rt.call(0x001438u); // 0x004D38: BSR
    ctx.pc = 0x004D3Cu; m68k::step_one(ctx, bus, &rt); // op=0x23FC
    ctx.pc = 0x004D46u; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004D50u); rt.call(0x001438u); // 0x004D4C: BSR
    ctx.pc = 0x004D50u; m68k::step_one(ctx, bus, &rt); // op=0x23FC
    ctx.pc = 0x004D5Au; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004D64u); rt.call(0x001438u); // 0x004D60: BSR
    ctx.d[1] = uint32_t(int32_t(10)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x004D64: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004D6Cu); rt.call(0x01D602u); // 0x004D66: JSR
    ctx.d[0] = uint32_t(int32_t(18)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x004D6C: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004D72u); rt.call(0x0020D0u); // 0x004D6E: BSR
    ctx.pc = 0x004D72u; m68k::step_one(ctx, bus, &rt); // op=0x103C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004D7Au); rt.call(0x00138Eu); // 0x004D76: BSR
    ctx.pc = 0x004D7Au; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x004D80u; m68k::step_one(ctx, bus, &rt); // op=0x42B8
    ctx.pc = 0x004D84u; m68k::step_one(ctx, bus, &rt); // op=0x21FC
    ctx.pc = 0x004D8Cu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x004D92u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x004D98u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x004D9Eu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x004DA4u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x004DAAu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x004DB0u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004DBCu); rt.call(0x00DAE8u); // 0x004DB6: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004DC2u); rt.call(0x00DE12u); // 0x004DBC: JSR
    ctx.pc = 0x004DC2u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x004DC6u; m68k::step_one(ctx, bus, &rt); // op=0x0000
    ctx.pc = 0x004DCAu; m68k::step_one(ctx, bus, &rt); // op=0x33C0
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004DD4u); rt.call(0x001D80u); // 0x004DD0: BSR
L_004DD4:;
    ctx.pc = 0x004DD4u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004DDEu); rt.call(0x002984u); // 0x004DDA: BSR
    ctx.pc = 0x004DDEu; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x4u)) goto L_004E02; // 0x004DE4: Bcc
    ctx.pc = 0x004DE6u; m68k::step_one(ctx, bus, &rt); // op=0x46FC
    ctx.pc = 0x004DEAu; m68k::step_one(ctx, bus, &rt); // op=0x3238
    ctx.pc = 0x004DEEu; m68k::step_one(ctx, bus, &rt); // op=0x82FC
    ctx.pc = 0x004DF2u; m68k::step_one(ctx, bus, &rt); // op=0x0281
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004DFEu); rt.call(0x01D602u); // 0x004DF8: JSR
    ctx.pc = 0x004DFEu; m68k::step_one(ctx, bus, &rt); // op=0x46FC
L_004E02:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004E08u); rt.call(0x00DAE8u); // 0x004E02: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x004E0Eu); rt.call(0x00DE12u); // 0x004E08: JSR
    ctx.pc = 0x004E0Eu; m68k::step_one(ctx, bus, &rt); // op=0x0C78
    if (m68k_cc(ctx, 0x4u)) goto L_004E2E; // 0x004E14: Bcc
    ctx.pc = 0x004E16u; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x4u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_004DD4; } // 0x004E1C: Bcc
    ctx.pc = 0x004E1Eu; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_004DD4; } // 0x004E22: Bcc
    ctx.pc = 0x004E26u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    // 0x004E2C: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_004E2E:;
    ctx.pc = 0x004E2Eu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x004E34u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x004E3A: MOVEQ
    ctx.pc = 0x004E3Cu; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x004E40u; m68k::step_one(ctx, bus, &rt); // op=0x21C0
    ctx.pc = 0x004E44u; m68k::step_one(ctx, bus, &rt); // op=0x21C0
    ctx.pc = 0x004E48u; m68k::step_one(ctx, bus, &rt); // op=0x11C0
    ctx.pc = 0x004E4Cu; m68k::step_one(ctx, bus, &rt); // op=0x5338
    // 0x004E50: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_0050F4(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_0050F4:;
    ctx.pc = 0x0050F4u; m68k::step_one(ctx, bus, &rt); // op=0x103C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0050FCu); rt.call(0x001394u); // 0x0050F8: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x005100u); rt.call(0x001E26u); // 0x0050FC: BSR
    ctx.pc = 0x005100u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x005104: MOVEQ
    ctx.pc = 0x005106u; m68k::step_one(ctx, bus, &rt); // op=0x323C
L_00510A:;
    ctx.pc = 0x00510Au; m68k::step_one(ctx, bus, &rt); // op=0x22C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00510A; } // 0x00510C: DBcc
    ctx.pc = 0x005110u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x005114: MOVEQ
    ctx.pc = 0x005116u; m68k::step_one(ctx, bus, &rt); // op=0x323C
L_00511A:;
    ctx.pc = 0x00511Au; m68k::step_one(ctx, bus, &rt); // op=0x22C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00511A; } // 0x00511C: DBcc
    ctx.pc = 0x005120u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x005124: MOVEQ
    ctx.pc = 0x005126u; m68k::step_one(ctx, bus, &rt); // op=0x323C
L_00512A:;
    ctx.pc = 0x00512Au; m68k::step_one(ctx, bus, &rt); // op=0x22C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00512A; } // 0x00512C: DBcc
    ctx.pc = 0x005130u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x005134: MOVEQ
    ctx.pc = 0x005136u; m68k::step_one(ctx, bus, &rt); // op=0x323C
L_00513A:;
    ctx.pc = 0x00513Au; m68k::step_one(ctx, bus, &rt); // op=0x22C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00513A; } // 0x00513C: DBcc
    ctx.pc = 0x005140u; m68k::step_one(ctx, bus, &rt); // op=0x46FC
    ctx.pc = 0x005144u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x005148u; m68k::step_one(ctx, bus, &rt); // op=0x0200
    ctx.pc = 0x00514Cu; m68k::step_one(ctx, bus, &rt); // op=0x33C0
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x005156u); rt.call(0x0012C4u); // 0x005152: BSR
    ctx.pc = 0x005156u; m68k::step_one(ctx, bus, &rt); // op=0x4DF9
    ctx.pc = 0x00515Cu; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x005160u; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x005164u; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x005168u; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x00516Cu; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x005170u; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x005174u; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x005178u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x00517Eu; m68k::step_one(ctx, bus, &rt); // op=0x3CB8
    ctx.pc = 0x005182u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x005188u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x00518Eu; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x7u)) goto L_00519C; // 0x005194: Bcc
    ctx.pc = 0x005196u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
L_00519C:;
    ctx.d[0] = uint32_t(int32_t(28)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x00519C: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0051A2u); rt.call(0x0016E4u); // 0x00519E: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0051A8u); rt.call(0x01D4ECu); // 0x0051A2: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0051ACu); rt.call(0x005F06u); // 0x0051A8: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0051B0u); rt.call(0x0062F8u); // 0x0051AC: BSR
    ctx.pc = 0x0051B0u; m68k::step_one(ctx, bus, &rt); // op=0x08F8
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0051BAu); rt.call(0x007422u); // 0x0051B6: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0051BEu); rt.call(0x0072DEu); // 0x0051BA: BSR
    ctx.pc = 0x0051BEu; m68k::step_one(ctx, bus, &rt); // op=0x21FC
    ctx.pc = 0x0051C6u; m68k::step_one(ctx, bus, &rt); // op=0x46FC
    ctx.pc = 0x0051CAu; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.pc = 0x0051D0u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0051D8u); rt.call(0x001894u); // 0x0051D4: BSR
    ctx.d[0] = uint32_t(int32_t(3)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0051D8: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0051DEu); rt.call(0x0020D0u); // 0x0051DA: BSR
    ctx.pc = 0x0051DEu; m68k::step_one(ctx, bus, &rt); // op=0x303C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0051E6u); rt.call(0x00138Eu); // 0x0051E2: BSR
    ctx.pc = 0x0051E6u; m68k::step_one(ctx, bus, &rt); // op=0x0838
    if (m68k_cc(ctx, 0x7u)) goto L_0051F4; // 0x0051EC: Bcc
    ctx.pc = 0x0051EEu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
L_0051F4:;
    ctx.pc = 0x0051F4u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x0051FAu; m68k::step_one(ctx, bus, &rt); // op=0x08F8
    ctx.pc = 0x005200u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x005206u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x00520Cu; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x005212u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00521Eu); rt.call(0x00E08Eu); // 0x005218: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x005224u); rt.call(0x00DAE8u); // 0x00521E: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00522Au); rt.call(0x00DE12u); // 0x005224: JSR
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x00522A: MOVEQ
    ctx.pc = 0x00522Cu; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x005230u; m68k::step_one(ctx, bus, &rt); // op=0x21C0
    ctx.pc = 0x005234u; m68k::step_one(ctx, bus, &rt); // op=0x11C0
    ctx.pc = 0x005238u; m68k::step_one(ctx, bus, &rt); // op=0x11C0
    ctx.pc = 0x00523Cu; m68k::step_one(ctx, bus, &rt); // op=0x11C0
    ctx.pc = 0x005240u; m68k::step_one(ctx, bus, &rt); // op=0x11C0
    ctx.pc = 0x005244u; m68k::step_one(ctx, bus, &rt); // op=0x11C0
    ctx.pc = 0x005248u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x00524Cu; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x005250u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x005258u); rt.call(0x004130u); // 0x005254: BSR
    ctx.pc = 0x005258u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x00525Eu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x005264u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x00526Au; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x005270u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00527Au); rt.call(0x002984u); // 0x005276: BSR
    ctx.pc = 0x00527Au; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x00527Eu; m68k::step_one(ctx, bus, &rt); // op=0x0000
    ctx.pc = 0x005282u; m68k::step_one(ctx, bus, &rt); // op=0x33C0
    ctx.pc = 0x005288u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x005292u); rt.call(0x001D80u); // 0x00528E: BSR
L_005292:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x005296u); rt.call(0x0013A0u); // 0x005292: BSR
    ctx.pc = 0x005296u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0052A0u); rt.call(0x002984u); // 0x00529C: BSR
    ctx.pc = 0x0052A0u; m68k::step_one(ctx, bus, &rt); // op=0x5278
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0052A8u); rt.call(0x00537Eu); // 0x0052A4: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0052AEu); rt.call(0x00DAE8u); // 0x0052A8: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0052B2u); rt.call(0x0062F8u); // 0x0052AE: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0052B8u); rt.call(0x00DE12u); // 0x0052B2: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0052BEu); rt.call(0x00E08Eu); // 0x0052B8: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0052C2u); rt.call(0x001934u); // 0x0052BE: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0052C6u); rt.call(0x004186u); // 0x0052C2: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0052CAu); rt.call(0x004216u); // 0x0052C6: BSR
    ctx.pc = 0x0052CAu; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x7u)) goto L_0052E8; // 0x0052D0: Bcc
    ctx.pc = 0x0052D2u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x0052D8u; m68k::step_one(ctx, bus, &rt); // op=0x103C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0052E0u); rt.call(0x001394u); // 0x0052DC: BSR
    ctx.pc = 0x0052E0u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    // 0x0052E6: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_0052E8:;
    ctx.pc = 0x0052E8u; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x7u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_005292; } // 0x0052EC: Bcc
    ctx.pc = 0x0052F0u; m68k::step_one(ctx, bus, &rt); // op=0x4278
    ctx.pc = 0x0052F4u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x0052FAu; m68k::step_one(ctx, bus, &rt); // op=0x4278
L_0052FE:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x005302u); rt.call(0x0013A0u); // 0x0052FE: BSR
    ctx.pc = 0x005302u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00530Cu); rt.call(0x002984u); // 0x005308: BSR
    ctx.pc = 0x00530Cu; m68k::step_one(ctx, bus, &rt); // op=0x5278
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x005314u); rt.call(0x00537Eu); // 0x005310: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00531Au); rt.call(0x00DAE8u); // 0x005314: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00531Eu); rt.call(0x0062F8u); // 0x00531A: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x005324u); rt.call(0x00DE12u); // 0x00531E: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00532Au); rt.call(0x00E08Eu); // 0x005324: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00532Eu); rt.call(0x004186u); // 0x00532A: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x005332u); rt.call(0x004216u); // 0x00532E: BSR
    ctx.pc = 0x005332u; m68k::step_one(ctx, bus, &rt); // op=0x5378
    if (m68k_cc(ctx, 0xAu)) goto L_005342; // 0x005336: Bcc
    ctx.pc = 0x005338u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x005342u); rt.call(0x001F70u); // 0x00533E: BSR
L_005342:;
    ctx.pc = 0x005342u; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x7u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_0052FE; } // 0x005346: Bcc
    ctx.pc = 0x00534Au; m68k::step_one(ctx, bus, &rt); // op=0x4278
    ctx.pc = 0x00534Eu; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x005354u; m68k::step_one(ctx, bus, &rt); // op=0x4BF9
    ctx.pc = 0x00535Au; m68k::step_one(ctx, bus, &rt); // op=0x4DF9
    ctx.pc = 0x005360u; m68k::step_one(ctx, bus, &rt); // op=0x47F8
    ctx.pc = 0x005364u; m68k::step_one(ctx, bus, &rt); // op=0x49F8
    ctx.pc = 0x005368u; m68k::step_one(ctx, bus, &rt); // op=0x343C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x005370u); rt.call(0x00732Au); // 0x00536C: BSR
    ctx.d[0] = uint32_t(int32_t(19)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x005370: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x005376u); rt.call(0x0020D0u); // 0x005372: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00537Au); rt.call(0x001EA4u); // 0x005376: BSR
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_005292; // 0x00537A: BRA
}

void sub_00537E(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_00537E:;
    ctx.pc = 0x00537Eu; m68k::step_one(ctx, bus, &rt); // op=0x1038
    if (m68k_cc(ctx, 0x6u)) goto L_00539E; // 0x005382: Bcc
    ctx.pc = 0x005384u; m68k::step_one(ctx, bus, &rt); // op=0x0C78
    if (m68k_cc(ctx, 0x4u)) goto L_0053EE; // 0x00538A: Bcc
    ctx.pc = 0x00538Cu; m68k::step_one(ctx, bus, &rt); // op=0x5438
    ctx.pc = 0x005390u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x005396u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    // 0x00539C: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_00539E:;
    ctx.pc = 0x00539Eu; m68k::step_one(ctx, bus, &rt); // op=0x5500
    if (m68k_cc(ctx, 0x6u)) goto L_0053D6; // 0x0053A0: Bcc
    ctx.pc = 0x0053A2u; m68k::step_one(ctx, bus, &rt); // op=0x0C78
    if (m68k_cc(ctx, 0x5u)) goto L_0053EE; // 0x0053A8: Bcc
    ctx.pc = 0x0053AAu; m68k::step_one(ctx, bus, &rt); // op=0x5438
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0053AE: MOVEQ
    ctx.pc = 0x0053B0u; m68k::step_one(ctx, bus, &rt); // op=0x11C0
    ctx.pc = 0x0053B4u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x0053B8u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x0053BCu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x0053C2u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x0053C8u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x0053CEu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    // 0x0053D4: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_0053D6:;
    ctx.pc = 0x0053D6u; m68k::step_one(ctx, bus, &rt); // op=0x5500
    if (m68k_cc(ctx, 0x6u)) goto L_0053EE; // 0x0053D8: Bcc
    ctx.pc = 0x0053DAu; m68k::step_one(ctx, bus, &rt); // op=0x5438
    ctx.pc = 0x0053DEu; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x0053E4u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x0053EAu; m68k::step_one(ctx, bus, &rt); // op=0x4278
L_0053EE:;
    // 0x0053EE: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_00580C(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_00580C:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x005810u); rt.call(0x0015D6u); // 0x00580C: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x005814u); rt.call(0x001E26u); // 0x005810: BSR
    ctx.pc = 0x005814u; m68k::step_one(ctx, bus, &rt); // op=0x4DF9
    ctx.pc = 0x00581Au; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x00581Eu; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x005822u; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x005826u; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x00582Au; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x00582Eu; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x005832u; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x005836u; m68k::step_one(ctx, bus, &rt); // op=0x4238
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00583Eu); rt.call(0x0012C4u); // 0x00583A: BSR
    ctx.pc = 0x00583Eu; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x005842: MOVEQ
    ctx.pc = 0x005844u; m68k::step_one(ctx, bus, &rt); // op=0x323C
L_005848:;
    ctx.pc = 0x005848u; m68k::step_one(ctx, bus, &rt); // op=0x22C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_005848; } // 0x00584A: DBcc
    ctx.pc = 0x00584Eu; m68k::step_one(ctx, bus, &rt); // op=0x23FC
    ctx.pc = 0x005858u; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x005862u); rt.call(0x001438u); // 0x00585E: BSR
    ctx.pc = 0x005862u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x005866: MOVEQ
    ctx.pc = 0x005868u; m68k::step_one(ctx, bus, &rt); // op=0x323C
L_00586C:;
    ctx.pc = 0x00586Cu; m68k::step_one(ctx, bus, &rt); // op=0x22C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00586C; } // 0x00586E: DBcc
    ctx.d[0] = uint32_t(int32_t(3)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x005872: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x005878u); rt.call(0x0020D0u); // 0x005874: BSR
    ctx.pc = 0x005878u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x005884u); rt.call(0x00DAE8u); // 0x00587E: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00588Au); rt.call(0x00DE12u); // 0x005884: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00588Eu); rt.call(0x0058E0u); // 0x00588A: BSR
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x00588E: MOVEQ
    ctx.pc = 0x005890u; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x005894u; m68k::step_one(ctx, bus, &rt); // op=0xE948
    ctx.pc = 0x005896u; m68k::step_one(ctx, bus, &rt); // op=0x45F9
    ctx.pc = 0x00589Cu; m68k::step_one(ctx, bus, &rt); // op=0x45F2
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0058A0: MOVEQ
    ctx.pc = 0x0058A2u; m68k::step_one(ctx, bus, &rt); // op=0x1012
    if (m68k_cc(ctx, 0x7u)) goto L_0058AA; // 0x0058A4: Bcc
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0058AAu); rt.call(0x001578u); // 0x0058A6: BSR
L_0058AA:;
    ctx.d[0] = uint32_t(int32_t(1)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0058AA: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0058B0u); rt.call(0x001578u); // 0x0058AC: BSR
    ctx.pc = 0x0058B0u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0058BAu); rt.call(0x001D80u); // 0x0058B6: BSR
L_0058BA:;
    ctx.pc = 0x0058BAu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0058C4u); rt.call(0x002984u); // 0x0058C0: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0058C8u); rt.call(0x0015E4u); // 0x0058C4: BSR
    ctx.pc = 0x0058C8u; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_0058BA; } // 0x0058CC: Bcc
    ctx.pc = 0x0058CEu; m68k::step_one(ctx, bus, &rt); // op=0x4AB8
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_0058BA; } // 0x0058D2: Bcc
    ctx.pc = 0x0058D4u; m68k::step_one(ctx, bus, &rt); // op=0x0C78
    if (m68k_cc(ctx, 0x7u)) goto L_005974; // 0x0058DA: Bcc
    // 0x0058DE: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_005974:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x005978u); rt.call(0x0015D6u); // 0x005974: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00597Cu); rt.call(0x001E26u); // 0x005978: BSR
    ctx.pc = 0x00597Cu; m68k::step_one(ctx, bus, &rt); // op=0x4DF9
    ctx.pc = 0x005982u; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x005986u; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x00598Au; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x00598Eu; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x005992u; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x005996u; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x00599Au; m68k::step_one(ctx, bus, &rt); // op=0x3CBC
    ctx.pc = 0x00599Eu; m68k::step_one(ctx, bus, &rt); // op=0x4238
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0059A6u); rt.call(0x0012C4u); // 0x0059A2: BSR
    ctx.pc = 0x0059A6u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0059AA: MOVEQ
    ctx.pc = 0x0059ACu; m68k::step_one(ctx, bus, &rt); // op=0x323C
L_0059B0:;
    ctx.pc = 0x0059B0u; m68k::step_one(ctx, bus, &rt); // op=0x22C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_0059B0; } // 0x0059B2: DBcc
    ctx.d[0] = uint32_t(int32_t(29)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0059B6: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0059BCu); rt.call(0x0016E4u); // 0x0059B8: BSR
    ctx.pc = 0x0059BCu; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0059C0: MOVEQ
    ctx.pc = 0x0059C2u; m68k::step_one(ctx, bus, &rt); // op=0x323C
L_0059C6:;
    ctx.pc = 0x0059C6u; m68k::step_one(ctx, bus, &rt); // op=0x22C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_0059C6; } // 0x0059C8: DBcc
    ctx.d[0] = uint32_t(int32_t(19)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0059CC: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0059D2u); rt.call(0x0020D0u); // 0x0059CE: BSR
    ctx.pc = 0x0059D2u; m68k::step_one(ctx, bus, &rt); // op=0x4278
    ctx.pc = 0x0059D6u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0059E2u); rt.call(0x00DAE8u); // 0x0059DC: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0059E8u); rt.call(0x00DE12u); // 0x0059E2: JSR
    ctx.pc = 0x0059E8u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0059F2u); rt.call(0x001D80u); // 0x0059EE: BSR
L_0059F2:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0059F6u); rt.call(0x0013A0u); // 0x0059F2: BSR
    ctx.pc = 0x0059F6u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x005A00u); rt.call(0x002984u); // 0x0059FC: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x005A06u); rt.call(0x00DAE8u); // 0x005A00: JSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x005A0Cu); rt.call(0x00DE12u); // 0x005A06: JSR
    ctx.pc = 0x005A0Cu; m68k::step_one(ctx, bus, &rt); // op=0x0238
    if (m68k_cc(ctx, 0x6u)) goto L_005A22; // 0x005A12: Bcc
    ctx.pc = 0x005A14u; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x7u)) goto L_005A22; // 0x005A18: Bcc
    ctx.pc = 0x005A1Au; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x7u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_0059F2; } // 0x005A20: Bcc
L_005A22:;
    ctx.pc = 0x005A22u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    // 0x005A28: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_0058E0(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_0058E0:;
    ctx.pc = 0x0058E0u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x0058E4u; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.pc = 0x0058E8u; m68k::step_one(ctx, bus, &rt); // op=0xD040
    ctx.pc = 0x0058EAu; m68k::step_one(ctx, bus, &rt); // op=0x303B
    ctx.pc = 0x0058EEu; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x0058F2u; m68k::step_one(ctx, bus, &rt); // op=0x5278
    ctx.pc = 0x0058F6u; m68k::step_one(ctx, bus, &rt); // op=0x0C78
    if (m68k_cc(ctx, 0x4u)) goto L_00593E; // 0x0058FC: Bcc
    ctx.pc = 0x0058FEu; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x005904u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x00590Au; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x005910: MOVEQ
    ctx.pc = 0x005912u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x005916u; m68k::step_one(ctx, bus, &rt); // op=0x21C0
    ctx.pc = 0x00591Au; m68k::step_one(ctx, bus, &rt); // op=0x21C0
    ctx.pc = 0x00591Eu; m68k::step_one(ctx, bus, &rt); // op=0x11C0
    ctx.pc = 0x005922u; m68k::step_one(ctx, bus, &rt); // op=0x0C78
    if (m68k_cc(ctx, 0x6u)) goto L_00593E; // 0x005928: Bcc
    ctx.pc = 0x00592Au; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x005930u; m68k::step_one(ctx, bus, &rt); // op=0x45F8
    ctx.pc = 0x005934u; m68k::step_one(ctx, bus, &rt); // op=0x303C
L_005938:;
    ctx.pc = 0x005938u; m68k::step_one(ctx, bus, &rt); // op=0x24D9
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[0] & 0xFFFFu) - 1u; ctx.d[0] = (ctx.d[0] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_005938; } // 0x00593A: DBcc
L_00593E:;
    // 0x00593E: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_005F06(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_005F06:;
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x005F06: MOVEQ
    ctx.pc = 0x005F08u; m68k::step_one(ctx, bus, &rt); // op=0x11C0
    ctx.pc = 0x005F0Cu; m68k::step_one(ctx, bus, &rt); // op=0x11C0
    ctx.pc = 0x005F10u; m68k::step_one(ctx, bus, &rt); // op=0x11C0
    ctx.pc = 0x005F14u; m68k::step_one(ctx, bus, &rt); // op=0x11C0
    ctx.pc = 0x005F18u; m68k::step_one(ctx, bus, &rt); // op=0x11C0
    ctx.pc = 0x005F1Cu; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x005F20u; m68k::step_one(ctx, bus, &rt); // op=0xED08
    ctx.pc = 0x005F22u; m68k::step_one(ctx, bus, &rt); // op=0xE848
    ctx.pc = 0x005F24u; m68k::step_one(ctx, bus, &rt); // op=0x3200
    ctx.pc = 0x005F26u; m68k::step_one(ctx, bus, &rt); // op=0xD040
    ctx.pc = 0x005F28u; m68k::step_one(ctx, bus, &rt); // op=0xD041
    ctx.pc = 0x005F2Au; m68k::step_one(ctx, bus, &rt); // op=0x41FB
    ctx.pc = 0x005F2Eu; m68k::step_one(ctx, bus, &rt); // op=0x3018
    ctx.pc = 0x005F30u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x005F34u; m68k::step_one(ctx, bus, &rt); // op=0x2018
    ctx.pc = 0x005F36u; m68k::step_one(ctx, bus, &rt); // op=0x21C0
    ctx.pc = 0x005F3Au; m68k::step_one(ctx, bus, &rt); // op=0x21C0
    ctx.pc = 0x005F3Eu; m68k::step_one(ctx, bus, &rt); // op=0x2018
    ctx.pc = 0x005F40u; m68k::step_one(ctx, bus, &rt); // op=0x21C0
    ctx.pc = 0x005F44u; m68k::step_one(ctx, bus, &rt); // op=0x21C0
    ctx.pc = 0x005F48u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x005F4Cu; m68k::step_one(ctx, bus, &rt); // op=0x0640
    ctx.pc = 0x005F50u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x005F54u; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x005F5Au; m68k::step_one(ctx, bus, &rt); // op=0x3018
    ctx.pc = 0x005F5Cu; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    goto L_0060D4; // 0x005F60: BRA
L_0060D4:;
    ctx.pc = 0x0060D4u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x7u)) goto L_0060EA; // 0x0060D8: Bcc
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0060E0u); rt.call(0x017CD2u); // 0x0060DA: JSR
    ctx.pc = 0x0060E0u; m68k::step_one(ctx, bus, &rt); // op=0x3238
    ctx.pc = 0x0060E4u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    goto L_006118; // 0x0060E8: BRA
L_0060EA:;
    ctx.pc = 0x0060EAu; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x0060EEu; m68k::step_one(ctx, bus, &rt); // op=0xED08
    ctx.pc = 0x0060F0u; m68k::step_one(ctx, bus, &rt); // op=0xE848
    ctx.pc = 0x0060F2u; m68k::step_one(ctx, bus, &rt); // op=0x43FB
    ctx.pc = 0x0060F6u; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0xAu)) goto L_006108; // 0x0060FA: Bcc
    ctx.pc = 0x0060FCu; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x006100u; m68k::step_one(ctx, bus, &rt); // op=0x5340
    ctx.pc = 0x006102u; m68k::step_one(ctx, bus, &rt); // op=0xE548
    ctx.pc = 0x006104u; m68k::step_one(ctx, bus, &rt); // op=0x43FB
L_006108:;
    ctx.d[1] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x006108: MOVEQ
    ctx.pc = 0x00610Au; m68k::step_one(ctx, bus, &rt); // op=0x3219
    ctx.pc = 0x00610Cu; m68k::step_one(ctx, bus, &rt); // op=0x31C1
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x006110: MOVEQ
    ctx.pc = 0x006112u; m68k::step_one(ctx, bus, &rt); // op=0x3011
    ctx.pc = 0x006114u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
L_006118:;
    ctx.pc = 0x006118u; m68k::step_one(ctx, bus, &rt); // op=0x0441
    if (m68k_cc(ctx, 0x4u)) goto L_006120; // 0x00611C: Bcc
    ctx.d[1] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x00611E: MOVEQ
L_006120:;
    ctx.pc = 0x006120u; m68k::step_one(ctx, bus, &rt); // op=0x3438
    ctx.pc = 0x006124u; m68k::step_one(ctx, bus, &rt); // op=0xB242
    if (m68k_cc(ctx, 0x5u)) goto L_00612A; // 0x006126: Bcc
    ctx.pc = 0x006128u; m68k::step_one(ctx, bus, &rt); // op=0x3202
L_00612A:;
    ctx.pc = 0x00612Au; m68k::step_one(ctx, bus, &rt); // op=0x31C1
    ctx.pc = 0x00612Eu; m68k::step_one(ctx, bus, &rt); // op=0x0440
    if (m68k_cc(ctx, 0x4u)) goto L_006136; // 0x006132: Bcc
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x006134: MOVEQ
L_006136:;
    ctx.pc = 0x006136u; m68k::step_one(ctx, bus, &rt); // op=0xB078
    if (m68k_cc(ctx, 0xDu)) goto L_006140; // 0x00613A: Bcc
    ctx.pc = 0x00613Cu; m68k::step_one(ctx, bus, &rt); // op=0x3038
L_006140:;
    ctx.pc = 0x006140u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006148u); rt.call(0x006234u); // 0x006144: BSR
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x006148: MOVEQ
    ctx.pc = 0x00614Au; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x00614Eu; m68k::step_one(ctx, bus, &rt); // op=0xE508
    ctx.pc = 0x006150u; m68k::step_one(ctx, bus, &rt); // op=0x21FB
    goto L_0061E6; // 0x006156: BRA
L_0061E6:;
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0061E6: MOVEQ
    ctx.pc = 0x0061E8u; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x0061ECu; m68k::step_one(ctx, bus, &rt); // op=0xE748
    ctx.pc = 0x0061EEu; m68k::step_one(ctx, bus, &rt); // op=0x43FB
    ctx.pc = 0x0061F2u; m68k::step_one(ctx, bus, &rt); // op=0x45F8
    ctx.pc = 0x0061F6u; m68k::step_one(ctx, bus, &rt); // op=0x24D9
    ctx.pc = 0x0061F8u; m68k::step_one(ctx, bus, &rt); // op=0x24D9
    // 0x0061FA: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_006234(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_006234:;
    ctx.pc = 0x006234u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x6u)) goto L_00624E; // 0x006238: Bcc
    ctx.pc = 0x00623Au; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x00623Eu; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x006242u; m68k::step_one(ctx, bus, &rt); // op=0x31C1
    ctx.pc = 0x006246u; m68k::step_one(ctx, bus, &rt); // op=0x31C1
    ctx.pc = 0x00624Au; m68k::step_one(ctx, bus, &rt); // op=0x31C1
L_00624E:;
    ctx.d[2] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x00624E: MOVEQ
    ctx.pc = 0x006250u; m68k::step_one(ctx, bus, &rt); // op=0x1438
    ctx.pc = 0x006254u; m68k::step_one(ctx, bus, &rt); // op=0xD442
    ctx.pc = 0x006256u; m68k::step_one(ctx, bus, &rt); // op=0x343B
    ctx.pc = 0x00625Au; m68k::step_one(ctx, bus, &rt); rt.call(ctx.pc); return; // 0x00625A: jump table
}

void sub_00625E(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_00625E:;
    ctx.pc = 0x00625Eu; m68k::step_one(ctx, bus, &rt); // op=0x000E
    ctx.pc = 0x006262u; m68k::step_one(ctx, bus, &rt); // op=0x0032
    ctx.pc = 0x006268u; m68k::step_one(ctx, bus, &rt); // op=0x005A
    ctx.pc = 0x00626Cu; m68k::step_one(ctx, bus, &rt); // op=0x42B8
    ctx.pc = 0x006270u; m68k::step_one(ctx, bus, &rt); // op=0x42B8
    ctx.pc = 0x006274u; m68k::step_one(ctx, bus, &rt); // op=0x42B8
    ctx.pc = 0x006278u; m68k::step_one(ctx, bus, &rt); // op=0x42B8
    ctx.pc = 0x00627Cu; m68k::step_one(ctx, bus, &rt); // op=0x45F8
    ctx.pc = 0x006280u; m68k::step_one(ctx, bus, &rt); // op=0x429A
    ctx.pc = 0x006282u; m68k::step_one(ctx, bus, &rt); // op=0x429A
    ctx.pc = 0x006284u; m68k::step_one(ctx, bus, &rt); // op=0x429A
    // 0x006286: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_0062F8(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_0062F8:;
    ctx.pc = 0x0062F8u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x7u)) goto L_006300; // 0x0062FC: Bcc
    // 0x0062FE: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_006300:;
    ctx.pc = 0x006300u; m68k::step_one(ctx, bus, &rt); // op=0x41F8
    ctx.pc = 0x006304u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.pc = 0x006308u; m68k::step_one(ctx, bus, &rt); // op=0x4269
    ctx.pc = 0x00630Cu; m68k::step_one(ctx, bus, &rt); // op=0x4269
    ctx.pc = 0x006310u; m68k::step_one(ctx, bus, &rt); // op=0x4269
    ctx.pc = 0x006314u; m68k::step_one(ctx, bus, &rt); // op=0x4269
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00631Cu); rt.call(0x006984u); // 0x006318: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006320u); rt.call(0x006A72u); // 0x00631C: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006324u); rt.call(0x0074E8u); // 0x006320: BSR
    ctx.pc = 0x006324u; m68k::step_one(ctx, bus, &rt); // op=0x31F8
    ctx.pc = 0x00632Au; m68k::step_one(ctx, bus, &rt); // op=0x31F8
    ctx.pc = 0x006330u; m68k::step_one(ctx, bus, &rt); // op=0x31F8
    ctx.pc = 0x006336u; m68k::step_one(ctx, bus, &rt); // op=0x31F8
    ctx.pc = 0x00633Cu; m68k::step_one(ctx, bus, &rt); // op=0x31F8
    ctx.pc = 0x006342u; m68k::step_one(ctx, bus, &rt); // op=0x31F8
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x006348: MOVEQ
    ctx.pc = 0x00634Au; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x00634Eu; m68k::step_one(ctx, bus, &rt); // op=0xD040
    ctx.pc = 0x006350u; m68k::step_one(ctx, bus, &rt); // op=0x303B
    ctx.pc = 0x006354u; m68k::step_one(ctx, bus, &rt); rt.call(ctx.pc); return; // 0x006354: jump table
}

void sub_006358(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_006358:;
    ctx.pc = 0x006358u; m68k::step_one(ctx, bus, &rt); // op=0x000E
    ctx.pc = 0x00635Cu; m68k::step_one(ctx, bus, &rt); // op=0x029A
    ctx.pc = 0x006362u; m68k::step_one(ctx, bus, &rt); // op=0x050E
    ctx.pc = 0x006364u; m68k::step_one(ctx, bus, &rt); // op=0x000E
    ctx.pc = 0x006368u; m68k::step_one(ctx, bus, &rt); // op=0xF73A
    ctx.pc = 0x00636Au; m68k::step_one(ctx, bus, &rt); // op=0x48C4
    ctx.pc = 0x00636Cu; m68k::step_one(ctx, bus, &rt); // op=0xEB84
    ctx.pc = 0x00636Eu; m68k::step_one(ctx, bus, &rt); // op=0x2204
    ctx.pc = 0x006370u; m68k::step_one(ctx, bus, &rt); // op=0xE384
    ctx.pc = 0x006372u; m68k::step_one(ctx, bus, &rt); // op=0xD881
    ctx.d[6] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x006374: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00637Au); rt.call(0x006CFCu); // 0x006376: BSR
    ctx.pc = 0x00637Au; m68k::step_one(ctx, bus, &rt); // op=0x3838
    ctx.pc = 0x00637Eu; m68k::step_one(ctx, bus, &rt); // op=0x48C4
    ctx.pc = 0x006380u; m68k::step_one(ctx, bus, &rt); // op=0xEF84
    ctx.d[6] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x006382: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006388u); rt.call(0x006CC8u); // 0x006384: BSR
    ctx.pc = 0x006388u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.pc = 0x00638Cu; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x006390u; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.pc = 0x006394u; m68k::step_one(ctx, bus, &rt); // op=0xEA48
    ctx.pc = 0x006396u; m68k::step_one(ctx, bus, &rt); // op=0x4440
    ctx.pc = 0x006398u; m68k::step_one(ctx, bus, &rt); // op=0x0640
    if (m68k_cc(ctx, 0xAu)) goto L_0063A0; // 0x00639C: Bcc
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x00639E: MOVEQ
L_0063A0:;
    ctx.pc = 0x0063A0u; m68k::step_one(ctx, bus, &rt); // op=0x3800
    ctx.pc = 0x0063A2u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x0063A6u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x0063AAu; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x6u)) goto L_0063B4; // 0x0063B0: Bcc
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0063B2: MOVEQ
L_0063B4:;
    ctx.pc = 0x0063B4u; m68k::step_one(ctx, bus, &rt); // op=0x4440
    ctx.pc = 0x0063B6u; m68k::step_one(ctx, bus, &rt); // op=0x4840
    ctx.pc = 0x0063B8u; m68k::step_one(ctx, bus, &rt); // op=0x45F8
    ctx.pc = 0x0063BCu; m68k::step_one(ctx, bus, &rt); // op=0x069A
    ctx.pc = 0x0063C2u; m68k::step_one(ctx, bus, &rt); // op=0x069A
    ctx.pc = 0x0063C8u; m68k::step_one(ctx, bus, &rt); // op=0x069A
    ctx.pc = 0x0063CEu; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x0063D2u; m68k::step_one(ctx, bus, &rt); // op=0xD078
    ctx.pc = 0x0063D6u; m68k::step_one(ctx, bus, &rt); // op=0x4440
    ctx.pc = 0x0063D8u; m68k::step_one(ctx, bus, &rt); // op=0x323C
    ctx.pc = 0x0063DCu; m68k::step_one(ctx, bus, &rt); // op=0x9244
    if (m68k_cc(ctx, 0x5u)) goto L_0063E6; // 0x0063DE: Bcc
L_0063E0:;
    ctx.pc = 0x0063E0u; m68k::step_one(ctx, bus, &rt); // op=0x22C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_0063E0; } // 0x0063E2: DBcc
L_0063E6:;
    ctx.pc = 0x0063E6u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x0063EAu; m68k::step_one(ctx, bus, &rt); // op=0xD078
    ctx.pc = 0x0063EEu; m68k::step_one(ctx, bus, &rt); // op=0x4440
    ctx.pc = 0x0063F0u; m68k::step_one(ctx, bus, &rt); // op=0x323C
L_0063F4:;
    ctx.pc = 0x0063F4u; m68k::step_one(ctx, bus, &rt); // op=0x22C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_0063F4; } // 0x0063F6: DBcc
    ctx.pc = 0x0063FAu; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x0063FEu; m68k::step_one(ctx, bus, &rt); // op=0xD078
    ctx.pc = 0x006402u; m68k::step_one(ctx, bus, &rt); // op=0x4440
    ctx.pc = 0x006404u; m68k::step_one(ctx, bus, &rt); // op=0x323C
L_006408:;
    ctx.pc = 0x006408u; m68k::step_one(ctx, bus, &rt); // op=0x22C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_006408; } // 0x00640A: DBcc
    ctx.pc = 0x00640Eu; m68k::step_one(ctx, bus, &rt); // op=0x323C
    ctx.pc = 0x006412u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x006416u; m68k::step_one(ctx, bus, &rt); // op=0x4440
L_006418:;
    ctx.pc = 0x006418u; m68k::step_one(ctx, bus, &rt); // op=0x22C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_006418; } // 0x00641A: DBcc
    ctx.pc = 0x00641Eu; m68k::step_one(ctx, bus, &rt); // op=0x323C
    ctx.pc = 0x006422u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x006426u; m68k::step_one(ctx, bus, &rt); // op=0x4440
L_006428:;
    ctx.pc = 0x006428u; m68k::step_one(ctx, bus, &rt); // op=0x22C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_006428; } // 0x00642A: DBcc
    ctx.pc = 0x00642Eu; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x006432u; m68k::step_one(ctx, bus, &rt); // op=0x3438
    ctx.pc = 0x006436u; m68k::step_one(ctx, bus, &rt); // op=0x9440
    ctx.pc = 0x006438u; m68k::step_one(ctx, bus, &rt); // op=0x48C2
    ctx.pc = 0x00643Au; m68k::step_one(ctx, bus, &rt); // op=0xE182
    ctx.pc = 0x00643Cu; m68k::step_one(ctx, bus, &rt); // op=0x85FC
    ctx.pc = 0x006440u; m68k::step_one(ctx, bus, &rt); // op=0x48C2
    ctx.pc = 0x006442u; m68k::step_one(ctx, bus, &rt); // op=0xE182
    ctx.d[3] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[3], 32); ctx.sr &= ~0x03u; // 0x006444: MOVEQ
    ctx.pc = 0x006446u; m68k::step_one(ctx, bus, &rt); // op=0x3600
    ctx.pc = 0x006448u; m68k::step_one(ctx, bus, &rt); // op=0x323C
    ctx.pc = 0x00644Cu; m68k::step_one(ctx, bus, &rt); // op=0xD244
L_00644E:;
    ctx.pc = 0x00644Eu; m68k::step_one(ctx, bus, &rt); // op=0x3003
    ctx.pc = 0x006450u; m68k::step_one(ctx, bus, &rt); // op=0x4440
    ctx.pc = 0x006452u; m68k::step_one(ctx, bus, &rt); // op=0x22C0
    ctx.pc = 0x006454u; m68k::step_one(ctx, bus, &rt); // op=0x4843
    ctx.pc = 0x006456u; m68k::step_one(ctx, bus, &rt); // op=0xD682
    ctx.pc = 0x006458u; m68k::step_one(ctx, bus, &rt); // op=0x4843
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00644E; } // 0x00645A: DBcc
    // 0x00645E: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_006984(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_006984:;
    ctx.pc = 0x006984u; m68k::step_one(ctx, bus, &rt); // op=0x3811
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006988u); rt.call(0x0069B2u); // 0x006986: BSR
    ctx.pc = 0x006988u; m68k::step_one(ctx, bus, &rt); // op=0x3011
    ctx.pc = 0x00698Au; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.pc = 0x00698Eu; m68k::step_one(ctx, bus, &rt); // op=0x1229
    ctx.pc = 0x006992u; m68k::step_one(ctx, bus, &rt); // op=0xB300
    if (m68k_cc(ctx, 0x6u)) goto L_0069B0; // 0x006994: Bcc
    ctx.pc = 0x006996u; m68k::step_one(ctx, bus, &rt); // op=0x0A29
    ctx.pc = 0x00699Cu; m68k::step_one(ctx, bus, &rt); // op=0x3011
    ctx.pc = 0x00699Eu; m68k::step_one(ctx, bus, &rt); // op=0x9044
    if (m68k_cc(ctx, 0xAu)) goto L_0069AA; // 0x0069A0: Bcc
    ctx.pc = 0x0069A2u; m68k::step_one(ctx, bus, &rt); // op=0x08E9
    // 0x0069A8: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_0069AA:;
    ctx.pc = 0x0069AAu; m68k::step_one(ctx, bus, &rt); // op=0x08E9
L_0069B0:;
    // 0x0069B0: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_0069B2(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
    goto L_0069B2;
L_0069B0:;
    // 0x0069B0: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_0069B2:;
    ctx.pc = 0x0069B2u; m68k::step_one(ctx, bus, &rt); // op=0x3028
    ctx.pc = 0x0069B6u; m68k::step_one(ctx, bus, &rt); // op=0x0828
    if (m68k_cc(ctx, 0x6u)) goto L_0069E4; // 0x0069BC: Bcc
    ctx.pc = 0x0069BEu; m68k::step_one(ctx, bus, &rt); // op=0x3228
    ctx.pc = 0x0069C2u; m68k::step_one(ctx, bus, &rt); // op=0xD268
    ctx.pc = 0x0069C6u; m68k::step_one(ctx, bus, &rt); // op=0x0C41
    if (m68k_cc(ctx, 0xFu)) goto L_0069D6; // 0x0069CA: Bcc
    ctx.pc = 0x0069CCu; m68k::step_one(ctx, bus, &rt); // op=0x0441
    ctx.pc = 0x0069D0u; m68k::step_one(ctx, bus, &rt); // op=0xE841
    ctx.pc = 0x0069D2u; m68k::step_one(ctx, bus, &rt); // op=0xD041
    goto L_0069E4; // 0x0069D4: BRA
L_0069D6:;
    ctx.pc = 0x0069D6u; m68k::step_one(ctx, bus, &rt); // op=0x0C41
    if (m68k_cc(ctx, 0xCu)) goto L_0069E4; // 0x0069DA: Bcc
    ctx.pc = 0x0069DCu; m68k::step_one(ctx, bus, &rt); // op=0x0641
    ctx.pc = 0x0069E0u; m68k::step_one(ctx, bus, &rt); // op=0xE841
    ctx.pc = 0x0069E2u; m68k::step_one(ctx, bus, &rt); // op=0xD041
L_0069E4:;
    ctx.pc = 0x0069E4u; m68k::step_one(ctx, bus, &rt); // op=0x9078
    ctx.pc = 0x0069E8u; m68k::step_one(ctx, bus, &rt); // op=0x0440
    if (m68k_cc(ctx, 0xDu)) goto L_006A3A; // 0x0069EC: Bcc
    ctx.pc = 0x0069EEu; m68k::step_one(ctx, bus, &rt); // op=0x0440
    if (m68k_cc(ctx, 0xCu)) goto L_0069FA; // 0x0069F2: Bcc
    ctx.pc = 0x0069F4u; m68k::step_one(ctx, bus, &rt); // op=0x4278
    // 0x0069F8: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_0069FA:;
    ctx.pc = 0x0069FAu; m68k::step_one(ctx, bus, &rt); // op=0x4A68
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_0069B0; } // 0x0069FE: Bcc
    ctx.pc = 0x006A02u; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0xDu)) goto L_006A0A; // 0x006A06: Bcc
    ctx.pc = 0x006A08u; m68k::step_one(ctx, bus, &rt); // op=0xE448
L_006A0A:;
    ctx.pc = 0x006A0Au; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0x5u)) goto L_006A20; // 0x006A0E: Bcc
    ctx.pc = 0x006A10u; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0xFu)) goto L_006A1C; // 0x006A14: Bcc
    ctx.pc = 0x006A16u; m68k::step_one(ctx, bus, &rt); // op=0x0440
    goto L_006A20; // 0x006A1A: BRA
L_006A1C:;
    ctx.pc = 0x006A1Cu; m68k::step_one(ctx, bus, &rt); // op=0x303C
L_006A20:;
    ctx.pc = 0x006A20u; m68k::step_one(ctx, bus, &rt); // op=0xD051
    ctx.pc = 0x006A22u; m68k::step_one(ctx, bus, &rt); // op=0xB069
    if (m68k_cc(ctx, 0xDu)) goto L_006A2C; // 0x006A26: Bcc
    ctx.pc = 0x006A28u; m68k::step_one(ctx, bus, &rt); // op=0x3029
L_006A2C:;
    ctx.pc = 0x006A2Cu; m68k::step_one(ctx, bus, &rt); // op=0x3200
    ctx.pc = 0x006A2Eu; m68k::step_one(ctx, bus, &rt); // op=0x9251
    ctx.pc = 0x006A30u; m68k::step_one(ctx, bus, &rt); // op=0xE141
    ctx.pc = 0x006A32u; m68k::step_one(ctx, bus, &rt); // op=0x3280
    ctx.pc = 0x006A34u; m68k::step_one(ctx, bus, &rt); // op=0x3341
    // 0x006A38: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_006A3A:;
    ctx.pc = 0x006A3Au; m68k::step_one(ctx, bus, &rt); // op=0x4A68
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_0069B0; } // 0x006A3E: Bcc
    ctx.pc = 0x006A42u; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0xEu)) goto L_006A4A; // 0x006A46: Bcc
    ctx.pc = 0x006A48u; m68k::step_one(ctx, bus, &rt); // op=0xE440
L_006A4A:;
    ctx.pc = 0x006A4Au; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0xEu)) goto L_006A54; // 0x006A4E: Bcc
    ctx.pc = 0x006A50u; m68k::step_one(ctx, bus, &rt); // op=0x303C
L_006A54:;
    ctx.pc = 0x006A54u; m68k::step_one(ctx, bus, &rt); // op=0xD051
    ctx.pc = 0x006A56u; m68k::step_one(ctx, bus, &rt); // op=0xB069
    if (m68k_cc(ctx, 0xEu)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_006A2C; } // 0x006A5A: Bcc
    ctx.pc = 0x006A5Cu; m68k::step_one(ctx, bus, &rt); // op=0x3029
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_006A2C; // 0x006A60: BRA
}

void sub_006A72(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_006A72:;
    ctx.d[1] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x006A72: MOVEQ
    ctx.pc = 0x006A74u; m68k::step_one(ctx, bus, &rt); // op=0x3028
    ctx.pc = 0x006A78u; m68k::step_one(ctx, bus, &rt); // op=0x9069
    ctx.pc = 0x006A7Cu; m68k::step_one(ctx, bus, &rt); // op=0x0828
    if (m68k_cc(ctx, 0x7u)) goto L_006A86; // 0x006A82: Bcc
    ctx.pc = 0x006A84u; m68k::step_one(ctx, bus, &rt); // op=0x5B40
L_006A86:;
    ctx.pc = 0x006A86u; m68k::step_one(ctx, bus, &rt); // op=0x0828
    if (m68k_cc(ctx, 0x7u)) goto L_006AA6; // 0x006A8C: Bcc
    ctx.pc = 0x006A8Eu; m68k::step_one(ctx, bus, &rt); // op=0x0640
    ctx.pc = 0x006A92u; m68k::step_one(ctx, bus, &rt); // op=0x9069
    if (m68k_cc(ctx, 0x5u)) goto L_006AF2; // 0x006A96: Bcc
    ctx.pc = 0x006A98u; m68k::step_one(ctx, bus, &rt); // op=0x0440
    if (m68k_cc(ctx, 0x4u)) goto L_006AF2; // 0x006A9C: Bcc
    ctx.pc = 0x006A9Eu; m68k::step_one(ctx, bus, &rt); // op=0x4A29
    if (m68k_cc(ctx, 0x6u)) goto L_006B04; // 0x006AA2: Bcc
    goto L_006AB2; // 0x006AA4: BRA
L_006AA6:;
    ctx.pc = 0x006AA6u; m68k::step_one(ctx, bus, &rt); // op=0x9069
    if (m68k_cc(ctx, 0x6u)) goto L_006AB8; // 0x006AAA: Bcc
    ctx.pc = 0x006AACu; m68k::step_one(ctx, bus, &rt); // op=0x4A29
    if (m68k_cc(ctx, 0x6u)) goto L_006B04; // 0x006AB0: Bcc
L_006AB2:;
    ctx.pc = 0x006AB2u; m68k::step_one(ctx, bus, &rt); // op=0x4269
    // 0x006AB6: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_006AB8:;
    ctx.pc = 0x006AB8u; m68k::step_one(ctx, bus, &rt); // op=0x0C69
    if (m68k_cc(ctx, 0x6u)) goto L_006AE0; // 0x006ABE: Bcc
    ctx.pc = 0x006AC0u; m68k::step_one(ctx, bus, &rt); // op=0x3228
    if (m68k_cc(ctx, 0xAu)) goto L_006AC8; // 0x006AC4: Bcc
    ctx.pc = 0x006AC6u; m68k::step_one(ctx, bus, &rt); // op=0x4441
L_006AC8:;
    ctx.pc = 0x006AC8u; m68k::step_one(ctx, bus, &rt); // op=0x0C41
    if (m68k_cc(ctx, 0x4u)) goto L_006AF2; // 0x006ACC: Bcc
    ctx.pc = 0x006ACEu; m68k::step_one(ctx, bus, &rt); // op=0x323C
    ctx.pc = 0x006AD2u; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0xEu)) goto L_006B52; // 0x006AD6: Bcc
    ctx.pc = 0x006AD8u; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0xDu)) goto L_006B1C; // 0x006ADC: Bcc
    goto L_006B0A; // 0x006ADE: BRA
L_006AE0:;
    ctx.pc = 0x006AE0u; m68k::step_one(ctx, bus, &rt); // op=0x323C
    ctx.pc = 0x006AE4u; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0xEu)) goto L_006B52; // 0x006AE8: Bcc
    ctx.pc = 0x006AEAu; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0xDu)) goto L_006B1C; // 0x006AEE: Bcc
    goto L_006B0A; // 0x006AF0: BRA
L_006AF2:;
    ctx.pc = 0x006AF2u; m68k::step_one(ctx, bus, &rt); // op=0x323C
    ctx.pc = 0x006AF6u; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0xEu)) goto L_006B52; // 0x006AFA: Bcc
    ctx.pc = 0x006AFCu; m68k::step_one(ctx, bus, &rt); // op=0x0C40
    if (m68k_cc(ctx, 0xDu)) goto L_006B1C; // 0x006B00: Bcc
    goto L_006B0A; // 0x006B02: BRA
L_006B04:;
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x006B04: MOVEQ
    ctx.pc = 0x006B06u; m68k::step_one(ctx, bus, &rt); // op=0x11C0
L_006B0A:;
    ctx.d[1] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x006B0A: MOVEQ
    ctx.pc = 0x006B0Cu; m68k::step_one(ctx, bus, &rt); // op=0x3200
    ctx.pc = 0x006B0Eu; m68k::step_one(ctx, bus, &rt); // op=0xD278
    ctx.pc = 0x006B12u; m68k::step_one(ctx, bus, &rt); // op=0x4A40
    if (m68k_cc(ctx, 0xAu)) goto L_006B5C; // 0x006B14: Bcc
    goto L_006B28; // 0x006B18: BRA
L_006B1C:;
    ctx.pc = 0x006B1Cu; m68k::step_one(ctx, bus, &rt); // op=0x4441
    ctx.pc = 0x006B1Eu; m68k::step_one(ctx, bus, &rt); // op=0x48C1
    ctx.pc = 0x006B20u; m68k::step_one(ctx, bus, &rt); // op=0xE181
    ctx.pc = 0x006B22u; m68k::step_one(ctx, bus, &rt); // op=0xD2B8
    ctx.pc = 0x006B26u; m68k::step_one(ctx, bus, &rt); // op=0x4841
L_006B28:;
    ctx.pc = 0x006B28u; m68k::step_one(ctx, bus, &rt); // op=0xB269
    if (m68k_cc(ctx, 0xEu)) goto L_006B80; // 0x006B2C: Bcc
    ctx.pc = 0x006B2Eu; m68k::step_one(ctx, bus, &rt); // op=0x0C41
    if (m68k_cc(ctx, 0xEu)) goto L_006B4C; // 0x006B32: Bcc
    ctx.pc = 0x006B34u; m68k::step_one(ctx, bus, &rt); // op=0x0241
    ctx.pc = 0x006B38u; m68k::step_one(ctx, bus, &rt); // op=0x0268
    ctx.pc = 0x006B3Eu; m68k::step_one(ctx, bus, &rt); // op=0x0269
    ctx.pc = 0x006B44u; m68k::step_one(ctx, bus, &rt); // op=0x0269
    goto L_006B80; // 0x006B4A: BRA
L_006B4C:;
    ctx.pc = 0x006B4Cu; m68k::step_one(ctx, bus, &rt); // op=0x3229
    goto L_006B80; // 0x006B50: BRA
L_006B52:;
    ctx.pc = 0x006B52u; m68k::step_one(ctx, bus, &rt); // op=0x48C1
    ctx.pc = 0x006B54u; m68k::step_one(ctx, bus, &rt); // op=0xE181
    ctx.pc = 0x006B56u; m68k::step_one(ctx, bus, &rt); // op=0xD2A9
    ctx.pc = 0x006B5Au; m68k::step_one(ctx, bus, &rt); // op=0x4841
L_006B5C:;
    ctx.pc = 0x006B5Cu; m68k::step_one(ctx, bus, &rt); // op=0xB269
    if (m68k_cc(ctx, 0xDu)) goto L_006B80; // 0x006B60: Bcc
    ctx.pc = 0x006B62u; m68k::step_one(ctx, bus, &rt); // op=0x0441
    if (m68k_cc(ctx, 0x5u)) goto L_006B7C; // 0x006B66: Bcc
    ctx.pc = 0x006B68u; m68k::step_one(ctx, bus, &rt); // op=0x0278
    ctx.pc = 0x006B6Eu; m68k::step_one(ctx, bus, &rt); // op=0x0469
    ctx.pc = 0x006B74u; m68k::step_one(ctx, bus, &rt); // op=0x0269
    goto L_006B80; // 0x006B7A: BRA
L_006B7C:;
    ctx.pc = 0x006B7Cu; m68k::step_one(ctx, bus, &rt); // op=0x3229
L_006B80:;
    ctx.pc = 0x006B80u; m68k::step_one(ctx, bus, &rt); // op=0x3829
    ctx.pc = 0x006B84u; m68k::step_one(ctx, bus, &rt); // op=0x4841
    ctx.pc = 0x006B86u; m68k::step_one(ctx, bus, &rt); // op=0x2601
    ctx.pc = 0x006B88u; m68k::step_one(ctx, bus, &rt); // op=0x96A9
    ctx.pc = 0x006B8Cu; m68k::step_one(ctx, bus, &rt); // op=0xE09B
    ctx.pc = 0x006B8Eu; m68k::step_one(ctx, bus, &rt); // op=0x3343
    ctx.pc = 0x006B92u; m68k::step_one(ctx, bus, &rt); // op=0x2341
    ctx.pc = 0x006B96u; m68k::step_one(ctx, bus, &rt); // op=0x3029
    ctx.pc = 0x006B9Au; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.pc = 0x006B9Eu; m68k::step_one(ctx, bus, &rt); // op=0x1229
    ctx.pc = 0x006BA2u; m68k::step_one(ctx, bus, &rt); // op=0xB300
    if (m68k_cc(ctx, 0x6u)) goto L_006BC2; // 0x006BA4: Bcc
    ctx.pc = 0x006BA6u; m68k::step_one(ctx, bus, &rt); // op=0x0A29
    ctx.pc = 0x006BACu; m68k::step_one(ctx, bus, &rt); // op=0x3029
    ctx.pc = 0x006BB0u; m68k::step_one(ctx, bus, &rt); // op=0x9044
    if (m68k_cc(ctx, 0xAu)) goto L_006BBC; // 0x006BB2: Bcc
    ctx.pc = 0x006BB4u; m68k::step_one(ctx, bus, &rt); // op=0x08E9
    // 0x006BBA: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_006BBC:;
    ctx.pc = 0x006BBCu; m68k::step_one(ctx, bus, &rt); // op=0x08E9
L_006BC2:;
    // 0x006BC2: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_006CC8(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_006CC8:;
    ctx.pc = 0x006CC8u; m68k::step_one(ctx, bus, &rt); // op=0x2438
    ctx.pc = 0x006CCCu; m68k::step_one(ctx, bus, &rt); // op=0x2002
    ctx.pc = 0x006CCEu; m68k::step_one(ctx, bus, &rt); // op=0xD084
    ctx.pc = 0x006CD0u; m68k::step_one(ctx, bus, &rt); // op=0x21C0
    ctx.pc = 0x006CD4u; m68k::step_one(ctx, bus, &rt); // op=0x2200
    ctx.pc = 0x006CD6u; m68k::step_one(ctx, bus, &rt); // op=0x4841
    ctx.pc = 0x006CD8u; m68k::step_one(ctx, bus, &rt); // op=0x0241
    ctx.pc = 0x006CDCu; m68k::step_one(ctx, bus, &rt); // op=0x1638
    ctx.pc = 0x006CE0u; m68k::step_one(ctx, bus, &rt); // op=0xB701
    if (m68k_cc(ctx, 0x6u)) goto L_006CFA; // 0x006CE2: Bcc
    ctx.pc = 0x006CE4u; m68k::step_one(ctx, bus, &rt); // op=0x0A38
    ctx.pc = 0x006CEAu; m68k::step_one(ctx, bus, &rt); // op=0x9082
    if (m68k_cc(ctx, 0xAu)) goto L_006CF4; // 0x006CEC: Bcc
    ctx.pc = 0x006CEEu; m68k::step_one(ctx, bus, &rt); // op=0x0DF8
    goto L_006CFA; // 0x006CF2: BRA
L_006CF4:;
    ctx.pc = 0x006CF4u; m68k::step_one(ctx, bus, &rt); // op=0x5206
    ctx.pc = 0x006CF6u; m68k::step_one(ctx, bus, &rt); // op=0x0DF8
L_006CFA:;
    // 0x006CFA: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_006CFC(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_006CFC:;
    ctx.pc = 0x006CFCu; m68k::step_one(ctx, bus, &rt); // op=0x2438
    ctx.pc = 0x006D00u; m68k::step_one(ctx, bus, &rt); // op=0x2002
    ctx.pc = 0x006D02u; m68k::step_one(ctx, bus, &rt); // op=0xD084
    ctx.pc = 0x006D04u; m68k::step_one(ctx, bus, &rt); // op=0x21C0
    ctx.pc = 0x006D08u; m68k::step_one(ctx, bus, &rt); // op=0x2200
    ctx.pc = 0x006D0Au; m68k::step_one(ctx, bus, &rt); // op=0x4841
    ctx.pc = 0x006D0Cu; m68k::step_one(ctx, bus, &rt); // op=0x0241
    ctx.pc = 0x006D10u; m68k::step_one(ctx, bus, &rt); // op=0x1638
    ctx.pc = 0x006D14u; m68k::step_one(ctx, bus, &rt); // op=0xB701
    if (m68k_cc(ctx, 0x6u)) goto L_006D2E; // 0x006D16: Bcc
    ctx.pc = 0x006D18u; m68k::step_one(ctx, bus, &rt); // op=0x0A38
    ctx.pc = 0x006D1Eu; m68k::step_one(ctx, bus, &rt); // op=0x9082
    if (m68k_cc(ctx, 0xAu)) goto L_006D28; // 0x006D20: Bcc
    ctx.pc = 0x006D22u; m68k::step_one(ctx, bus, &rt); // op=0x0DF8
    goto L_006D2E; // 0x006D26: BRA
L_006D28:;
    ctx.pc = 0x006D28u; m68k::step_one(ctx, bus, &rt); // op=0x5206
    ctx.pc = 0x006D2Au; m68k::step_one(ctx, bus, &rt); // op=0x0DF8
L_006D2E:;
    // 0x006D2E: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_006D5C(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_006D5C:;
    ctx.pc = 0x006D5Cu; m68k::step_one(ctx, bus, &rt); // op=0x4BF9
    ctx.pc = 0x006D62u; m68k::step_one(ctx, bus, &rt); // op=0x4DF9
    ctx.pc = 0x006D68u; m68k::step_one(ctx, bus, &rt); // op=0x45F8
    ctx.pc = 0x006D6Cu; m68k::step_one(ctx, bus, &rt); // op=0x47F8
    ctx.pc = 0x006D70u; m68k::step_one(ctx, bus, &rt); // op=0x49F8
    ctx.pc = 0x006D74u; m68k::step_one(ctx, bus, &rt); // op=0x343C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006D7Cu); rt.call(0x006E3Cu); // 0x006D78: BSR
    ctx.pc = 0x006D7Cu; m68k::step_one(ctx, bus, &rt); // op=0x45F8
    ctx.pc = 0x006D80u; m68k::step_one(ctx, bus, &rt); // op=0x47F8
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006D88u); rt.call(0x006ED8u); // 0x006D84: BSR
    ctx.pc = 0x006D88u; m68k::step_one(ctx, bus, &rt); // op=0x45F8
    ctx.pc = 0x006D8Cu; m68k::step_one(ctx, bus, &rt); // op=0x47F8
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006D94u); rt.call(0x006FD6u); // 0x006D90: BSR
    ctx.pc = 0x006D94u; m68k::step_one(ctx, bus, &rt); // op=0x45F8
    ctx.pc = 0x006D98u; m68k::step_one(ctx, bus, &rt); // op=0x47F8
    ctx.pc = 0x006D9Cu; m68k::step_one(ctx, bus, &rt); // op=0x49F8
    ctx.pc = 0x006DA0u; m68k::step_one(ctx, bus, &rt); // op=0x343C
    ctx.pc = 0x006DA4u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x7u)) goto L_006DD6; // 0x006DA8: Bcc
    ctx.pc = 0x006DAAu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.d[4] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x006DB0: MOVEQ
    ctx.d[6] = uint32_t(int32_t(15)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x006DB2: MOVEQ
L_006DB4:;
    ctx.pc = 0x006DB4u; m68k::step_one(ctx, bus, &rt); // op=0x48E7
    ctx.d[5] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x006DB8: MOVEQ
    ctx.pc = 0x006DBAu; m68k::step_one(ctx, bus, &rt); // op=0x3204
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006DC0u); rt.call(0x0072A6u); // 0x006DBC: BSR
    ctx.pc = 0x006DC0u; m68k::step_one(ctx, bus, &rt); // op=0x3801
    ctx.d[5] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x006DC2: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006DC8u); rt.call(0x00715Au); // 0x006DC4: BSR
    ctx.pc = 0x006DC8u; m68k::step_one(ctx, bus, &rt); // op=0x4CDF
    ctx.pc = 0x006DCCu; m68k::step_one(ctx, bus, &rt); // op=0x0644
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[6] & 0xFFFFu) - 1u; ctx.d[6] = (ctx.d[6] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_006DB4; } // 0x006DD0: DBcc
    // 0x006DD4: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_006DD6:;
    ctx.pc = 0x006DD6u; m68k::step_one(ctx, bus, &rt); // op=0x4A12
    if (m68k_cc(ctx, 0x7u)) goto L_006E3A; // 0x006DD8: Bcc
    ctx.pc = 0x006DDAu; m68k::step_one(ctx, bus, &rt); // op=0x0892
    if (m68k_cc(ctx, 0x7u)) goto L_006DF0; // 0x006DDE: Bcc
    ctx.d[4] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x006DE0: MOVEQ
    ctx.d[5] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x006DE2: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006DE8u); rt.call(0x0072A6u); // 0x006DE4: BSR
    ctx.d[4] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x006DE8: MOVEQ
    ctx.d[5] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x006DEA: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006DF0u); rt.call(0x00715Au); // 0x006DEC: BSR
L_006DF0:;
    ctx.pc = 0x006DF0u; m68k::step_one(ctx, bus, &rt); // op=0x0892
    if (m68k_cc(ctx, 0x7u)) goto L_006E0A; // 0x006DF4: Bcc
    ctx.pc = 0x006DF6u; m68k::step_one(ctx, bus, &rt); // op=0x383C
    ctx.d[5] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x006DFA: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006E00u); rt.call(0x0072A6u); // 0x006DFC: BSR
    ctx.pc = 0x006E00u; m68k::step_one(ctx, bus, &rt); // op=0x383C
    ctx.d[5] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x006E04: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006E0Au); rt.call(0x00715Au); // 0x006E06: BSR
L_006E0A:;
    ctx.pc = 0x006E0Au; m68k::step_one(ctx, bus, &rt); // op=0x0892
    if (m68k_cc(ctx, 0x7u)) goto L_006E20; // 0x006E0E: Bcc
    ctx.d[4] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x006E10: MOVEQ
    ctx.d[5] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x006E12: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006E18u); rt.call(0x0072A6u); // 0x006E14: BSR
    ctx.d[4] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x006E18: MOVEQ
    ctx.d[5] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x006E1A: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006E20u); rt.call(0x0071B0u); // 0x006E1C: BSR
L_006E20:;
    ctx.pc = 0x006E20u; m68k::step_one(ctx, bus, &rt); // op=0x0892
    if (m68k_cc(ctx, 0x7u)) goto L_006E3A; // 0x006E24: Bcc
    ctx.d[4] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x006E26: MOVEQ
    ctx.pc = 0x006E28u; m68k::step_one(ctx, bus, &rt); // op=0x3A3C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006E30u); rt.call(0x0072A6u); // 0x006E2C: BSR
    ctx.d[4] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x006E30: MOVEQ
    ctx.pc = 0x006E32u; m68k::step_one(ctx, bus, &rt); // op=0x3A3C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006E3Au); rt.call(0x0071B0u); // 0x006E36: BSR
L_006E3A:;
    // 0x006E3A: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_006E3C(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_006E3C:;
    ctx.pc = 0x006E3Cu; m68k::step_one(ctx, bus, &rt); // op=0x4A12
    if (m68k_cc(ctx, 0x7u)) goto L_006ED6; // 0x006E3E: Bcc
    ctx.pc = 0x006E42u; m68k::step_one(ctx, bus, &rt); // op=0x0892
    if (m68k_cc(ctx, 0x7u)) goto L_006E58; // 0x006E46: Bcc
    ctx.d[4] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x006E48: MOVEQ
    ctx.d[5] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x006E4A: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006E50u); rt.call(0x0072A6u); // 0x006E4C: BSR
    ctx.d[4] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x006E50: MOVEQ
    ctx.d[5] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x006E52: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006E58u); rt.call(0x00715Au); // 0x006E54: BSR
L_006E58:;
    ctx.pc = 0x006E58u; m68k::step_one(ctx, bus, &rt); // op=0x0892
    if (m68k_cc(ctx, 0x7u)) goto L_006E72; // 0x006E5C: Bcc
    ctx.pc = 0x006E5Eu; m68k::step_one(ctx, bus, &rt); // op=0x383C
    ctx.d[5] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x006E62: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006E68u); rt.call(0x0072A6u); // 0x006E64: BSR
    ctx.pc = 0x006E68u; m68k::step_one(ctx, bus, &rt); // op=0x383C
    ctx.d[5] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x006E6C: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006E72u); rt.call(0x00715Au); // 0x006E6E: BSR
L_006E72:;
    ctx.pc = 0x006E72u; m68k::step_one(ctx, bus, &rt); // op=0x0892
    if (m68k_cc(ctx, 0x7u)) goto L_006E88; // 0x006E76: Bcc
    ctx.d[4] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x006E78: MOVEQ
    ctx.d[5] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x006E7A: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006E80u); rt.call(0x0072A6u); // 0x006E7C: BSR
    ctx.d[4] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x006E80: MOVEQ
    ctx.d[5] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x006E82: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006E88u); rt.call(0x0071B0u); // 0x006E84: BSR
L_006E88:;
    ctx.pc = 0x006E88u; m68k::step_one(ctx, bus, &rt); // op=0x0892
    if (m68k_cc(ctx, 0x7u)) goto L_006EA2; // 0x006E8C: Bcc
    ctx.d[4] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x006E8E: MOVEQ
    ctx.pc = 0x006E90u; m68k::step_one(ctx, bus, &rt); // op=0x3A3C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006E98u); rt.call(0x0072A6u); // 0x006E94: BSR
    ctx.d[4] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x006E98: MOVEQ
    ctx.pc = 0x006E9Au; m68k::step_one(ctx, bus, &rt); // op=0x3A3C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006EA2u); rt.call(0x0071B0u); // 0x006E9E: BSR
L_006EA2:;
    ctx.pc = 0x006EA2u; m68k::step_one(ctx, bus, &rt); // op=0x0892
    if (m68k_cc(ctx, 0x7u)) goto L_006EBA; // 0x006EA6: Bcc
    ctx.d[4] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x006EA8: MOVEQ
    ctx.d[5] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x006EAA: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006EB0u); rt.call(0x0072A8u); // 0x006EAC: BSR
    ctx.d[4] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x006EB0: MOVEQ
    ctx.d[5] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x006EB2: MOVEQ
    ctx.d[6] = uint32_t(int32_t(31)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x006EB4: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006EBAu); rt.call(0x007186u); // 0x006EB6: BSR
L_006EBA:;
    ctx.pc = 0x006EBAu; m68k::step_one(ctx, bus, &rt); // op=0x0892
    if (m68k_cc(ctx, 0x7u)) goto L_006ED6; // 0x006EBE: Bcc
    ctx.pc = 0x006EC0u; m68k::step_one(ctx, bus, &rt); // op=0x383C
    ctx.d[5] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x006EC4: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006ECAu); rt.call(0x0072A8u); // 0x006EC6: BSR
    ctx.pc = 0x006ECAu; m68k::step_one(ctx, bus, &rt); // op=0x383C
    ctx.d[5] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x006ECE: MOVEQ
    ctx.d[6] = uint32_t(int32_t(31)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x006ED0: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006ED6u); rt.call(0x007186u); // 0x006ED2: BSR
L_006ED6:;
    // 0x006ED6: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_006ED8(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_006ED8:;
    ctx.pc = 0x006ED8u; m68k::step_one(ctx, bus, &rt); // op=0x4A12
    if (m68k_cc(ctx, 0x7u)) goto L_006F24; // 0x006EDA: Bcc
    ctx.pc = 0x006EDEu; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x7u)) goto L_006F48; // 0x006EE4: Bcc
    ctx.pc = 0x006EE8u; m68k::step_one(ctx, bus, &rt); // op=0x0892
    if (m68k_cc(ctx, 0x7u)) goto L_006F04; // 0x006EEC: Bcc
    ctx.pc = 0x006EEEu; m68k::step_one(ctx, bus, &rt); // op=0x383C
    ctx.d[5] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x006EF2: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006EF8u); rt.call(0x0072A6u); // 0x006EF4: BSR
    ctx.pc = 0x006EF8u; m68k::step_one(ctx, bus, &rt); // op=0x383C
    ctx.d[5] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x006EFC: MOVEQ
    ctx.d[6] = uint32_t(int32_t(2)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x006EFE: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006F04u); rt.call(0x0071B2u); // 0x006F00: BSR
L_006F04:;
    ctx.pc = 0x006F04u; m68k::step_one(ctx, bus, &rt); // op=0x0892
    if (m68k_cc(ctx, 0x7u)) goto L_006F24; // 0x006F08: Bcc
    ctx.pc = 0x006F0Au; m68k::step_one(ctx, bus, &rt); // op=0x383C
    ctx.pc = 0x006F0Eu; m68k::step_one(ctx, bus, &rt); // op=0x3A3C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006F16u); rt.call(0x0072A6u); // 0x006F12: BSR
    ctx.pc = 0x006F16u; m68k::step_one(ctx, bus, &rt); // op=0x383C
    ctx.pc = 0x006F1Au; m68k::step_one(ctx, bus, &rt); // op=0x3A3C
    ctx.d[6] = uint32_t(int32_t(2)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x006F1E: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006F24u); rt.call(0x0071B2u); // 0x006F20: BSR
L_006F24:;
    // 0x006F24: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_006F48:;
    ctx.d[4] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x006F48: MOVEQ
    ctx.pc = 0x006F4Au; m68k::step_one(ctx, bus, &rt); // op=0x0892
    if (m68k_cc(ctx, 0x6u)) goto L_006F5A; // 0x006F4E: Bcc
    ctx.pc = 0x006F50u; m68k::step_one(ctx, bus, &rt); // op=0x0892
    if (m68k_cc(ctx, 0x7u)) goto L_006FA4; // 0x006F54: Bcc
    ctx.pc = 0x006F56u; m68k::step_one(ctx, bus, &rt); // op=0x383C
L_006F5A:;
    ctx.pc = 0x006F5Au; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.pc = 0x006F60u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x006F64u; m68k::step_one(ctx, bus, &rt); // op=0xD044
    ctx.pc = 0x006F66u; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.pc = 0x006F6Au; m68k::step_one(ctx, bus, &rt); // op=0xE848
    ctx.pc = 0x006F6Cu; m68k::step_one(ctx, bus, &rt); // op=0x1030
    ctx.pc = 0x006F70u; m68k::step_one(ctx, bus, &rt); // op=0x47F9
    ctx.pc = 0x006F76u; m68k::step_one(ctx, bus, &rt); // op=0x3673
    if (m68k_cc(ctx, 0x7u)) goto L_006F90; // 0x006F7A: Bcc
    ctx.d[5] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x006F7C: MOVEQ
    ctx.pc = 0x006F7Eu; m68k::step_one(ctx, bus, &rt); // op=0x48E7
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006F86u); rt.call(0x0072A6u); // 0x006F82: BSR
    ctx.pc = 0x006F86u; m68k::step_one(ctx, bus, &rt); // op=0x4CDF
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006F8Eu); rt.call(0x00715Au); // 0x006F8A: BSR
    goto L_006FA4; // 0x006F8E: BRA
L_006F90:;
    ctx.d[5] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x006F90: MOVEQ
    ctx.pc = 0x006F92u; m68k::step_one(ctx, bus, &rt); // op=0x48E7
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006F9Au); rt.call(0x0072A8u); // 0x006F96: BSR
    ctx.pc = 0x006F9Au; m68k::step_one(ctx, bus, &rt); // op=0x4CDF
    ctx.d[6] = uint32_t(int32_t(31)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x006F9E: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006FA4u); rt.call(0x007186u); // 0x006FA0: BSR
L_006FA4:;
    ctx.pc = 0x006FA4u; m68k::step_one(ctx, bus, &rt); // op=0x4A12
    if (m68k_cc(ctx, 0x6u)) goto L_006FAA; // 0x006FA6: Bcc
    // 0x006FA8: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_006FAA:;
    ctx.d[4] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x006FAA: MOVEQ
    ctx.d[5] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x006FAC: MOVEQ
    ctx.pc = 0x006FAEu; m68k::step_one(ctx, bus, &rt); // op=0x1012
    ctx.pc = 0x006FB0u; m68k::step_one(ctx, bus, &rt); // op=0x0200
    if (m68k_cc(ctx, 0x7u)) goto L_006FBE; // 0x006FB4: Bcc
    ctx.pc = 0x006FB6u; m68k::step_one(ctx, bus, &rt); // op=0xE208
    ctx.pc = 0x006FB8u; m68k::step_one(ctx, bus, &rt); // op=0x1480
    ctx.pc = 0x006FBAu; m68k::step_one(ctx, bus, &rt); // op=0x3A3C
L_006FBE:;
    ctx.pc = 0x006FBEu; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.pc = 0x006FC4u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x006FC8u; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.pc = 0x006FCCu; m68k::step_one(ctx, bus, &rt); // op=0xE848
    ctx.pc = 0x006FCEu; m68k::step_one(ctx, bus, &rt); // op=0x41F0
    goto L_00711E; // 0x006FD2: BRA
L_00711E:;
    ctx.d[6] = uint32_t(int32_t(15)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x00711E: MOVEQ
    ctx.pc = 0x007120u; m68k::step_one(ctx, bus, &rt); // op=0x2E3C
L_007126:;
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x007126: MOVEQ
    ctx.pc = 0x007128u; m68k::step_one(ctx, bus, &rt); // op=0x1018
    ctx.pc = 0x00712Au; m68k::step_one(ctx, bus, &rt); // op=0x0112
    if (m68k_cc(ctx, 0x7u)) goto L_00714E; // 0x00712C: Bcc
    ctx.pc = 0x00712Eu; m68k::step_one(ctx, bus, &rt); // op=0x367B
    ctx.pc = 0x007132u; m68k::step_one(ctx, bus, &rt); // op=0x48E7
    ctx.pc = 0x007136u; m68k::step_one(ctx, bus, &rt); // op=0x48E7
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00713Eu); rt.call(0x00725Cu); // 0x00713A: BSR
    ctx.pc = 0x00713Eu; m68k::step_one(ctx, bus, &rt); // op=0x4CDF
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x007146u); rt.call(0x0072A6u); // 0x007142: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00714Au); rt.call(0x0071DEu); // 0x007146: BSR
    ctx.pc = 0x00714Au; m68k::step_one(ctx, bus, &rt); // op=0x4CDF
L_00714E:;
    ctx.pc = 0x00714Eu; m68k::step_one(ctx, bus, &rt); // op=0x0644
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[6] & 0xFFFFu) - 1u; ctx.d[6] = (ctx.d[6] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_007126; } // 0x007152: DBcc
    ctx.pc = 0x007156u; m68k::step_one(ctx, bus, &rt); // op=0x4212
    // 0x007158: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_006FD6(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_006FD6:;
    ctx.pc = 0x006FD6u; m68k::step_one(ctx, bus, &rt); // op=0x4A12
    if (m68k_cc(ctx, 0x7u)) goto L_007022; // 0x006FD8: Bcc
    ctx.pc = 0x006FDCu; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x7u)) goto L_007086; // 0x006FE2: Bcc
    ctx.pc = 0x006FE6u; m68k::step_one(ctx, bus, &rt); // op=0x0892
    if (m68k_cc(ctx, 0x7u)) goto L_007002; // 0x006FEA: Bcc
    ctx.pc = 0x006FECu; m68k::step_one(ctx, bus, &rt); // op=0x383C
    ctx.d[5] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x006FF0: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x006FF6u); rt.call(0x0072A6u); // 0x006FF2: BSR
    ctx.pc = 0x006FF6u; m68k::step_one(ctx, bus, &rt); // op=0x383C
    ctx.d[5] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x006FFA: MOVEQ
    ctx.d[6] = uint32_t(int32_t(2)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x006FFC: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x007002u); rt.call(0x0071B2u); // 0x006FFE: BSR
L_007002:;
    ctx.pc = 0x007002u; m68k::step_one(ctx, bus, &rt); // op=0x0892
    if (m68k_cc(ctx, 0x7u)) goto L_007022; // 0x007006: Bcc
    ctx.pc = 0x007008u; m68k::step_one(ctx, bus, &rt); // op=0x383C
    ctx.pc = 0x00700Cu; m68k::step_one(ctx, bus, &rt); // op=0x3A3C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x007014u); rt.call(0x0072A6u); // 0x007010: BSR
    ctx.pc = 0x007014u; m68k::step_one(ctx, bus, &rt); // op=0x383C
    ctx.pc = 0x007018u; m68k::step_one(ctx, bus, &rt); // op=0x3A3C
    ctx.d[6] = uint32_t(int32_t(2)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x00701C: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x007022u); rt.call(0x0071B2u); // 0x00701E: BSR
L_007022:;
    // 0x007022: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_007086:;
    ctx.d[4] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x007086: MOVEQ
    ctx.pc = 0x007088u; m68k::step_one(ctx, bus, &rt); // op=0x0892
    if (m68k_cc(ctx, 0x6u)) goto L_007098; // 0x00708C: Bcc
    ctx.pc = 0x00708Eu; m68k::step_one(ctx, bus, &rt); // op=0x0892
    if (m68k_cc(ctx, 0x7u)) goto L_0070E0; // 0x007092: Bcc
    ctx.pc = 0x007094u; m68k::step_one(ctx, bus, &rt); // op=0x383C
L_007098:;
    ctx.pc = 0x007098u; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.pc = 0x00709Eu; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x0070A2u; m68k::step_one(ctx, bus, &rt); // op=0x0440
    ctx.pc = 0x0070A6u; m68k::step_one(ctx, bus, &rt); // op=0xD044
    ctx.pc = 0x0070A8u; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.pc = 0x0070ACu; m68k::step_one(ctx, bus, &rt); // op=0xE848
    ctx.pc = 0x0070AEu; m68k::step_one(ctx, bus, &rt); // op=0x1030
    ctx.pc = 0x0070B2u; m68k::step_one(ctx, bus, &rt); // op=0x367B
    if (m68k_cc(ctx, 0x7u)) goto L_0070CC; // 0x0070B6: Bcc
    ctx.d[5] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x0070B8: MOVEQ
    ctx.pc = 0x0070BAu; m68k::step_one(ctx, bus, &rt); // op=0x48E7
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0070C2u); rt.call(0x0072A6u); // 0x0070BE: BSR
    ctx.pc = 0x0070C2u; m68k::step_one(ctx, bus, &rt); // op=0x4CDF
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0070CAu); rt.call(0x00715Au); // 0x0070C6: BSR
    goto L_0070E0; // 0x0070CA: BRA
L_0070CC:;
    ctx.d[5] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x0070CC: MOVEQ
    ctx.pc = 0x0070CEu; m68k::step_one(ctx, bus, &rt); // op=0x48E7
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0070D6u); rt.call(0x0072A8u); // 0x0070D2: BSR
    ctx.pc = 0x0070D6u; m68k::step_one(ctx, bus, &rt); // op=0x4CDF
    ctx.d[6] = uint32_t(int32_t(31)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x0070DA: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0070E0u); rt.call(0x007186u); // 0x0070DC: BSR
L_0070E0:;
    ctx.pc = 0x0070E0u; m68k::step_one(ctx, bus, &rt); // op=0x4A12
    if (m68k_cc(ctx, 0x6u)) goto L_0070E6; // 0x0070E2: Bcc
    // 0x0070E4: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_0070E6:;
    ctx.d[4] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x0070E6: MOVEQ
    ctx.d[5] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x0070E8: MOVEQ
    ctx.pc = 0x0070EAu; m68k::step_one(ctx, bus, &rt); // op=0x1012
    ctx.pc = 0x0070ECu; m68k::step_one(ctx, bus, &rt); // op=0x0200
    if (m68k_cc(ctx, 0x7u)) goto L_0070FA; // 0x0070F0: Bcc
    ctx.pc = 0x0070F2u; m68k::step_one(ctx, bus, &rt); // op=0xE208
    ctx.pc = 0x0070F4u; m68k::step_one(ctx, bus, &rt); // op=0x1480
    ctx.pc = 0x0070F6u; m68k::step_one(ctx, bus, &rt); // op=0x3A3C
L_0070FA:;
    ctx.pc = 0x0070FAu; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.pc = 0x007100u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x007104u; m68k::step_one(ctx, bus, &rt); // op=0x0440
    ctx.pc = 0x007108u; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.pc = 0x00710Cu; m68k::step_one(ctx, bus, &rt); // op=0xE848
    ctx.pc = 0x00710Eu; m68k::step_one(ctx, bus, &rt); // op=0x41F0
    goto L_00711E; // 0x007112: BRA
L_00711E:;
    ctx.d[6] = uint32_t(int32_t(15)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x00711E: MOVEQ
    ctx.pc = 0x007120u; m68k::step_one(ctx, bus, &rt); // op=0x2E3C
L_007126:;
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x007126: MOVEQ
    ctx.pc = 0x007128u; m68k::step_one(ctx, bus, &rt); // op=0x1018
    ctx.pc = 0x00712Au; m68k::step_one(ctx, bus, &rt); // op=0x0112
    if (m68k_cc(ctx, 0x7u)) goto L_00714E; // 0x00712C: Bcc
    ctx.pc = 0x00712Eu; m68k::step_one(ctx, bus, &rt); // op=0x367B
    ctx.pc = 0x007132u; m68k::step_one(ctx, bus, &rt); // op=0x48E7
    ctx.pc = 0x007136u; m68k::step_one(ctx, bus, &rt); // op=0x48E7
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00713Eu); rt.call(0x00725Cu); // 0x00713A: BSR
    ctx.pc = 0x00713Eu; m68k::step_one(ctx, bus, &rt); // op=0x4CDF
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x007146u); rt.call(0x0072A6u); // 0x007142: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00714Au); rt.call(0x0071DEu); // 0x007146: BSR
    ctx.pc = 0x00714Au; m68k::step_one(ctx, bus, &rt); // op=0x4CDF
L_00714E:;
    ctx.pc = 0x00714Eu; m68k::step_one(ctx, bus, &rt); // op=0x0644
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[6] & 0xFFFFu) - 1u; ctx.d[6] = (ctx.d[6] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_007126; } // 0x007152: DBcc
    ctx.pc = 0x007156u; m68k::step_one(ctx, bus, &rt); // op=0x4212
    // 0x007158: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_00715A(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_00715A:;
    ctx.d[6] = uint32_t(int32_t(21)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x00715A: MOVEQ
    ctx.pc = 0x00715Cu; m68k::step_one(ctx, bus, &rt); // op=0x2E3C
    ctx.pc = 0x007162u; m68k::step_one(ctx, bus, &rt); // op=0x2200
L_007164:;
    ctx.pc = 0x007164u; m68k::step_one(ctx, bus, &rt); // op=0x48E7
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00716Cu); rt.call(0x00725Cu); // 0x007168: BSR
    ctx.pc = 0x00716Cu; m68k::step_one(ctx, bus, &rt); // op=0x2001
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x007172u); rt.call(0x0071DEu); // 0x00716E: BSR
    ctx.pc = 0x007172u; m68k::step_one(ctx, bus, &rt); // op=0x5801
    ctx.pc = 0x007174u; m68k::step_one(ctx, bus, &rt); // op=0x0201
    ctx.pc = 0x007178u; m68k::step_one(ctx, bus, &rt); // op=0x4CDF
    ctx.pc = 0x00717Cu; m68k::step_one(ctx, bus, &rt); // op=0x0645
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[6] & 0xFFFFu) - 1u; ctx.d[6] = (ctx.d[6] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_007164; } // 0x007180: DBcc
    // 0x007184: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_00715C(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_00715C:;
    ctx.pc = 0x00715Cu; m68k::step_one(ctx, bus, &rt); // op=0x2E3C
    ctx.pc = 0x007162u; m68k::step_one(ctx, bus, &rt); // op=0x2200
L_007164:;
    ctx.pc = 0x007164u; m68k::step_one(ctx, bus, &rt); // op=0x48E7
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00716Cu); rt.call(0x00725Cu); // 0x007168: BSR
    ctx.pc = 0x00716Cu; m68k::step_one(ctx, bus, &rt); // op=0x2001
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x007172u); rt.call(0x0071DEu); // 0x00716E: BSR
    ctx.pc = 0x007172u; m68k::step_one(ctx, bus, &rt); // op=0x5801
    ctx.pc = 0x007174u; m68k::step_one(ctx, bus, &rt); // op=0x0201
    ctx.pc = 0x007178u; m68k::step_one(ctx, bus, &rt); // op=0x4CDF
    ctx.pc = 0x00717Cu; m68k::step_one(ctx, bus, &rt); // op=0x0645
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[6] & 0xFFFFu) - 1u; ctx.d[6] = (ctx.d[6] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_007164; } // 0x007180: DBcc
    // 0x007184: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_007186(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_007186:;
    ctx.pc = 0x007186u; m68k::step_one(ctx, bus, &rt); // op=0x2E3C
    ctx.pc = 0x00718Cu; m68k::step_one(ctx, bus, &rt); // op=0x2200
L_00718E:;
    ctx.pc = 0x00718Eu; m68k::step_one(ctx, bus, &rt); // op=0x48E7
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x007196u); rt.call(0x00725Eu); // 0x007192: BSR
    ctx.pc = 0x007196u; m68k::step_one(ctx, bus, &rt); // op=0x2001
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00719Cu); rt.call(0x0071DEu); // 0x007198: BSR
    ctx.pc = 0x00719Cu; m68k::step_one(ctx, bus, &rt); // op=0x5801
    ctx.pc = 0x00719Eu; m68k::step_one(ctx, bus, &rt); // op=0x0201
    ctx.pc = 0x0071A2u; m68k::step_one(ctx, bus, &rt); // op=0x4CDF
    ctx.pc = 0x0071A6u; m68k::step_one(ctx, bus, &rt); // op=0x0645
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[6] & 0xFFFFu) - 1u; ctx.d[6] = (ctx.d[6] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00718E; } // 0x0071AA: DBcc
    // 0x0071AE: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_0071B0(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_0071B0:;
    ctx.d[6] = uint32_t(int32_t(15)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x0071B0: MOVEQ
    ctx.pc = 0x0071B2u; m68k::step_one(ctx, bus, &rt); // op=0x2E3C
    ctx.pc = 0x0071B8u; m68k::step_one(ctx, bus, &rt); // op=0x2200
L_0071BA:;
    ctx.pc = 0x0071BAu; m68k::step_one(ctx, bus, &rt); // op=0x48E7
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0071C2u); rt.call(0x00725Cu); // 0x0071BE: BSR
    ctx.pc = 0x0071C2u; m68k::step_one(ctx, bus, &rt); // op=0x2001
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0071C8u); rt.call(0x0071DEu); // 0x0071C4: BSR
    ctx.pc = 0x0071C8u; m68k::step_one(ctx, bus, &rt); // op=0x0641
    ctx.pc = 0x0071CCu; m68k::step_one(ctx, bus, &rt); // op=0x0241
    ctx.pc = 0x0071D0u; m68k::step_one(ctx, bus, &rt); // op=0x4CDF
    ctx.pc = 0x0071D4u; m68k::step_one(ctx, bus, &rt); // op=0x0644
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[6] & 0xFFFFu) - 1u; ctx.d[6] = (ctx.d[6] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_0071BA; } // 0x0071D8: DBcc
    // 0x0071DC: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_0071B2(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_0071B2:;
    ctx.pc = 0x0071B2u; m68k::step_one(ctx, bus, &rt); // op=0x2E3C
    ctx.pc = 0x0071B8u; m68k::step_one(ctx, bus, &rt); // op=0x2200
L_0071BA:;
    ctx.pc = 0x0071BAu; m68k::step_one(ctx, bus, &rt); // op=0x48E7
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0071C2u); rt.call(0x00725Cu); // 0x0071BE: BSR
    ctx.pc = 0x0071C2u; m68k::step_one(ctx, bus, &rt); // op=0x2001
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0071C8u); rt.call(0x0071DEu); // 0x0071C4: BSR
    ctx.pc = 0x0071C8u; m68k::step_one(ctx, bus, &rt); // op=0x0641
    ctx.pc = 0x0071CCu; m68k::step_one(ctx, bus, &rt); // op=0x0241
    ctx.pc = 0x0071D0u; m68k::step_one(ctx, bus, &rt); // op=0x4CDF
    ctx.pc = 0x0071D4u; m68k::step_one(ctx, bus, &rt); // op=0x0644
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[6] & 0xFFFFu) - 1u; ctx.d[6] = (ctx.d[6] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_0071BA; } // 0x0071D8: DBcc
    // 0x0071DC: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_0071DE(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_0071DE:;
    ctx.pc = 0x0071DEu; m68k::step_one(ctx, bus, &rt); // op=0x8042
    ctx.pc = 0x0071E0u; m68k::step_one(ctx, bus, &rt); // op=0x4840
    ctx.pc = 0x0071E2u; m68k::step_one(ctx, bus, &rt); // op=0x0810
    if (m68k_cc(ctx, 0x6u)) goto L_00721A; // 0x0071E6: Bcc
    ctx.pc = 0x0071E8u; m68k::step_one(ctx, bus, &rt); // op=0x0810
    if (m68k_cc(ctx, 0x6u)) goto L_0071FA; // 0x0071EC: Bcc
    ctx.pc = 0x0071EEu; m68k::step_one(ctx, bus, &rt); // op=0x2A80
    ctx.pc = 0x0071F0u; m68k::step_one(ctx, bus, &rt); // op=0x2C99
    ctx.pc = 0x0071F2u; m68k::step_one(ctx, bus, &rt); // op=0xD087
    ctx.pc = 0x0071F4u; m68k::step_one(ctx, bus, &rt); // op=0x2A80
    ctx.pc = 0x0071F6u; m68k::step_one(ctx, bus, &rt); // op=0x2C99
    // 0x0071F8: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_0071FA:;
    ctx.pc = 0x0071FAu; m68k::step_one(ctx, bus, &rt); // op=0x2A80
    ctx.pc = 0x0071FCu; m68k::step_one(ctx, bus, &rt); // op=0x2819
    ctx.pc = 0x0071FEu; m68k::step_one(ctx, bus, &rt); // op=0x0A84
    ctx.pc = 0x007204u; m68k::step_one(ctx, bus, &rt); // op=0x4844
    ctx.pc = 0x007206u; m68k::step_one(ctx, bus, &rt); // op=0x2C84
    ctx.pc = 0x007208u; m68k::step_one(ctx, bus, &rt); // op=0xD087
    ctx.pc = 0x00720Au; m68k::step_one(ctx, bus, &rt); // op=0x2A80
    ctx.pc = 0x00720Cu; m68k::step_one(ctx, bus, &rt); // op=0x2819
    ctx.pc = 0x00720Eu; m68k::step_one(ctx, bus, &rt); // op=0x0A84
    ctx.pc = 0x007214u; m68k::step_one(ctx, bus, &rt); // op=0x4844
    ctx.pc = 0x007216u; m68k::step_one(ctx, bus, &rt); // op=0x2C84
    // 0x007218: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_00721A:;
    ctx.pc = 0x00721Au; m68k::step_one(ctx, bus, &rt); // op=0x0810
    if (m68k_cc(ctx, 0x6u)) goto L_00723C; // 0x00721E: Bcc
    ctx.pc = 0x007220u; m68k::step_one(ctx, bus, &rt); // op=0x2A80
    ctx.pc = 0x007222u; m68k::step_one(ctx, bus, &rt); // op=0x2A19
    ctx.pc = 0x007224u; m68k::step_one(ctx, bus, &rt); // op=0x2819
    ctx.pc = 0x007226u; m68k::step_one(ctx, bus, &rt); // op=0x0A84
    ctx.pc = 0x00722Cu; m68k::step_one(ctx, bus, &rt); // op=0x2C84
    ctx.pc = 0x00722Eu; m68k::step_one(ctx, bus, &rt); // op=0xD087
    ctx.pc = 0x007230u; m68k::step_one(ctx, bus, &rt); // op=0x2A80
    ctx.pc = 0x007232u; m68k::step_one(ctx, bus, &rt); // op=0x0A85
    ctx.pc = 0x007238u; m68k::step_one(ctx, bus, &rt); // op=0x2C85
    // 0x00723A: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_00723C:;
    ctx.pc = 0x00723Cu; m68k::step_one(ctx, bus, &rt); // op=0x2A80
    ctx.pc = 0x00723Eu; m68k::step_one(ctx, bus, &rt); // op=0x2A19
    ctx.pc = 0x007240u; m68k::step_one(ctx, bus, &rt); // op=0x2819
    ctx.pc = 0x007242u; m68k::step_one(ctx, bus, &rt); // op=0x0A84
    ctx.pc = 0x007248u; m68k::step_one(ctx, bus, &rt); // op=0x4844
    ctx.pc = 0x00724Au; m68k::step_one(ctx, bus, &rt); // op=0x2C84
    ctx.pc = 0x00724Cu; m68k::step_one(ctx, bus, &rt); // op=0xD087
    ctx.pc = 0x00724Eu; m68k::step_one(ctx, bus, &rt); // op=0x2A80
    ctx.pc = 0x007250u; m68k::step_one(ctx, bus, &rt); // op=0x0A85
    ctx.pc = 0x007256u; m68k::step_one(ctx, bus, &rt); // op=0x4845
    ctx.pc = 0x007258u; m68k::step_one(ctx, bus, &rt); // op=0x2C85
    // 0x00725A: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_00725C(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_00725C:;
    ctx.pc = 0x00725Cu; m68k::step_one(ctx, bus, &rt); // op=0xDA53
    ctx.pc = 0x00725Eu; m68k::step_one(ctx, bus, &rt); // op=0xD86B
    ctx.pc = 0x007262u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.pc = 0x007266u; m68k::step_one(ctx, bus, &rt); // op=0x3604
    ctx.pc = 0x007268u; m68k::step_one(ctx, bus, &rt); // op=0xE24B
    ctx.pc = 0x00726Au; m68k::step_one(ctx, bus, &rt); // op=0x0243
    ctx.pc = 0x00726Eu; m68k::step_one(ctx, bus, &rt); // op=0xE64D
    ctx.pc = 0x007270u; m68k::step_one(ctx, bus, &rt); // op=0x3005
    ctx.pc = 0x007272u; m68k::step_one(ctx, bus, &rt); // op=0xEA48
    ctx.pc = 0x007274u; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.pc = 0x007278u; m68k::step_one(ctx, bus, &rt); // op=0xD043
    ctx.d[3] = uint32_t(int32_t(-1)); ctx.set_nz(ctx.d[3], 32); ctx.sr &= ~0x03u; // 0x00727A: MOVEQ
    ctx.pc = 0x00727Cu; m68k::step_one(ctx, bus, &rt); // op=0x1634
    if (m68k_cc(ctx, 0x7u)) goto L_0072A4; // 0x007280: Bcc
    ctx.pc = 0x007282u; m68k::step_one(ctx, bus, &rt); // op=0x5303
    ctx.pc = 0x007284u; m68k::step_one(ctx, bus, &rt); // op=0x0243
    ctx.pc = 0x007288u; m68k::step_one(ctx, bus, &rt); // op=0xEE5B
    ctx.pc = 0x00728Au; m68k::step_one(ctx, bus, &rt); // op=0xD844
    ctx.pc = 0x00728Cu; m68k::step_one(ctx, bus, &rt); // op=0x0244
    ctx.pc = 0x007290u; m68k::step_one(ctx, bus, &rt); // op=0x0245
    ctx.pc = 0x007294u; m68k::step_one(ctx, bus, &rt); // op=0xD644
    ctx.pc = 0x007296u; m68k::step_one(ctx, bus, &rt); // op=0xD645
    ctx.pc = 0x007298u; m68k::step_one(ctx, bus, &rt); // op=0x2043
    ctx.pc = 0x00729Au; m68k::step_one(ctx, bus, &rt); // op=0x3610
    ctx.pc = 0x00729Cu; m68k::step_one(ctx, bus, &rt); // op=0x0243
    ctx.pc = 0x0072A0u; m68k::step_one(ctx, bus, &rt); // op=0xE74B
    ctx.pc = 0x0072A2u; m68k::step_one(ctx, bus, &rt); // op=0xD2C3
L_0072A4:;
    // 0x0072A4: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_00725E(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_00725E:;
    ctx.pc = 0x00725Eu; m68k::step_one(ctx, bus, &rt); // op=0xD86B
    ctx.pc = 0x007262u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.pc = 0x007266u; m68k::step_one(ctx, bus, &rt); // op=0x3604
    ctx.pc = 0x007268u; m68k::step_one(ctx, bus, &rt); // op=0xE24B
    ctx.pc = 0x00726Au; m68k::step_one(ctx, bus, &rt); // op=0x0243
    ctx.pc = 0x00726Eu; m68k::step_one(ctx, bus, &rt); // op=0xE64D
    ctx.pc = 0x007270u; m68k::step_one(ctx, bus, &rt); // op=0x3005
    ctx.pc = 0x007272u; m68k::step_one(ctx, bus, &rt); // op=0xEA48
    ctx.pc = 0x007274u; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.pc = 0x007278u; m68k::step_one(ctx, bus, &rt); // op=0xD043
    ctx.d[3] = uint32_t(int32_t(-1)); ctx.set_nz(ctx.d[3], 32); ctx.sr &= ~0x03u; // 0x00727A: MOVEQ
    ctx.pc = 0x00727Cu; m68k::step_one(ctx, bus, &rt); // op=0x1634
    if (m68k_cc(ctx, 0x7u)) goto L_0072A4; // 0x007280: Bcc
    ctx.pc = 0x007282u; m68k::step_one(ctx, bus, &rt); // op=0x5303
    ctx.pc = 0x007284u; m68k::step_one(ctx, bus, &rt); // op=0x0243
    ctx.pc = 0x007288u; m68k::step_one(ctx, bus, &rt); // op=0xEE5B
    ctx.pc = 0x00728Au; m68k::step_one(ctx, bus, &rt); // op=0xD844
    ctx.pc = 0x00728Cu; m68k::step_one(ctx, bus, &rt); // op=0x0244
    ctx.pc = 0x007290u; m68k::step_one(ctx, bus, &rt); // op=0x0245
    ctx.pc = 0x007294u; m68k::step_one(ctx, bus, &rt); // op=0xD644
    ctx.pc = 0x007296u; m68k::step_one(ctx, bus, &rt); // op=0xD645
    ctx.pc = 0x007298u; m68k::step_one(ctx, bus, &rt); // op=0x2043
    ctx.pc = 0x00729Au; m68k::step_one(ctx, bus, &rt); // op=0x3610
    ctx.pc = 0x00729Cu; m68k::step_one(ctx, bus, &rt); // op=0x0243
    ctx.pc = 0x0072A0u; m68k::step_one(ctx, bus, &rt); // op=0xE74B
    ctx.pc = 0x0072A2u; m68k::step_one(ctx, bus, &rt); // op=0xD2C3
L_0072A4:;
    // 0x0072A4: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_0072A6(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_0072A6:;
    ctx.pc = 0x0072A6u; m68k::step_one(ctx, bus, &rt); // op=0xDA53
    ctx.pc = 0x0072A8u; m68k::step_one(ctx, bus, &rt); // op=0xD86B
    ctx.pc = 0x0072ACu; m68k::step_one(ctx, bus, &rt); // op=0x0244
    ctx.pc = 0x0072B0u; m68k::step_one(ctx, bus, &rt); // op=0x0245
    ctx.pc = 0x0072B4u; m68k::step_one(ctx, bus, &rt); // op=0xE94C
    ctx.pc = 0x0072B6u; m68k::step_one(ctx, bus, &rt); // op=0xE44D
    ctx.pc = 0x0072B8u; m68k::step_one(ctx, bus, &rt); // op=0xD845
    ctx.d[0] = uint32_t(int32_t(3)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0072BA: MOVEQ
    ctx.pc = 0x0072BCu; m68k::step_one(ctx, bus, &rt); // op=0x4840
    ctx.pc = 0x0072BEu; m68k::step_one(ctx, bus, &rt); // op=0x3004
    // 0x0072C0: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_0072A8(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_0072A8:;
    ctx.pc = 0x0072A8u; m68k::step_one(ctx, bus, &rt); // op=0xD86B
    ctx.pc = 0x0072ACu; m68k::step_one(ctx, bus, &rt); // op=0x0244
    ctx.pc = 0x0072B0u; m68k::step_one(ctx, bus, &rt); // op=0x0245
    ctx.pc = 0x0072B4u; m68k::step_one(ctx, bus, &rt); // op=0xE94C
    ctx.pc = 0x0072B6u; m68k::step_one(ctx, bus, &rt); // op=0xE44D
    ctx.pc = 0x0072B8u; m68k::step_one(ctx, bus, &rt); // op=0xD845
    ctx.d[0] = uint32_t(int32_t(3)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0072BA: MOVEQ
    ctx.pc = 0x0072BCu; m68k::step_one(ctx, bus, &rt); // op=0x4840
    ctx.pc = 0x0072BEu; m68k::step_one(ctx, bus, &rt); // op=0x3004
    // 0x0072C0: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_0072DE(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_0072DE:;
    ctx.pc = 0x0072DEu; m68k::step_one(ctx, bus, &rt); // op=0x4BF9
    ctx.pc = 0x0072E4u; m68k::step_one(ctx, bus, &rt); // op=0x4DF9
    ctx.pc = 0x0072EAu; m68k::step_one(ctx, bus, &rt); // op=0x47F8
    ctx.pc = 0x0072EEu; m68k::step_one(ctx, bus, &rt); // op=0x49F8
    ctx.pc = 0x0072F2u; m68k::step_one(ctx, bus, &rt); // op=0x343C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0072F8u); rt.call(0x00732Au); // 0x0072F6: BSR
    ctx.pc = 0x0072F8u; m68k::step_one(ctx, bus, &rt); // op=0x47F8
    ctx.pc = 0x0072FCu; m68k::step_one(ctx, bus, &rt); // op=0x49F8
    ctx.pc = 0x007300u; m68k::step_one(ctx, bus, &rt); // op=0x343C
    ctx.pc = 0x007304u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x7u)) goto L_007352; // 0x007308: Bcc
    ctx.pc = 0x00730Cu; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x7u)) goto L_00738C; // 0x007312: Bcc
    ctx.pc = 0x007316u; m68k::step_one(ctx, bus, &rt); // op=0x0C78
    if (m68k_cc(ctx, 0x7u)) goto L_0073BA; // 0x00731C: Bcc
    ctx.pc = 0x007320u; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x7u)) goto L_007352; // 0x007326: Bcc
    ctx.d[4] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x00732A: MOVEQ
    ctx.d[6] = uint32_t(int32_t(15)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x00732C: MOVEQ
L_00732E:;
    ctx.pc = 0x00732Eu; m68k::step_one(ctx, bus, &rt); // op=0x48E7
    ctx.d[5] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x007332: MOVEQ
    ctx.pc = 0x007334u; m68k::step_one(ctx, bus, &rt); // op=0x3204
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00733Au); rt.call(0x0072A6u); // 0x007336: BSR
    ctx.pc = 0x00733Au; m68k::step_one(ctx, bus, &rt); // op=0x3801
    ctx.d[5] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x00733C: MOVEQ
    ctx.d[6] = uint32_t(int32_t(31)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x00733E: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x007344u); rt.call(0x00715Cu); // 0x007340: BSR
    ctx.pc = 0x007344u; m68k::step_one(ctx, bus, &rt); // op=0x4CDF
    ctx.pc = 0x007348u; m68k::step_one(ctx, bus, &rt); // op=0x0644
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[6] & 0xFFFFu) - 1u; ctx.d[6] = (ctx.d[6] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00732E; } // 0x00734C: DBcc
    // 0x007350: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_007352:;
    ctx.d[4] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x007352: MOVEQ
    ctx.d[6] = uint32_t(int32_t(15)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x007354: MOVEQ
L_007356:;
    ctx.pc = 0x007356u; m68k::step_one(ctx, bus, &rt); // op=0x48E7
    ctx.pc = 0x00735Au; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.pc = 0x007360u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x007364u; m68k::step_one(ctx, bus, &rt); // op=0xD044
    ctx.pc = 0x007366u; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00736Eu); rt.call(0x0073ECu); // 0x00736A: BSR
    ctx.pc = 0x00736Eu; m68k::step_one(ctx, bus, &rt); // op=0x4CDF
    ctx.pc = 0x007372u; m68k::step_one(ctx, bus, &rt); // op=0x0644
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[6] & 0xFFFFu) - 1u; ctx.d[6] = (ctx.d[6] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_007356; } // 0x007376: DBcc
    // 0x00737A: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_00738C:;
    ctx.d[4] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x00738C: MOVEQ
    ctx.d[6] = uint32_t(int32_t(15)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x00738E: MOVEQ
L_007390:;
    ctx.pc = 0x007390u; m68k::step_one(ctx, bus, &rt); // op=0x48E7
    ctx.pc = 0x007394u; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.pc = 0x00739Au; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x00739Eu; m68k::step_one(ctx, bus, &rt); // op=0x0440
    ctx.pc = 0x0073A2u; m68k::step_one(ctx, bus, &rt); // op=0xD044
    ctx.pc = 0x0073A4u; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0073ACu); rt.call(0x0073ECu); // 0x0073A8: BSR
    ctx.pc = 0x0073ACu; m68k::step_one(ctx, bus, &rt); // op=0x4CDF
    ctx.pc = 0x0073B0u; m68k::step_one(ctx, bus, &rt); // op=0x0644
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[6] & 0xFFFFu) - 1u; ctx.d[6] = (ctx.d[6] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_007390; } // 0x0073B4: DBcc
    // 0x0073B8: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_0073BA:;
    ctx.d[4] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x0073BA: MOVEQ
    ctx.d[6] = uint32_t(int32_t(15)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x0073BC: MOVEQ
L_0073BE:;
    ctx.pc = 0x0073BEu; m68k::step_one(ctx, bus, &rt); // op=0x48E7
    ctx.pc = 0x0073C2u; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.pc = 0x0073C8u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x0073CCu; m68k::step_one(ctx, bus, &rt); // op=0xD044
    ctx.pc = 0x0073CEu; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0073D6u); rt.call(0x0073ECu); // 0x0073D2: BSR
    ctx.pc = 0x0073D6u; m68k::step_one(ctx, bus, &rt); // op=0x4CDF
    ctx.pc = 0x0073DAu; m68k::step_one(ctx, bus, &rt); // op=0x0644
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[6] & 0xFFFFu) - 1u; ctx.d[6] = (ctx.d[6] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_0073BE; } // 0x0073DE: DBcc
    // 0x0073E2: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_00732A(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_00732A:;
    ctx.d[4] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x00732A: MOVEQ
    ctx.d[6] = uint32_t(int32_t(15)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x00732C: MOVEQ
L_00732E:;
    ctx.pc = 0x00732Eu; m68k::step_one(ctx, bus, &rt); // op=0x48E7
    ctx.d[5] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x007332: MOVEQ
    ctx.pc = 0x007334u; m68k::step_one(ctx, bus, &rt); // op=0x3204
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00733Au); rt.call(0x0072A6u); // 0x007336: BSR
    ctx.pc = 0x00733Au; m68k::step_one(ctx, bus, &rt); // op=0x3801
    ctx.d[5] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x00733C: MOVEQ
    ctx.d[6] = uint32_t(int32_t(31)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x00733E: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x007344u); rt.call(0x00715Cu); // 0x007340: BSR
    ctx.pc = 0x007344u; m68k::step_one(ctx, bus, &rt); // op=0x4CDF
    ctx.pc = 0x007348u; m68k::step_one(ctx, bus, &rt); // op=0x0644
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[6] & 0xFFFFu) - 1u; ctx.d[6] = (ctx.d[6] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00732E; } // 0x00734C: DBcc
    // 0x007350: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_0073EC(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_0073EC:;
    ctx.pc = 0x0073ECu; m68k::step_one(ctx, bus, &rt); // op=0xE848
    ctx.pc = 0x0073EEu; m68k::step_one(ctx, bus, &rt); // op=0x1030
    ctx.pc = 0x0073F2u; m68k::step_one(ctx, bus, &rt); // op=0x367B
    if (m68k_cc(ctx, 0x7u)) goto L_00740C; // 0x0073F6: Bcc
    ctx.d[5] = uint32_t(int32_t(-16)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x0073F8: MOVEQ
    ctx.pc = 0x0073FAu; m68k::step_one(ctx, bus, &rt); // op=0x48E7
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x007402u); rt.call(0x0072A6u); // 0x0073FE: BSR
    ctx.pc = 0x007402u; m68k::step_one(ctx, bus, &rt); // op=0x4CDF
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00740Au); rt.call(0x00715Au); // 0x007406: BSR
    goto L_007420; // 0x00740A: BRA
L_00740C:;
    ctx.d[5] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x00740C: MOVEQ
    ctx.pc = 0x00740Eu; m68k::step_one(ctx, bus, &rt); // op=0x48E7
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x007416u); rt.call(0x0072A8u); // 0x007412: BSR
    ctx.pc = 0x007416u; m68k::step_one(ctx, bus, &rt); // op=0x4CDF
    ctx.d[6] = uint32_t(int32_t(31)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x00741A: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x007420u); rt.call(0x007186u); // 0x00741C: BSR
L_007420:;
    // 0x007420: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_007422(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_007422:;
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x007422: MOVEQ
    ctx.pc = 0x007424u; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x007428u; m68k::step_one(ctx, bus, &rt); // op=0xE948
    ctx.pc = 0x00742Au; m68k::step_one(ctx, bus, &rt); // op=0x45F9
    ctx.pc = 0x007430u; m68k::step_one(ctx, bus, &rt); // op=0x45F2
    ctx.pc = 0x007434u; m68k::step_one(ctx, bus, &rt); // op=0x2F0A
    ctx.pc = 0x007436u; m68k::step_one(ctx, bus, &rt); // op=0x588A
    ctx.pc = 0x007438u; m68k::step_one(ctx, bus, &rt); // op=0x205A
    ctx.pc = 0x00743Au; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.pc = 0x00743Eu; m68k::step_one(ctx, bus, &rt); // op=0x303C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x007446u); rt.call(0x001716u); // 0x007442: BSR
    ctx.pc = 0x007446u; m68k::step_one(ctx, bus, &rt); // op=0x205A
    ctx.pc = 0x007448u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x007452u); rt.call(0x001894u); // 0x00744E: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x007456u); rt.call(0x00748Eu); // 0x007452: BSR
    ctx.pc = 0x007456u; m68k::step_one(ctx, bus, &rt); // op=0x301A
    ctx.pc = 0x007458u; m68k::step_one(ctx, bus, &rt); // op=0x3012
    ctx.pc = 0x00745Au; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.pc = 0x00745Eu; m68k::step_one(ctx, bus, &rt); // op=0x0C78
    if (m68k_cc(ctx, 0x6u)) goto L_007468; // 0x007464: Bcc
    ctx.d[0] = uint32_t(int32_t(12)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x007466: MOVEQ
L_007468:;
    ctx.pc = 0x007468u; m68k::step_one(ctx, bus, &rt); // op=0x0C78
    if (m68k_cc(ctx, 0x7u)) goto L_007478; // 0x00746E: Bcc
    ctx.pc = 0x007470u; m68k::step_one(ctx, bus, &rt); // op=0x0C78
    if (m68k_cc(ctx, 0x6u)) goto L_00747A; // 0x007476: Bcc
L_007478:;
    ctx.d[0] = uint32_t(int32_t(14)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x007478: MOVEQ
L_00747A:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00747Eu); rt.call(0x0020D0u); // 0x00747A: BSR
    ctx.pc = 0x00747Eu; m68k::step_one(ctx, bus, &rt); // op=0x245F
    ctx.pc = 0x007480u; m68k::step_one(ctx, bus, &rt); // op=0x584A
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x007482: MOVEQ
    ctx.pc = 0x007484u; m68k::step_one(ctx, bus, &rt); // op=0x1012
    if (m68k_cc(ctx, 0x7u)) goto L_00748C; // 0x007486: Bcc
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00748Cu); rt.call(0x001578u); // 0x007488: BSR
L_00748C:;
    // 0x00748C: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_00748E(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_00748E:;
    ctx.pc = 0x00748Eu; m68k::step_one(ctx, bus, &rt); // op=0x47F8
    ctx.pc = 0x007492u; m68k::step_one(ctx, bus, &rt); // op=0x323C
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x007496: MOVEQ
L_007498:;
    ctx.pc = 0x007498u; m68k::step_one(ctx, bus, &rt); // op=0x26C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_007498; } // 0x00749A: DBcc
    ctx.pc = 0x00749Eu; m68k::step_one(ctx, bus, &rt); // op=0x47F8
    ctx.d[1] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x0074A2: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x0074A8u); rt.call(0x0074AEu); // 0x0074A4: BSR
    ctx.pc = 0x0074A8u; m68k::step_one(ctx, bus, &rt); // op=0x47F8
    ctx.d[1] = uint32_t(int32_t(2)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x0074AC: MOVEQ
    ctx.pc = 0x0074AEu; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x0074B2u; m68k::step_one(ctx, bus, &rt); // op=0xED08
    ctx.pc = 0x0074B4u; m68k::step_one(ctx, bus, &rt); // op=0xEA48
    ctx.pc = 0x0074B6u; m68k::step_one(ctx, bus, &rt); // op=0x3400
    ctx.pc = 0x0074B8u; m68k::step_one(ctx, bus, &rt); // op=0xD040
    ctx.pc = 0x0074BAu; m68k::step_one(ctx, bus, &rt); // op=0xD042
    ctx.pc = 0x0074BCu; m68k::step_one(ctx, bus, &rt); // op=0xD041
    ctx.pc = 0x0074BEu; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x0074C4u; m68k::step_one(ctx, bus, &rt); // op=0x3031
    ctx.pc = 0x0074C8u; m68k::step_one(ctx, bus, &rt); // op=0x43F1
    ctx.d[1] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x0074CC: MOVEQ
    ctx.pc = 0x0074CEu; m68k::step_one(ctx, bus, &rt); // op=0x3401
    ctx.pc = 0x0074D0u; m68k::step_one(ctx, bus, &rt); // op=0x1219
    ctx.pc = 0x0074D2u; m68k::step_one(ctx, bus, &rt); // op=0x1419
L_0074D4:;
    ctx.pc = 0x0074D4u; m68k::step_one(ctx, bus, &rt); // op=0x3001
    ctx.pc = 0x0074D6u; m68k::step_one(ctx, bus, &rt); // op=0x204B
L_0074D8:;
    ctx.pc = 0x0074D8u; m68k::step_one(ctx, bus, &rt); // op=0x10D9
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[0] & 0xFFFFu) - 1u; ctx.d[0] = (ctx.d[0] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_0074D8; } // 0x0074DA: DBcc
    ctx.pc = 0x0074DEu; m68k::step_one(ctx, bus, &rt); // op=0x47EB
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[2] & 0xFFFFu) - 1u; ctx.d[2] = (ctx.d[2] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_0074D4; } // 0x0074E2: DBcc
    // 0x0074E6: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_0074AE(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_0074AE:;
    ctx.pc = 0x0074AEu; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x0074B2u; m68k::step_one(ctx, bus, &rt); // op=0xED08
    ctx.pc = 0x0074B4u; m68k::step_one(ctx, bus, &rt); // op=0xEA48
    ctx.pc = 0x0074B6u; m68k::step_one(ctx, bus, &rt); // op=0x3400
    ctx.pc = 0x0074B8u; m68k::step_one(ctx, bus, &rt); // op=0xD040
    ctx.pc = 0x0074BAu; m68k::step_one(ctx, bus, &rt); // op=0xD042
    ctx.pc = 0x0074BCu; m68k::step_one(ctx, bus, &rt); // op=0xD041
    ctx.pc = 0x0074BEu; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x0074C4u; m68k::step_one(ctx, bus, &rt); // op=0x3031
    ctx.pc = 0x0074C8u; m68k::step_one(ctx, bus, &rt); // op=0x43F1
    ctx.d[1] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x0074CC: MOVEQ
    ctx.pc = 0x0074CEu; m68k::step_one(ctx, bus, &rt); // op=0x3401
    ctx.pc = 0x0074D0u; m68k::step_one(ctx, bus, &rt); // op=0x1219
    ctx.pc = 0x0074D2u; m68k::step_one(ctx, bus, &rt); // op=0x1419
L_0074D4:;
    ctx.pc = 0x0074D4u; m68k::step_one(ctx, bus, &rt); // op=0x3001
    ctx.pc = 0x0074D6u; m68k::step_one(ctx, bus, &rt); // op=0x204B
L_0074D8:;
    ctx.pc = 0x0074D8u; m68k::step_one(ctx, bus, &rt); // op=0x10D9
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[0] & 0xFFFFu) - 1u; ctx.d[0] = (ctx.d[0] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_0074D8; } // 0x0074DA: DBcc
    ctx.pc = 0x0074DEu; m68k::step_one(ctx, bus, &rt); // op=0x47EB
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[2] & 0xFFFFu) - 1u; ctx.d[2] = (ctx.d[2] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_0074D4; } // 0x0074E2: DBcc
    // 0x0074E6: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_0074E8(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_0074E8:;
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x0074E8: MOVEQ
    ctx.pc = 0x0074EAu; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x0074EEu; m68k::step_one(ctx, bus, &rt); // op=0xD040
    ctx.pc = 0x0074F0u; m68k::step_one(ctx, bus, &rt); // op=0x303B
    ctx.pc = 0x0074F4u; m68k::step_one(ctx, bus, &rt);  // 0x0074F4: jump table
    ctx.d[1] = uint32_t(int32_t(2)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x0074F8: MOVEQ
    ctx.pc = 0x0074FAu; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x0074FEu; m68k::step_one(ctx, bus, &rt); // op=0x9078
    if (m68k_cc(ctx, 0x7u)) goto L_007526; // 0x007502: Bcc
    if (m68k_cc(ctx, 0x4u)) goto L_007528; // 0x007504: Bcc
    ctx.pc = 0x007506u; m68k::step_one(ctx, bus, &rt); // op=0x4441
    ctx.pc = 0x007508u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x00750Cu; m68k::step_one(ctx, bus, &rt); // op=0xB078
    if (m68k_cc(ctx, 0x3u)) goto L_00751C; // 0x007510: Bcc
    ctx.pc = 0x007512u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
    ctx.pc = 0x007516u; m68k::step_one(ctx, bus, &rt); // op=0x0278
L_00751C:;
    ctx.pc = 0x00751Cu; m68k::step_one(ctx, bus, &rt); // op=0xD378
    ctx.pc = 0x007520u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
L_007526:;
    // 0x007526: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_007528:;
    ctx.pc = 0x007528u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x00752Cu; m68k::step_one(ctx, bus, &rt); // op=0x5040
    ctx.pc = 0x00752Eu; m68k::step_one(ctx, bus, &rt); // op=0xB078
    if (m68k_cc(ctx, 0x5u)) goto L_007540; // 0x007532: Bcc
    ctx.pc = 0x007534u; m68k::step_one(ctx, bus, &rt); // op=0x0838
    if (m68k_cc(ctx, 0x7u)) goto L_007540; // 0x00753A: Bcc
    ctx.pc = 0x00753Cu; m68k::step_one(ctx, bus, &rt); // op=0xD241
    ctx.pc = 0x00753Eu; m68k::step_one(ctx, bus, &rt); // op=0xD241
L_007540:;
    ctx.pc = 0x007540u; m68k::step_one(ctx, bus, &rt); // op=0xD378
    ctx.pc = 0x007544u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    // 0x00754A: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_00754C(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_00754C:;
    ctx.pc = 0x00754Cu; m68k::step_one(ctx, bus, &rt); // op=0x000E
    ctx.pc = 0x007550u; m68k::step_one(ctx, bus, &rt); // op=0x01BA
    ctx.pc = 0x007554u; m68k::step_one(ctx, bus, &rt); // op=0x0392
    ctx.pc = 0x007556u; m68k::step_one(ctx, bus, &rt); // op=0x0434
    ctx.pc = 0x00755Cu; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x007560u; m68k::step_one(ctx, bus, &rt); // op=0xD040
    ctx.pc = 0x007562u; m68k::step_one(ctx, bus, &rt); // op=0x303B
    ctx.pc = 0x007566u; m68k::step_one(ctx, bus, &rt); rt.call(ctx.pc); return; // 0x007566: jump table
}

void sub_00756A(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_00756A:;
    ctx.pc = 0x00756Au; m68k::step_one(ctx, bus, &rt); // op=0x0006
    ctx.pc = 0x00756Eu; m68k::step_one(ctx, bus, &rt); // op=0x004E
    ctx.pc = 0x007572u; m68k::step_one(ctx, bus, &rt); // op=0x0300
    ctx.pc = 0x007574u; m68k::step_one(ctx, bus, &rt); // op=0xF726
    ctx.pc = 0x007576u; m68k::step_one(ctx, bus, &rt); // op=0x0C78
    if (m68k_cc(ctx, 0x5u)) goto L_007584; // 0x00757C: Bcc
    ctx.pc = 0x00757Eu; m68k::step_one(ctx, bus, &rt); // op=0x31FC
L_007584:;
    // 0x007584: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_00DAE8(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_00DAE8:;
    ctx.pc = 0x00DAE8u; m68k::step_one(ctx, bus, &rt); // op=0x41F8
    ctx.d[7] = uint32_t(int32_t(127)); ctx.set_nz(ctx.d[7], 32); ctx.sr &= ~0x03u; // 0x00DAEC: MOVEQ
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x00DAEE: MOVEQ
    ctx.pc = 0x00DAF0u; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x4u)) goto L_00DB12; // 0x00DAF6: Bcc
L_00DAF8:;
    ctx.pc = 0x00DAF8u; m68k::step_one(ctx, bus, &rt); // op=0x1010
    if (m68k_cc(ctx, 0x7u)) goto L_00DB08; // 0x00DAFA: Bcc
    ctx.pc = 0x00DAFCu; m68k::step_one(ctx, bus, &rt); // op=0xD040
    ctx.pc = 0x00DAFEu; m68k::step_one(ctx, bus, &rt); // op=0xD040
    ctx.pc = 0x00DB00u; m68k::step_one(ctx, bus, &rt); // op=0x227B
    ctx.pc = 0x00DB04u; m68k::step_one(ctx, bus, &rt);  // 0x00DB04: indirect
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x00DB06: MOVEQ
L_00DB08:;
    ctx.pc = 0x00DB08u; m68k::step_one(ctx, bus, &rt); // op=0x41E8
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[7] & 0xFFFFu) - 1u; ctx.d[7] = (ctx.d[7] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00DAF8; } // 0x00DB0C: DBcc
    // 0x00DB10: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_00DB12:;
    ctx.d[7] = uint32_t(int32_t(31)); ctx.set_nz(ctx.d[7], 32); ctx.sr &= ~0x03u; // 0x00DB12: MOVEQ
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00DB16u); rt.call(0x00DAF8u); // 0x00DB14: BSR
    ctx.d[7] = uint32_t(int32_t(95)); ctx.set_nz(ctx.d[7], 32); ctx.sr &= ~0x03u; // 0x00DB16: MOVEQ
L_00DB18:;
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x00DB18: MOVEQ
    ctx.pc = 0x00DB1Au; m68k::step_one(ctx, bus, &rt); // op=0x1010
    if (m68k_cc(ctx, 0x7u)) goto L_00DB28; // 0x00DB1C: Bcc
    ctx.pc = 0x00DB1Eu; m68k::step_one(ctx, bus, &rt); // op=0x4A28
    if (m68k_cc(ctx, 0xAu)) goto L_00DB28; // 0x00DB22: Bcc
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00DB28u); rt.call(0x00DDB8u); // 0x00DB24: BSR
L_00DB28:;
    ctx.pc = 0x00DB28u; m68k::step_one(ctx, bus, &rt); // op=0x41E8
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[7] & 0xFFFFu) - 1u; ctx.d[7] = (ctx.d[7] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00DB18; } // 0x00DB2C: DBcc
    // 0x00DB30: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_00DAF8(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_00DAF8:;
    ctx.pc = 0x00DAF8u; m68k::step_one(ctx, bus, &rt); // op=0x1010
    if (m68k_cc(ctx, 0x7u)) goto L_00DB08; // 0x00DAFA: Bcc
    ctx.pc = 0x00DAFCu; m68k::step_one(ctx, bus, &rt); // op=0xD040
    ctx.pc = 0x00DAFEu; m68k::step_one(ctx, bus, &rt); // op=0xD040
    ctx.pc = 0x00DB00u; m68k::step_one(ctx, bus, &rt); // op=0x227B
    ctx.pc = 0x00DB04u; m68k::step_one(ctx, bus, &rt);  // 0x00DB04: indirect
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x00DB06: MOVEQ
L_00DB08:;
    ctx.pc = 0x00DB08u; m68k::step_one(ctx, bus, &rt); // op=0x41E8
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[7] & 0xFFFFu) - 1u; ctx.d[7] = (ctx.d[7] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00DAF8; } // 0x00DB0C: DBcc
    // 0x00DB10: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_00DDB8(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_00DDB8:;
    ctx.pc = 0x00DDB8u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.pc = 0x00DDBCu; m68k::step_one(ctx, bus, &rt); // op=0x3028
    ctx.pc = 0x00DDC0u; m68k::step_one(ctx, bus, &rt); // op=0xE248
    ctx.pc = 0x00DDC2u; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.pc = 0x00DDC6u; m68k::step_one(ctx, bus, &rt); // op=0xD2C0
    ctx.pc = 0x00DDC8u; m68k::step_one(ctx, bus, &rt); // op=0x0C51
    if (m68k_cc(ctx, 0x4u)) goto L_00DDD4; // 0x00DDCC: Bcc
    ctx.pc = 0x00DDCEu; m68k::step_one(ctx, bus, &rt); // op=0x5451
    ctx.pc = 0x00DDD0u; m68k::step_one(ctx, bus, &rt); // op=0xD2D1
    ctx.pc = 0x00DDD2u; m68k::step_one(ctx, bus, &rt); // op=0x3288
L_00DDD4:;
    // 0x00DDD4: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_00DE12(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_00DE12:;
    ctx.pc = 0x00DE12u; m68k::step_one(ctx, bus, &rt); // op=0x45F8
    ctx.d[5] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x00DE16: MOVEQ
    ctx.pc = 0x00DE18u; m68k::step_one(ctx, bus, &rt); // op=0x49F8
    ctx.d[7] = uint32_t(int32_t(7)); ctx.set_nz(ctx.d[7], 32); ctx.sr &= ~0x03u; // 0x00DE1C: MOVEQ
L_00DE1E:;
    ctx.pc = 0x00DE1Eu; m68k::step_one(ctx, bus, &rt); // op=0x4A54
    if (m68k_cc(ctx, 0x7u)) goto L_00DEE2; // 0x00DE20: Bcc
    ctx.d[6] = uint32_t(int32_t(2)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x00DE24: MOVEQ
L_00DE26:;
    ctx.pc = 0x00DE26u; m68k::step_one(ctx, bus, &rt); // op=0x3074
    ctx.pc = 0x00DE2Au; m68k::step_one(ctx, bus, &rt); // op=0x4A10
    if (m68k_cc(ctx, 0x7u)) goto L_00DEDA; // 0x00DE2C: Bcc
    ctx.pc = 0x00DE30u; m68k::step_one(ctx, bus, &rt); // op=0x08A8
    ctx.pc = 0x00DE36u; m68k::step_one(ctx, bus, &rt); // op=0x1028
    ctx.pc = 0x00DE3Au; m68k::step_one(ctx, bus, &rt); // op=0x1800
    ctx.pc = 0x00DE3Cu; m68k::step_one(ctx, bus, &rt); // op=0x0240
    if (m68k_cc(ctx, 0x7u)) goto L_00DE92; // 0x00DE40: Bcc
    ctx.pc = 0x00DE42u; m68k::step_one(ctx, bus, &rt); // op=0x227B
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x00DE46: MOVEQ
    ctx.pc = 0x00DE48u; m68k::step_one(ctx, bus, &rt); // op=0x1028
    ctx.pc = 0x00DE4Cu; m68k::step_one(ctx, bus, &rt); // op=0x3628
    ctx.pc = 0x00DE50u; m68k::step_one(ctx, bus, &rt); // op=0x9651
    ctx.pc = 0x00DE52u; m68k::step_one(ctx, bus, &rt); // op=0x3203
    ctx.pc = 0x00DE54u; m68k::step_one(ctx, bus, &rt); // op=0xD240
    if (m68k_cc(ctx, 0xBu)) goto L_00DEDA; // 0x00DE56: Bcc
    ctx.pc = 0x00DE5Au; m68k::step_one(ctx, bus, &rt); // op=0x3203
    ctx.pc = 0x00DE5Cu; m68k::step_one(ctx, bus, &rt); // op=0x9240
    ctx.pc = 0x00DE5Eu; m68k::step_one(ctx, bus, &rt); // op=0x0C41
    if (m68k_cc(ctx, 0xCu)) goto L_00DEDA; // 0x00DE62: Bcc
    ctx.pc = 0x00DE64u; m68k::step_one(ctx, bus, &rt); // op=0x0643
    ctx.pc = 0x00DE68u; m68k::step_one(ctx, bus, &rt); // op=0x0804
    if (m68k_cc(ctx, 0x7u)) goto L_00DE9C; // 0x00DE6C: Bcc
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x00DE6E: MOVEQ
    ctx.pc = 0x00DE70u; m68k::step_one(ctx, bus, &rt); // op=0x1028
    ctx.pc = 0x00DE74u; m68k::step_one(ctx, bus, &rt); // op=0x3428
    ctx.pc = 0x00DE78u; m68k::step_one(ctx, bus, &rt); // op=0x9469
    ctx.pc = 0x00DE7Cu; m68k::step_one(ctx, bus, &rt); // op=0x3202
    ctx.pc = 0x00DE7Eu; m68k::step_one(ctx, bus, &rt); // op=0xD240
    if (m68k_cc(ctx, 0xBu)) goto L_00DEDA; // 0x00DE80: Bcc
    ctx.pc = 0x00DE82u; m68k::step_one(ctx, bus, &rt); // op=0x3202
    ctx.pc = 0x00DE84u; m68k::step_one(ctx, bus, &rt); // op=0x9240
    ctx.pc = 0x00DE86u; m68k::step_one(ctx, bus, &rt); // op=0x0C41
    if (m68k_cc(ctx, 0xCu)) goto L_00DEDA; // 0x00DE8A: Bcc
    ctx.pc = 0x00DE8Cu; m68k::step_one(ctx, bus, &rt); // op=0x0642
    goto L_00DEB4; // 0x00DE90: BRA
L_00DE92:;
    ctx.pc = 0x00DE92u; m68k::step_one(ctx, bus, &rt); // op=0x3428
    ctx.pc = 0x00DE96u; m68k::step_one(ctx, bus, &rt); // op=0x3628
    goto L_00DEB4; // 0x00DE9A: BRA
L_00DE9C:;
    ctx.pc = 0x00DE9Cu; m68k::step_one(ctx, bus, &rt); // op=0x3428
    ctx.pc = 0x00DEA0u; m68k::step_one(ctx, bus, &rt); // op=0x9469
    ctx.pc = 0x00DEA4u; m68k::step_one(ctx, bus, &rt); // op=0x0642
    ctx.pc = 0x00DEA8u; m68k::step_one(ctx, bus, &rt); // op=0x0C42
    if (m68k_cc(ctx, 0x5u)) goto L_00DEDA; // 0x00DEAC: Bcc
    ctx.pc = 0x00DEAEu; m68k::step_one(ctx, bus, &rt); // op=0x0C42
    if (m68k_cc(ctx, 0x4u)) goto L_00DEDA; // 0x00DEB2: Bcc
L_00DEB4:;
    ctx.pc = 0x00DEB4u; m68k::step_one(ctx, bus, &rt); // op=0x2268
    ctx.d[1] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x00DEB8: MOVEQ
    ctx.pc = 0x00DEBAu; m68k::step_one(ctx, bus, &rt); // op=0x0804
    if (m68k_cc(ctx, 0x6u)) goto L_00DED0; // 0x00DEBE: Bcc
    ctx.pc = 0x00DEC0u; m68k::step_one(ctx, bus, &rt); // op=0x1228
    ctx.pc = 0x00DEC4u; m68k::step_one(ctx, bus, &rt); // op=0xD201
    ctx.pc = 0x00DEC6u; m68k::step_one(ctx, bus, &rt); // op=0xD2F1
    ctx.pc = 0x00DECAu; m68k::step_one(ctx, bus, &rt); // op=0x1219
    ctx.pc = 0x00DECCu; m68k::step_one(ctx, bus, &rt); // op=0x5301
    if (m68k_cc(ctx, 0xBu)) goto L_00DED4; // 0x00DECE: Bcc
L_00DED0:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00DED4u); rt.call(0x00DF04u); // 0x00DED0: BSR
L_00DED4:;
    ctx.pc = 0x00DED4u; m68k::step_one(ctx, bus, &rt); // op=0x08E8
L_00DEDA:;
    ctx.pc = 0x00DEDAu; m68k::step_one(ctx, bus, &rt); // op=0x5446
    ctx.pc = 0x00DEDCu; m68k::step_one(ctx, bus, &rt); // op=0x5554
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_00DE26; } // 0x00DEDE: Bcc
L_00DEE2:;
    ctx.pc = 0x00DEE2u; m68k::step_one(ctx, bus, &rt); // op=0x49EC
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[7] & 0xFFFFu) - 1u; ctx.d[7] = (ctx.d[7] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00DE1E; } // 0x00DEE6: DBcc
    ctx.pc = 0x00DEEAu; m68k::step_one(ctx, bus, &rt); // op=0x11C5
    ctx.pc = 0x00DEEEu; m68k::step_one(ctx, bus, &rt); // op=0x0C05
    if (m68k_cc(ctx, 0x7u)) goto L_00DEFC; // 0x00DEF2: Bcc
    ctx.pc = 0x00DEF4u; m68k::step_one(ctx, bus, &rt); // op=0x24BC
    // 0x00DEFA: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_00DEFC:;
    ctx.pc = 0x00DEFCu; m68k::step_one(ctx, bus, &rt); // op=0x157C
    // 0x00DF02: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_00DF04(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_00DF04:;
    ctx.pc = 0x00DF04u; m68k::step_one(ctx, bus, &rt); // op=0x3668
    ctx.pc = 0x00DF08u; m68k::step_one(ctx, bus, &rt); // op=0x0804
    if (m68k_cc(ctx, 0x6u)) goto L_00DF4A; // 0x00DF0C: Bcc
    ctx.pc = 0x00DF0Eu; m68k::step_one(ctx, bus, &rt); // op=0x0804
    if (m68k_cc(ctx, 0x6u)) goto L_00DF98; // 0x00DF12: Bcc
L_00DF16:;
    ctx.pc = 0x00DF16u; m68k::step_one(ctx, bus, &rt); // op=0x0C05
    if (m68k_cc(ctx, 0x7u)) goto L_00DF48; // 0x00DF1A: Bcc
    ctx.pc = 0x00DF1Cu; m68k::step_one(ctx, bus, &rt); // op=0x1019
    ctx.pc = 0x00DF1Eu; m68k::step_one(ctx, bus, &rt); // op=0x4880
    ctx.pc = 0x00DF20u; m68k::step_one(ctx, bus, &rt); // op=0xD042
    ctx.pc = 0x00DF22u; m68k::step_one(ctx, bus, &rt); // op=0x34C0
    ctx.pc = 0x00DF24u; m68k::step_one(ctx, bus, &rt); // op=0x14D9
    ctx.pc = 0x00DF26u; m68k::step_one(ctx, bus, &rt); // op=0x5205
    ctx.pc = 0x00DF28u; m68k::step_one(ctx, bus, &rt); // op=0x14C5
    ctx.pc = 0x00DF2Au; m68k::step_one(ctx, bus, &rt); // op=0x1019
    ctx.pc = 0x00DF2Cu; m68k::step_one(ctx, bus, &rt); // op=0xE148
    ctx.pc = 0x00DF2Eu; m68k::step_one(ctx, bus, &rt); // op=0x1019
    ctx.pc = 0x00DF30u; m68k::step_one(ctx, bus, &rt); // op=0xD04B
    ctx.pc = 0x00DF32u; m68k::step_one(ctx, bus, &rt); // op=0x34C0
    ctx.pc = 0x00DF34u; m68k::step_one(ctx, bus, &rt); // op=0x1019
    ctx.pc = 0x00DF36u; m68k::step_one(ctx, bus, &rt); // op=0x4880
    ctx.pc = 0x00DF38u; m68k::step_one(ctx, bus, &rt); // op=0xD043
    ctx.pc = 0x00DF3Au; m68k::step_one(ctx, bus, &rt); // op=0x0240
    if (m68k_cc(ctx, 0x6u)) goto L_00DF42; // 0x00DF3E: Bcc
    ctx.pc = 0x00DF40u; m68k::step_one(ctx, bus, &rt); // op=0x5240
L_00DF42:;
    ctx.pc = 0x00DF42u; m68k::step_one(ctx, bus, &rt); // op=0x34C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00DF16; } // 0x00DF44: DBcc
L_00DF48:;
    // 0x00DF48: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_00DF4A:;
    ctx.pc = 0x00DF4Au; m68k::step_one(ctx, bus, &rt); // op=0x0804
    if (m68k_cc(ctx, 0x6u)) goto L_00DFDE; // 0x00DF4E: Bcc
L_00DF52:;
    ctx.pc = 0x00DF52u; m68k::step_one(ctx, bus, &rt); // op=0x0C05
    if (m68k_cc(ctx, 0x7u)) goto L_00DF96; // 0x00DF56: Bcc
    ctx.pc = 0x00DF58u; m68k::step_one(ctx, bus, &rt); // op=0x1019
    ctx.pc = 0x00DF5Au; m68k::step_one(ctx, bus, &rt); // op=0x4880
    ctx.pc = 0x00DF5Cu; m68k::step_one(ctx, bus, &rt); // op=0xD042
    ctx.pc = 0x00DF5Eu; m68k::step_one(ctx, bus, &rt); // op=0x34C0
    ctx.pc = 0x00DF60u; m68k::step_one(ctx, bus, &rt); // op=0x1819
    ctx.pc = 0x00DF62u; m68k::step_one(ctx, bus, &rt); // op=0x14C4
    ctx.pc = 0x00DF64u; m68k::step_one(ctx, bus, &rt); // op=0x5205
    ctx.pc = 0x00DF66u; m68k::step_one(ctx, bus, &rt); // op=0x14C5
    ctx.pc = 0x00DF68u; m68k::step_one(ctx, bus, &rt); // op=0x1019
    ctx.pc = 0x00DF6Au; m68k::step_one(ctx, bus, &rt); // op=0xE148
    ctx.pc = 0x00DF6Cu; m68k::step_one(ctx, bus, &rt); // op=0x1019
    ctx.pc = 0x00DF6Eu; m68k::step_one(ctx, bus, &rt); // op=0xD04B
    ctx.pc = 0x00DF70u; m68k::step_one(ctx, bus, &rt); // op=0x0A40
    ctx.pc = 0x00DF74u; m68k::step_one(ctx, bus, &rt); // op=0x34C0
    ctx.pc = 0x00DF76u; m68k::step_one(ctx, bus, &rt); // op=0x1019
    ctx.pc = 0x00DF78u; m68k::step_one(ctx, bus, &rt); // op=0x4880
    ctx.pc = 0x00DF7Au; m68k::step_one(ctx, bus, &rt); // op=0x4440
    ctx.pc = 0x00DF7Cu; m68k::step_one(ctx, bus, &rt); // op=0xD804
    ctx.pc = 0x00DF7Eu; m68k::step_one(ctx, bus, &rt); // op=0x0244
    ctx.pc = 0x00DF82u; m68k::step_one(ctx, bus, &rt); // op=0x5044
    ctx.pc = 0x00DF84u; m68k::step_one(ctx, bus, &rt); // op=0x9044
    ctx.pc = 0x00DF86u; m68k::step_one(ctx, bus, &rt); // op=0xD043
    ctx.pc = 0x00DF88u; m68k::step_one(ctx, bus, &rt); // op=0x0240
    if (m68k_cc(ctx, 0x6u)) goto L_00DF90; // 0x00DF8C: Bcc
    ctx.pc = 0x00DF8Eu; m68k::step_one(ctx, bus, &rt); // op=0x5240
L_00DF90:;
    ctx.pc = 0x00DF90u; m68k::step_one(ctx, bus, &rt); // op=0x34C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00DF52; } // 0x00DF92: DBcc
L_00DF96:;
    // 0x00DF96: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_00DF98:;
    ctx.pc = 0x00DF98u; m68k::step_one(ctx, bus, &rt); // op=0x0C05
    if (m68k_cc(ctx, 0x7u)) goto L_00DFDC; // 0x00DF9C: Bcc
    ctx.pc = 0x00DF9Eu; m68k::step_one(ctx, bus, &rt); // op=0x1019
    ctx.pc = 0x00DFA0u; m68k::step_one(ctx, bus, &rt); // op=0x1811
    ctx.pc = 0x00DFA2u; m68k::step_one(ctx, bus, &rt); // op=0x4880
    ctx.pc = 0x00DFA4u; m68k::step_one(ctx, bus, &rt); // op=0x4440
    ctx.pc = 0x00DFA6u; m68k::step_one(ctx, bus, &rt); // op=0xE70C
    ctx.pc = 0x00DFA8u; m68k::step_one(ctx, bus, &rt); // op=0x0244
    ctx.pc = 0x00DFACu; m68k::step_one(ctx, bus, &rt); // op=0x5044
    ctx.pc = 0x00DFAEu; m68k::step_one(ctx, bus, &rt); // op=0x9044
    ctx.pc = 0x00DFB0u; m68k::step_one(ctx, bus, &rt); // op=0xD042
    ctx.pc = 0x00DFB2u; m68k::step_one(ctx, bus, &rt); // op=0x34C0
    ctx.pc = 0x00DFB4u; m68k::step_one(ctx, bus, &rt); // op=0x14D9
    ctx.pc = 0x00DFB6u; m68k::step_one(ctx, bus, &rt); // op=0x5205
    ctx.pc = 0x00DFB8u; m68k::step_one(ctx, bus, &rt); // op=0x14C5
    ctx.pc = 0x00DFBAu; m68k::step_one(ctx, bus, &rt); // op=0x1019
    ctx.pc = 0x00DFBCu; m68k::step_one(ctx, bus, &rt); // op=0xE148
    ctx.pc = 0x00DFBEu; m68k::step_one(ctx, bus, &rt); // op=0x1019
    ctx.pc = 0x00DFC0u; m68k::step_one(ctx, bus, &rt); // op=0xD04B
    ctx.pc = 0x00DFC2u; m68k::step_one(ctx, bus, &rt); // op=0x0A40
    ctx.pc = 0x00DFC6u; m68k::step_one(ctx, bus, &rt); // op=0x34C0
    ctx.pc = 0x00DFC8u; m68k::step_one(ctx, bus, &rt); // op=0x1019
    ctx.pc = 0x00DFCAu; m68k::step_one(ctx, bus, &rt); // op=0x4880
    ctx.pc = 0x00DFCCu; m68k::step_one(ctx, bus, &rt); // op=0xD043
    ctx.pc = 0x00DFCEu; m68k::step_one(ctx, bus, &rt); // op=0x0240
    if (m68k_cc(ctx, 0x6u)) goto L_00DFD6; // 0x00DFD2: Bcc
    ctx.pc = 0x00DFD4u; m68k::step_one(ctx, bus, &rt); // op=0x5240
L_00DFD6:;
    ctx.pc = 0x00DFD6u; m68k::step_one(ctx, bus, &rt); // op=0x34C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00DF98; } // 0x00DFD8: DBcc
L_00DFDC:;
    // 0x00DFDC: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_00DFDE:;
    ctx.pc = 0x00DFDEu; m68k::step_one(ctx, bus, &rt); // op=0x0C05
    if (m68k_cc(ctx, 0x7u)) goto L_00E030; // 0x00DFE2: Bcc
    ctx.pc = 0x00DFE4u; m68k::step_one(ctx, bus, &rt); // op=0x1019
    ctx.pc = 0x00DFE6u; m68k::step_one(ctx, bus, &rt); // op=0x1811
    ctx.pc = 0x00DFE8u; m68k::step_one(ctx, bus, &rt); // op=0x4880
    ctx.pc = 0x00DFEAu; m68k::step_one(ctx, bus, &rt); // op=0x4440
    ctx.pc = 0x00DFECu; m68k::step_one(ctx, bus, &rt); // op=0xE70C
    ctx.pc = 0x00DFEEu; m68k::step_one(ctx, bus, &rt); // op=0x0244
    ctx.pc = 0x00DFF2u; m68k::step_one(ctx, bus, &rt); // op=0x5044
    ctx.pc = 0x00DFF4u; m68k::step_one(ctx, bus, &rt); // op=0x9044
    ctx.pc = 0x00DFF6u; m68k::step_one(ctx, bus, &rt); // op=0xD042
    ctx.pc = 0x00DFF8u; m68k::step_one(ctx, bus, &rt); // op=0x34C0
    ctx.pc = 0x00DFFAu; m68k::step_one(ctx, bus, &rt); // op=0x1819
    ctx.pc = 0x00DFFCu; m68k::step_one(ctx, bus, &rt); // op=0x14C4
    ctx.pc = 0x00DFFEu; m68k::step_one(ctx, bus, &rt); // op=0x5205
    ctx.pc = 0x00E000u; m68k::step_one(ctx, bus, &rt); // op=0x14C5
    ctx.pc = 0x00E002u; m68k::step_one(ctx, bus, &rt); // op=0x1019
    ctx.pc = 0x00E004u; m68k::step_one(ctx, bus, &rt); // op=0xE148
    ctx.pc = 0x00E006u; m68k::step_one(ctx, bus, &rt); // op=0x1019
    ctx.pc = 0x00E008u; m68k::step_one(ctx, bus, &rt); // op=0xD04B
    ctx.pc = 0x00E00Au; m68k::step_one(ctx, bus, &rt); // op=0x0A40
    ctx.pc = 0x00E00Eu; m68k::step_one(ctx, bus, &rt); // op=0x34C0
    ctx.pc = 0x00E010u; m68k::step_one(ctx, bus, &rt); // op=0x1019
    ctx.pc = 0x00E012u; m68k::step_one(ctx, bus, &rt); // op=0x4880
    ctx.pc = 0x00E014u; m68k::step_one(ctx, bus, &rt); // op=0x4440
    ctx.pc = 0x00E016u; m68k::step_one(ctx, bus, &rt); // op=0xD804
    ctx.pc = 0x00E018u; m68k::step_one(ctx, bus, &rt); // op=0x0244
    ctx.pc = 0x00E01Cu; m68k::step_one(ctx, bus, &rt); // op=0x5044
    ctx.pc = 0x00E01Eu; m68k::step_one(ctx, bus, &rt); // op=0x9044
    ctx.pc = 0x00E020u; m68k::step_one(ctx, bus, &rt); // op=0xD043
    ctx.pc = 0x00E022u; m68k::step_one(ctx, bus, &rt); // op=0x0240
    if (m68k_cc(ctx, 0x6u)) goto L_00E02A; // 0x00E026: Bcc
    ctx.pc = 0x00E028u; m68k::step_one(ctx, bus, &rt); // op=0x5240
L_00E02A:;
    ctx.pc = 0x00E02Au; m68k::step_one(ctx, bus, &rt); // op=0x34C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00DFDE; } // 0x00E02C: DBcc
L_00E030:;
    // 0x00E030: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_00DF16(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_00DF16:;
    ctx.pc = 0x00DF16u; m68k::step_one(ctx, bus, &rt); // op=0x0C05
    if (m68k_cc(ctx, 0x7u)) goto L_00DF48; // 0x00DF1A: Bcc
    ctx.pc = 0x00DF1Cu; m68k::step_one(ctx, bus, &rt); // op=0x1019
    ctx.pc = 0x00DF1Eu; m68k::step_one(ctx, bus, &rt); // op=0x4880
    ctx.pc = 0x00DF20u; m68k::step_one(ctx, bus, &rt); // op=0xD042
    ctx.pc = 0x00DF22u; m68k::step_one(ctx, bus, &rt); // op=0x34C0
    ctx.pc = 0x00DF24u; m68k::step_one(ctx, bus, &rt); // op=0x14D9
    ctx.pc = 0x00DF26u; m68k::step_one(ctx, bus, &rt); // op=0x5205
    ctx.pc = 0x00DF28u; m68k::step_one(ctx, bus, &rt); // op=0x14C5
    ctx.pc = 0x00DF2Au; m68k::step_one(ctx, bus, &rt); // op=0x1019
    ctx.pc = 0x00DF2Cu; m68k::step_one(ctx, bus, &rt); // op=0xE148
    ctx.pc = 0x00DF2Eu; m68k::step_one(ctx, bus, &rt); // op=0x1019
    ctx.pc = 0x00DF30u; m68k::step_one(ctx, bus, &rt); // op=0xD04B
    ctx.pc = 0x00DF32u; m68k::step_one(ctx, bus, &rt); // op=0x34C0
    ctx.pc = 0x00DF34u; m68k::step_one(ctx, bus, &rt); // op=0x1019
    ctx.pc = 0x00DF36u; m68k::step_one(ctx, bus, &rt); // op=0x4880
    ctx.pc = 0x00DF38u; m68k::step_one(ctx, bus, &rt); // op=0xD043
    ctx.pc = 0x00DF3Au; m68k::step_one(ctx, bus, &rt); // op=0x0240
    if (m68k_cc(ctx, 0x6u)) goto L_00DF42; // 0x00DF3E: Bcc
    ctx.pc = 0x00DF40u; m68k::step_one(ctx, bus, &rt); // op=0x5240
L_00DF42:;
    ctx.pc = 0x00DF42u; m68k::step_one(ctx, bus, &rt); // op=0x34C0
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00DF16; } // 0x00DF44: DBcc
L_00DF48:;
    // 0x00DF48: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_00E08E(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_00E08E:;
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x00E08E: MOVEQ
    ctx.pc = 0x00E090u; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x00E094u; m68k::step_one(ctx, bus, &rt); // op=0x303B
    ctx.pc = 0x00E098u; m68k::step_one(ctx, bus, &rt); rt.call(ctx.pc); return; // 0x00E098: jump table
}

void sub_00E09C(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_00E09C:;
    ctx.pc = 0x00E09Cu; m68k::step_one(ctx, bus, &rt); // op=0x0004
    ctx.pc = 0x00E0A0u; m68k::step_one(ctx, bus, &rt); // op=0x5438
    ctx.pc = 0x00E0A4u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x00E0A8u; m68k::step_one(ctx, bus, &rt); // op=0xED08
    ctx.pc = 0x00E0AAu; m68k::step_one(ctx, bus, &rt); // op=0xE848
    ctx.pc = 0x00E0ACu; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.pc = 0x00E0B2u; m68k::step_one(ctx, bus, &rt); // op=0x2248
    ctx.pc = 0x00E0B4u; m68k::step_one(ctx, bus, &rt); // op=0xD0F0
    ctx.pc = 0x00E0B8u; m68k::step_one(ctx, bus, &rt); // op=0x21C8
    ctx.pc = 0x00E0BCu; m68k::step_one(ctx, bus, &rt); // op=0x21C8
    ctx.pc = 0x00E0C0u; m68k::step_one(ctx, bus, &rt); // op=0xD2F1
    ctx.pc = 0x00E0C4u; m68k::step_one(ctx, bus, &rt); // op=0x21C9
    ctx.pc = 0x00E0C8u; m68k::step_one(ctx, bus, &rt); // op=0x21C9
    ctx.pc = 0x00E0CCu; m68k::step_one(ctx, bus, &rt); // op=0x45F8
    ctx.pc = 0x00E0D0u; m68k::step_one(ctx, bus, &rt); // op=0x34FC
    ctx.pc = 0x00E0D4u; m68k::step_one(ctx, bus, &rt); // op=0x303C
L_00E0D8:;
    ctx.pc = 0x00E0D8u; m68k::step_one(ctx, bus, &rt); // op=0x429A
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[0] & 0xFFFFu) - 1u; ctx.d[0] = (ctx.d[0] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00E0D8; } // 0x00E0DA: DBcc
    ctx.pc = 0x00E0DEu; m68k::step_one(ctx, bus, &rt); // op=0x45F8
    ctx.d[2] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x00E0E2: MOVEQ
    ctx.pc = 0x00E0E4u; m68k::step_one(ctx, bus, &rt); // op=0x3C38
    ctx.pc = 0x00E0E8u; m68k::step_one(ctx, bus, &rt); // op=0x0446
    if (m68k_cc(ctx, 0x4u)) goto L_00E0F0; // 0x00E0EC: Bcc
    ctx.d[6] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x00E0EE: MOVEQ
L_00E0F0:;
    ctx.pc = 0x00E0F0u; m68k::step_one(ctx, bus, &rt); // op=0x0246
    ctx.pc = 0x00E0F4u; m68k::step_one(ctx, bus, &rt); // op=0x2078
L_00E0F8:;
    ctx.pc = 0x00E0F8u; m68k::step_one(ctx, bus, &rt); // op=0xBC50
    if (m68k_cc(ctx, 0x3u)) goto L_00E10A; // 0x00E0FA: Bcc
    ctx.pc = 0x00E0FCu; m68k::step_one(ctx, bus, &rt); // op=0x4A28
    if (m68k_cc(ctx, 0xAu)) goto L_00E106; // 0x00E100: Bcc
    ctx.pc = 0x00E102u; m68k::step_one(ctx, bus, &rt); // op=0x1412
    ctx.pc = 0x00E104u; m68k::step_one(ctx, bus, &rt); // op=0x5212
L_00E106:;
    ctx.pc = 0x00E106u; m68k::step_one(ctx, bus, &rt); // op=0x5C48
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_00E0F8; // 0x00E108: BRA
L_00E10A:;
    ctx.pc = 0x00E10Au; m68k::step_one(ctx, bus, &rt); // op=0x21C8
    ctx.pc = 0x00E10Eu; m68k::step_one(ctx, bus, &rt); // op=0x2078
    ctx.pc = 0x00E112u; m68k::step_one(ctx, bus, &rt); // op=0x0446
    if (m68k_cc(ctx, 0x5u)) goto L_00E12A; // 0x00E116: Bcc
L_00E118:;
    ctx.pc = 0x00E118u; m68k::step_one(ctx, bus, &rt); // op=0xBC50
    if (m68k_cc(ctx, 0x3u)) goto L_00E12A; // 0x00E11A: Bcc
    ctx.pc = 0x00E11Cu; m68k::step_one(ctx, bus, &rt); // op=0x4A28
    if (m68k_cc(ctx, 0xAu)) goto L_00E126; // 0x00E120: Bcc
    ctx.pc = 0x00E122u; m68k::step_one(ctx, bus, &rt); // op=0x522A
L_00E126:;
    ctx.pc = 0x00E126u; m68k::step_one(ctx, bus, &rt); // op=0x5C48
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_00E118; // 0x00E128: BRA
L_00E12A:;
    ctx.pc = 0x00E12Au; m68k::step_one(ctx, bus, &rt); // op=0x21C8
    ctx.pc = 0x00E12Eu; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x00E134u; m68k::step_one(ctx, bus, &rt); // op=0x45F8
    ctx.d[2] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x00E138: MOVEQ
    ctx.pc = 0x00E13Au; m68k::step_one(ctx, bus, &rt); // op=0x3C38
    ctx.pc = 0x00E13Eu; m68k::step_one(ctx, bus, &rt); // op=0x0246
    ctx.pc = 0x00E142u; m68k::step_one(ctx, bus, &rt); // op=0xBC78
    if (m68k_cc(ctx, 0x7u)) goto L_00E1EE; // 0x00E146: Bcc
    if (m68k_cc(ctx, 0xCu)) goto L_00E1AA; // 0x00E14A: Bcc
    ctx.pc = 0x00E14Cu; m68k::step_one(ctx, bus, &rt); // op=0x31C6
    ctx.pc = 0x00E150u; m68k::step_one(ctx, bus, &rt); // op=0x2078
    ctx.pc = 0x00E154u; m68k::step_one(ctx, bus, &rt); // op=0x0446
    if (m68k_cc(ctx, 0x5u)) goto L_00E186; // 0x00E158: Bcc
L_00E15A:;
    ctx.pc = 0x00E15Au; m68k::step_one(ctx, bus, &rt); // op=0xBC68
    if (m68k_cc(ctx, 0xCu)) goto L_00E186; // 0x00E15E: Bcc
    ctx.pc = 0x00E160u; m68k::step_one(ctx, bus, &rt); // op=0x5D48
    ctx.pc = 0x00E162u; m68k::step_one(ctx, bus, &rt); // op=0x4A28
    if (m68k_cc(ctx, 0xAu)) goto L_00E170; // 0x00E166: Bcc
    ctx.pc = 0x00E168u; m68k::step_one(ctx, bus, &rt); // op=0x532A
    ctx.pc = 0x00E16Cu; m68k::step_one(ctx, bus, &rt); // op=0x142A
L_00E170:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00E174u); rt.call(0x00E1F0u); // 0x00E170: BSR
    if (m68k_cc(ctx, 0x6u)) goto L_00E17A; // 0x00E174: Bcc
    ctx.pc = 0x00E176u; m68k::step_one(ctx, bus, &rt); // op=0x5D48
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_00E15A; // 0x00E178: BRA
L_00E17A:;
    ctx.pc = 0x00E17Au; m68k::step_one(ctx, bus, &rt); // op=0x4A28
    if (m68k_cc(ctx, 0xAu)) goto L_00E184; // 0x00E17E: Bcc
    ctx.pc = 0x00E180u; m68k::step_one(ctx, bus, &rt); // op=0x522A
L_00E184:;
    ctx.pc = 0x00E184u; m68k::step_one(ctx, bus, &rt); // op=0x5C48
L_00E186:;
    ctx.pc = 0x00E186u; m68k::step_one(ctx, bus, &rt); // op=0x21C8
    ctx.pc = 0x00E18Au; m68k::step_one(ctx, bus, &rt); // op=0x2078
    ctx.pc = 0x00E18Eu; m68k::step_one(ctx, bus, &rt); // op=0x0646
L_00E192:;
    ctx.pc = 0x00E192u; m68k::step_one(ctx, bus, &rt); // op=0xBC68
    if (m68k_cc(ctx, 0xEu)) goto L_00E1A4; // 0x00E196: Bcc
    ctx.pc = 0x00E198u; m68k::step_one(ctx, bus, &rt); // op=0x4A28
    if (m68k_cc(ctx, 0xAu)) goto L_00E1A0; // 0x00E19C: Bcc
    ctx.pc = 0x00E19Eu; m68k::step_one(ctx, bus, &rt); // op=0x5312
L_00E1A0:;
    ctx.pc = 0x00E1A0u; m68k::step_one(ctx, bus, &rt); // op=0x5D48
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_00E192; // 0x00E1A2: BRA
L_00E1A4:;
    ctx.pc = 0x00E1A4u; m68k::step_one(ctx, bus, &rt); // op=0x21C8
    // 0x00E1A8: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_00E1AA:;
    ctx.pc = 0x00E1AAu; m68k::step_one(ctx, bus, &rt); // op=0x31C6
    ctx.pc = 0x00E1AEu; m68k::step_one(ctx, bus, &rt); // op=0x2078
    ctx.pc = 0x00E1B2u; m68k::step_one(ctx, bus, &rt); // op=0x0646
L_00E1B6:;
    ctx.pc = 0x00E1B6u; m68k::step_one(ctx, bus, &rt); // op=0xBC50
    if (m68k_cc(ctx, 0x3u)) goto L_00E1CA; // 0x00E1B8: Bcc
    ctx.pc = 0x00E1BAu; m68k::step_one(ctx, bus, &rt); // op=0x4A28
    if (m68k_cc(ctx, 0xAu)) goto L_00E1C4; // 0x00E1BE: Bcc
    ctx.pc = 0x00E1C0u; m68k::step_one(ctx, bus, &rt); // op=0x1412
    ctx.pc = 0x00E1C2u; m68k::step_one(ctx, bus, &rt); // op=0x5212
L_00E1C4:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00E1C8u); rt.call(0x00E1F0u); // 0x00E1C4: BSR
    if (m68k_cc(ctx, 0x7u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_00E1B6; } // 0x00E1C8: Bcc
L_00E1CA:;
    ctx.pc = 0x00E1CAu; m68k::step_one(ctx, bus, &rt); // op=0x21C8
    ctx.pc = 0x00E1CEu; m68k::step_one(ctx, bus, &rt); // op=0x2078
    ctx.pc = 0x00E1D2u; m68k::step_one(ctx, bus, &rt); // op=0x0446
    if (m68k_cc(ctx, 0x5u)) goto L_00E1EA; // 0x00E1D6: Bcc
L_00E1D8:;
    ctx.pc = 0x00E1D8u; m68k::step_one(ctx, bus, &rt); // op=0xBC50
    if (m68k_cc(ctx, 0x3u)) goto L_00E1EA; // 0x00E1DA: Bcc
    ctx.pc = 0x00E1DCu; m68k::step_one(ctx, bus, &rt); // op=0x4A28
    if (m68k_cc(ctx, 0xAu)) goto L_00E1E6; // 0x00E1E0: Bcc
    ctx.pc = 0x00E1E2u; m68k::step_one(ctx, bus, &rt); // op=0x522A
L_00E1E6:;
    ctx.pc = 0x00E1E6u; m68k::step_one(ctx, bus, &rt); // op=0x5C48
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_00E1D8; // 0x00E1E8: BRA
L_00E1EA:;
    ctx.pc = 0x00E1EAu; m68k::step_one(ctx, bus, &rt); // op=0x21C8
L_00E1EE:;
    // 0x00E1EE: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_00E1F0(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_00E1F0:;
    ctx.pc = 0x00E1F0u; m68k::step_one(ctx, bus, &rt); // op=0x4A28
    if (m68k_cc(ctx, 0xAu)) goto L_00E204; // 0x00E1F4: Bcc
    ctx.pc = 0x00E1F6u; m68k::step_one(ctx, bus, &rt); // op=0x08F2
    if (m68k_cc(ctx, 0x7u)) goto L_00E204; // 0x00E1FC: Bcc
    ctx.pc = 0x00E1FEu; m68k::step_one(ctx, bus, &rt); // op=0x5C48
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x00E200: MOVEQ
    // 0x00E202: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_00E204:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x00E208u); rt.call(0x00E23Eu); // 0x00E204: BSR
    if (m68k_cc(ctx, 0x6u)) goto L_00E23C; // 0x00E208: Bcc
    ctx.pc = 0x00E20Au; m68k::step_one(ctx, bus, &rt); // op=0x3358
    ctx.pc = 0x00E20Eu; m68k::step_one(ctx, bus, &rt); // op=0x3018
    ctx.pc = 0x00E210u; m68k::step_one(ctx, bus, &rt); // op=0x3200
    ctx.pc = 0x00E212u; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.pc = 0x00E216u; m68k::step_one(ctx, bus, &rt); // op=0x3340
    ctx.pc = 0x00E21Au; m68k::step_one(ctx, bus, &rt); // op=0xE559
    ctx.pc = 0x00E21Cu; m68k::step_one(ctx, bus, &rt); // op=0x0201
    ctx.pc = 0x00E220u; m68k::step_one(ctx, bus, &rt); // op=0x1341
    ctx.pc = 0x00E224u; m68k::step_one(ctx, bus, &rt); // op=0x1341
    ctx.pc = 0x00E228u; m68k::step_one(ctx, bus, &rt); // op=0x1018
    if (m68k_cc(ctx, 0xAu)) goto L_00E234; // 0x00E22A: Bcc
    ctx.pc = 0x00E22Cu; m68k::step_one(ctx, bus, &rt); // op=0x0200
    ctx.pc = 0x00E230u; m68k::step_one(ctx, bus, &rt); // op=0x1342
L_00E234:;
    ctx.pc = 0x00E234u; m68k::step_one(ctx, bus, &rt); // op=0x1280
    ctx.pc = 0x00E236u; m68k::step_one(ctx, bus, &rt); // op=0x1358
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x00E23A: MOVEQ
L_00E23C:;
    // 0x00E23C: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_00E23E(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_00E23E:;
    ctx.pc = 0x00E23Eu; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.pc = 0x00E242u; m68k::step_one(ctx, bus, &rt); // op=0x303C
L_00E246:;
    ctx.pc = 0x00E246u; m68k::step_one(ctx, bus, &rt); // op=0x4A11
    if (m68k_cc(ctx, 0x7u)) goto L_00E252; // 0x00E248: Bcc
    ctx.pc = 0x00E24Au; m68k::step_one(ctx, bus, &rt); // op=0x43E9
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[0] & 0xFFFFu) - 1u; ctx.d[0] = (ctx.d[0] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_00E246; } // 0x00E24E: DBcc
L_00E252:;
    // 0x00E252: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_0141F2(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_0141F2:;
    ctx.pc = 0x0141F2u; m68k::step_one(ctx, bus, &rt); // op=0x0828
    if (m68k_cc(ctx, 0x7u)) goto L_014200; // 0x0141F8: Bcc
    // 0x0141FA: NOP
    // 0x0141FC: NOP
    // 0x0141FE: NOP
L_014200:;
    ctx.pc = 0x014200u; m68k::step_one(ctx, bus, &rt); // op=0x08A8
    ctx.pc = 0x014206u; m68k::step_one(ctx, bus, &rt); // op=0x08A8
    ctx.pc = 0x01420Cu; m68k::step_one(ctx, bus, &rt); // op=0x08A8
    ctx.pc = 0x014212u; m68k::step_one(ctx, bus, &rt); // op=0x0828
    if (m68k_cc(ctx, 0x7u)) goto L_014236; // 0x014218: Bcc
    ctx.pc = 0x01421Au; m68k::step_one(ctx, bus, &rt); // op=0x08A8
    ctx.pc = 0x014220u; m68k::step_one(ctx, bus, &rt); // op=0x117C
    ctx.pc = 0x014226u; m68k::step_one(ctx, bus, &rt); // op=0x117C
    ctx.pc = 0x01422Cu; m68k::step_one(ctx, bus, &rt); // op=0x117C
    ctx.pc = 0x014232u; m68k::step_one(ctx, bus, &rt); // op=0x5B68
L_014236:;
    ctx.pc = 0x014236u; m68k::step_one(ctx, bus, &rt); // op=0x117C
    ctx.pc = 0x01423Cu; m68k::step_one(ctx, bus, &rt); // op=0x31FC
    ctx.pc = 0x014242u; m68k::step_one(ctx, bus, &rt); // op=0x0C28
    if (m68k_cc(ctx, 0xDu)) goto L_014252; // 0x014248: Bcc
    ctx.pc = 0x01424Au; m68k::step_one(ctx, bus, &rt); // op=0x117C
    // 0x014250: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_014252:;
    ctx.pc = 0x014252u; m68k::step_one(ctx, bus, &rt); // op=0x4228
    // 0x014256: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_0158DE(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_0158DE:;
    // 0x0158DE: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_017CD2(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_017CD2:;
    ctx.pc = 0x017CD2u; m68k::step_one(ctx, bus, &rt); // op=0x11F8
    ctx.pc = 0x017CD8u; m68k::step_one(ctx, bus, &rt); // op=0x31F8
    ctx.pc = 0x017CDEu; m68k::step_one(ctx, bus, &rt); // op=0x31F8
    ctx.pc = 0x017CE4u; m68k::step_one(ctx, bus, &rt); // op=0x31F8
    ctx.pc = 0x017CEAu; m68k::step_one(ctx, bus, &rt); // op=0x11F8
    ctx.pc = 0x017CF0u; m68k::step_one(ctx, bus, &rt); // op=0x4278
    ctx.pc = 0x017CF4u; m68k::step_one(ctx, bus, &rt); // op=0x4238
    ctx.pc = 0x017CF8u; m68k::step_one(ctx, bus, &rt); // op=0x21F8
    ctx.pc = 0x017CFEu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x017D04u; m68k::step_one(ctx, bus, &rt); // op=0x5338
    ctx.pc = 0x017D08u; m68k::step_one(ctx, bus, &rt); // op=0x11F8
    ctx.pc = 0x017D0Eu; m68k::step_one(ctx, bus, &rt); // op=0x11F8
    ctx.pc = 0x017D14u; m68k::step_one(ctx, bus, &rt); // op=0x31F8
    ctx.pc = 0x017D1Au; m68k::step_one(ctx, bus, &rt); // op=0x31F8
    ctx.pc = 0x017D20u; m68k::step_one(ctx, bus, &rt); // op=0x31F8
    ctx.pc = 0x017D26u; m68k::step_one(ctx, bus, &rt); // op=0x31F8
    ctx.pc = 0x017D2Cu; m68k::step_one(ctx, bus, &rt); // op=0x31F8
    ctx.pc = 0x017D32u; m68k::step_one(ctx, bus, &rt); // op=0x31F8
    ctx.pc = 0x017D38u; m68k::step_one(ctx, bus, &rt); // op=0x31F8
    ctx.pc = 0x017D3Eu; m68k::step_one(ctx, bus, &rt); // op=0x31F8
    ctx.pc = 0x017D44u; m68k::step_one(ctx, bus, &rt); // op=0x31F8
    ctx.pc = 0x017D4Au; m68k::step_one(ctx, bus, &rt); // op=0x31F8
    ctx.pc = 0x017D50u; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x6u)) goto L_017D6A; // 0x017D56: Bcc
    ctx.pc = 0x017D58u; m68k::step_one(ctx, bus, &rt); // op=0x31F8
    ctx.pc = 0x017D5Eu; m68k::step_one(ctx, bus, &rt); // op=0x11F8
    ctx.pc = 0x017D64u; m68k::step_one(ctx, bus, &rt); // op=0x11F8
L_017D6A:;
    ctx.pc = 0x017D6Au; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0xAu)) goto L_017D7C; // 0x017D6E: Bcc
    ctx.pc = 0x017D70u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x017D74u; m68k::step_one(ctx, bus, &rt); // op=0x0440
    ctx.pc = 0x017D78u; m68k::step_one(ctx, bus, &rt); // op=0x31C0
L_017D7C:;
    // 0x017D7C: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_01BA50(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_01BA50:;
    ctx.pc = 0x01BA50u; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x6u)) goto L_01BAA2; // 0x01BA54: Bcc
    ctx.pc = 0x01BA56u; m68k::step_one(ctx, bus, &rt); // op=0x117C
    ctx.pc = 0x01BA5Cu; m68k::step_one(ctx, bus, &rt); // op=0x4268
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x01BA64u); rt.call(0x0141F2u); // 0x01BA60: BSR
    ctx.pc = 0x01BA64u; m68k::step_one(ctx, bus, &rt); // op=0x08E8
    ctx.pc = 0x01BA6Au; m68k::step_one(ctx, bus, &rt); // op=0x317C
    ctx.pc = 0x01BA70u; m68k::step_one(ctx, bus, &rt); // op=0x317C
    ctx.pc = 0x01BA76u; m68k::step_one(ctx, bus, &rt); // op=0x317C
    ctx.pc = 0x01BA7Cu; m68k::step_one(ctx, bus, &rt); // op=0x3168
    ctx.pc = 0x01BA82u; m68k::step_one(ctx, bus, &rt); // op=0x117C
    ctx.pc = 0x01BA88u; m68k::step_one(ctx, bus, &rt); // op=0x08E8
    ctx.pc = 0x01BA8Eu; m68k::step_one(ctx, bus, &rt); // op=0x303C
    ctx.pc = 0x01BA92u; m68k::step_one(ctx, bus, &rt); // op=0x0C12
    if (m68k_cc(ctx, 0x6u)) goto L_01BA9C; // 0x01BA96: Bcc
    ctx.pc = 0x01BA98u; m68k::step_one(ctx, bus, &rt); // op=0x303C
L_01BA9C:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x01BAA2u); rt.call(0x001394u); // 0x01BA9C: JSR
L_01BAA2:;
    ctx.d[0] = uint32_t(int32_t(-1)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x01BAA2: MOVEQ
    // 0x01BAA4: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_01BE5A(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_01BE5A:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x01BE5Eu); rt.call(0x01BF9Cu); // 0x01BE5A: BSR
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x01BE62u); rt.call(0x01C1DCu); // 0x01BE5E: BSR
    ctx.pc = 0x01BE62u; m68k::step_one(ctx, bus, &rt); // op=0x3F05
    ctx.pc = 0x01BE64u; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.pc = 0x01BE68u; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x01BE6Cu; m68k::step_one(ctx, bus, &rt); // op=0x0200
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x01BE76u); rt.call(0x0029B6u); // 0x01BE70: JSR
    ctx.pc = 0x01BE76u; m68k::step_one(ctx, bus, &rt); // op=0x3800
    ctx.pc = 0x01BE78u; m68k::step_one(ctx, bus, &rt); // op=0x3A01
    ctx.pc = 0x01BE7Au; m68k::step_one(ctx, bus, &rt); // op=0xC9FC
    ctx.pc = 0x01BE7Eu; m68k::step_one(ctx, bus, &rt); // op=0xCBFC
    ctx.d[2] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x01BE82: MOVEQ
    ctx.pc = 0x01BE84u; m68k::step_one(ctx, bus, &rt); // op=0x3438
    ctx.pc = 0x01BE88u; m68k::step_one(ctx, bus, &rt); // op=0x84FC
    ctx.pc = 0x01BE8Cu; m68k::step_one(ctx, bus, &rt); // op=0x4842
    ctx.pc = 0x01BE8Eu; m68k::step_one(ctx, bus, &rt); // op=0x4442
    ctx.pc = 0x01BE90u; m68k::step_one(ctx, bus, &rt); // op=0x0642
    ctx.d[3] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[3], 32); ctx.sr &= ~0x03u; // 0x01BE94: MOVEQ
    ctx.pc = 0x01BE96u; m68k::step_one(ctx, bus, &rt); // op=0x3638
    ctx.pc = 0x01BE9Au; m68k::step_one(ctx, bus, &rt); // op=0x86FC
    ctx.pc = 0x01BE9Eu; m68k::step_one(ctx, bus, &rt); // op=0x4843
    ctx.pc = 0x01BEA0u; m68k::step_one(ctx, bus, &rt); // op=0x4443
    ctx.pc = 0x01BEA2u; m68k::step_one(ctx, bus, &rt); // op=0x0643
    ctx.pc = 0x01BEA6u; m68k::step_one(ctx, bus, &rt); // op=0x3E3C
L_01BEAA:;
    ctx.pc = 0x01BEAAu; m68k::step_one(ctx, bus, &rt); // op=0x48A7
    ctx.pc = 0x01BEAEu; m68k::step_one(ctx, bus, &rt); // op=0x48A7
    ctx.pc = 0x01BEB2u; m68k::step_one(ctx, bus, &rt); // op=0x4440
    ctx.pc = 0x01BEB4u; m68k::step_one(ctx, bus, &rt); // op=0xC3C2
    ctx.pc = 0x01BEB6u; m68k::step_one(ctx, bus, &rt); // op=0xC1C3
    ctx.pc = 0x01BEB8u; m68k::step_one(ctx, bus, &rt); // op=0x2C00
    ctx.pc = 0x01BEBAu; m68k::step_one(ctx, bus, &rt); // op=0xDC81
    ctx.pc = 0x01BEBCu; m68k::step_one(ctx, bus, &rt); // op=0x4C9F
    ctx.pc = 0x01BEC0u; m68k::step_one(ctx, bus, &rt); // op=0xC1C2
    ctx.pc = 0x01BEC2u; m68k::step_one(ctx, bus, &rt); // op=0xC3C3
    ctx.pc = 0x01BEC4u; m68k::step_one(ctx, bus, &rt); // op=0xD280
    ctx.pc = 0x01BEC6u; m68k::step_one(ctx, bus, &rt); // op=0x2406
    ctx.pc = 0x01BEC8u; m68k::step_one(ctx, bus, &rt); // op=0x3C3C
L_01BECC:;
    ctx.pc = 0x01BECCu; m68k::step_one(ctx, bus, &rt); // op=0x2002
    ctx.pc = 0x01BECEu; m68k::step_one(ctx, bus, &rt); // op=0xE080
    ctx.pc = 0x01BED0u; m68k::step_one(ctx, bus, &rt); // op=0x32C0
    ctx.pc = 0x01BED2u; m68k::step_one(ctx, bus, &rt); // op=0x2001
    ctx.pc = 0x01BED4u; m68k::step_one(ctx, bus, &rt); // op=0xE080
    ctx.pc = 0x01BED6u; m68k::step_one(ctx, bus, &rt); // op=0x32C0
    ctx.pc = 0x01BED8u; m68k::step_one(ctx, bus, &rt); // op=0xD485
    ctx.pc = 0x01BEDAu; m68k::step_one(ctx, bus, &rt); // op=0xD284
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[6] & 0xFFFFu) - 1u; ctx.d[6] = (ctx.d[6] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01BECC; } // 0x01BEDC: DBcc
    ctx.pc = 0x01BEE0u; m68k::step_one(ctx, bus, &rt); // op=0x4C9F
    ctx.pc = 0x01BEE4u; m68k::step_one(ctx, bus, &rt); // op=0x0643
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[7] & 0xFFFFu) - 1u; ctx.d[7] = (ctx.d[7] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01BEAA; } // 0x01BEE8: DBcc
    ctx.pc = 0x01BEECu; m68k::step_one(ctx, bus, &rt); // op=0x3A1F
    ctx.pc = 0x01BEEEu; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x01BEF4: MOVEQ
    ctx.pc = 0x01BEF6u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x01BEFAu; m68k::step_one(ctx, bus, &rt); // op=0x80FC
    ctx.pc = 0x01BEFEu; m68k::step_one(ctx, bus, &rt); // op=0xC0FC
    ctx.pc = 0x01BF02u; m68k::step_one(ctx, bus, &rt); // op=0xD1C0
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x01BF04: MOVEQ
    ctx.pc = 0x01BF06u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x01BF0Au; m68k::step_one(ctx, bus, &rt); // op=0x80FC
    ctx.pc = 0x01BF0Eu; m68k::step_one(ctx, bus, &rt); // op=0xD0C0
    ctx.pc = 0x01BF10u; m68k::step_one(ctx, bus, &rt); // op=0x49F8
    ctx.pc = 0x01BF14u; m68k::step_one(ctx, bus, &rt); // op=0x3E3C
L_01BF18:;
    ctx.pc = 0x01BF18u; m68k::step_one(ctx, bus, &rt); // op=0x3C3C
L_01BF1C:;
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x01BF1C: MOVEQ
    ctx.pc = 0x01BF1Eu; m68k::step_one(ctx, bus, &rt); // op=0x1018
    if (m68k_cc(ctx, 0x7u)) goto L_01BF74; // 0x01BF20: Bcc
    ctx.pc = 0x01BF22u; m68k::step_one(ctx, bus, &rt); // op=0x0C00
    if (m68k_cc(ctx, 0x2u)) goto L_01BF74; // 0x01BF26: Bcc
    ctx.pc = 0x01BF28u; m68k::step_one(ctx, bus, &rt); // op=0x3614
    ctx.pc = 0x01BF2Au; m68k::step_one(ctx, bus, &rt); // op=0x0643
    ctx.pc = 0x01BF2Eu; m68k::step_one(ctx, bus, &rt); // op=0x0C43
    if (m68k_cc(ctx, 0x5u)) goto L_01BF74; // 0x01BF32: Bcc
    ctx.pc = 0x01BF34u; m68k::step_one(ctx, bus, &rt); // op=0x0C43
    if (m68k_cc(ctx, 0x4u)) goto L_01BF74; // 0x01BF38: Bcc
    ctx.pc = 0x01BF3Au; m68k::step_one(ctx, bus, &rt); // op=0x342C
    ctx.pc = 0x01BF3Eu; m68k::step_one(ctx, bus, &rt); // op=0x0642
    ctx.pc = 0x01BF42u; m68k::step_one(ctx, bus, &rt); // op=0x0C42
    if (m68k_cc(ctx, 0x5u)) goto L_01BF74; // 0x01BF46: Bcc
    ctx.pc = 0x01BF48u; m68k::step_one(ctx, bus, &rt); // op=0x0C42
    if (m68k_cc(ctx, 0x4u)) goto L_01BF74; // 0x01BF4C: Bcc
    ctx.pc = 0x01BF4Eu; m68k::step_one(ctx, bus, &rt); // op=0x4BF9
    ctx.pc = 0x01BF54u; m68k::step_one(ctx, bus, &rt); // op=0xE748
    ctx.pc = 0x01BF56u; m68k::step_one(ctx, bus, &rt); // op=0x4BF5
    ctx.pc = 0x01BF5Au; m68k::step_one(ctx, bus, &rt); // op=0x225D
    ctx.pc = 0x01BF5Cu; m68k::step_one(ctx, bus, &rt); // op=0x321D
    ctx.pc = 0x01BF5Eu; m68k::step_one(ctx, bus, &rt); // op=0xD241
    ctx.pc = 0x01BF60u; m68k::step_one(ctx, bus, &rt); // op=0xD2F1
    ctx.pc = 0x01BF64u; m68k::step_one(ctx, bus, &rt); // op=0x365D
    ctx.d[1] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x01BF66: MOVEQ
    ctx.pc = 0x01BF68u; m68k::step_one(ctx, bus, &rt); // op=0x1219
    ctx.pc = 0x01BF6Au; m68k::step_one(ctx, bus, &rt); // op=0x5301
    if (m68k_cc(ctx, 0xBu)) goto L_01BF74; // 0x01BF6C: Bcc
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x01BF74u); rt.call(0x00DF16u); // 0x01BF6E: JSR
L_01BF74:;
    ctx.pc = 0x01BF74u; m68k::step_one(ctx, bus, &rt); // op=0x584C
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[6] & 0xFFFFu) - 1u; ctx.d[6] = (ctx.d[6] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01BF1C; } // 0x01BF76: DBcc
    ctx.pc = 0x01BF7Au; m68k::step_one(ctx, bus, &rt); // op=0x41E8
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[7] & 0xFFFFu) - 1u; ctx.d[7] = (ctx.d[7] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01BF18; } // 0x01BF7E: DBcc
    ctx.pc = 0x01BF82u; m68k::step_one(ctx, bus, &rt); // op=0x11C5
    ctx.pc = 0x01BF86u; m68k::step_one(ctx, bus, &rt); // op=0x0C05
    if (m68k_cc(ctx, 0x7u)) goto L_01BF94; // 0x01BF8A: Bcc
    ctx.pc = 0x01BF8Cu; m68k::step_one(ctx, bus, &rt); // op=0x24BC
    // 0x01BF92: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_01BF94:;
    ctx.pc = 0x01BF94u; m68k::step_one(ctx, bus, &rt); // op=0x157C
    // 0x01BF9A: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_01BF9C(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_01BF9C:;
    ctx.pc = 0x01BF9Cu; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x01BFA2: MOVEQ
    ctx.pc = 0x01BFA4u; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x01BFA8u; m68k::step_one(ctx, bus, &rt); // op=0xE408
    ctx.pc = 0x01BFAAu; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.d[1] = uint32_t(int32_t(35)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x01BFAE: MOVEQ
L_01BFB0:;
    ctx.pc = 0x01BFB0u; m68k::step_one(ctx, bus, &rt); // op=0x3280
    ctx.pc = 0x01BFB2u; m68k::step_one(ctx, bus, &rt); // op=0x5049
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01BFB0; } // 0x01BFB4: DBcc
    ctx.pc = 0x01BFB8u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x01BFBEu; m68k::step_one(ctx, bus, &rt); // op=0x5338
    if (m68k_cc(ctx, 0xAu)) goto L_01BFD4; // 0x01BFC2: Bcc
    ctx.pc = 0x01BFC4u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x01BFCAu; m68k::step_one(ctx, bus, &rt); // op=0x5238
    ctx.pc = 0x01BFCEu; m68k::step_one(ctx, bus, &rt); // op=0x0238
L_01BFD4:;
    ctx.pc = 0x01BFD4u; m68k::step_one(ctx, bus, &rt); // op=0x1378
    ctx.pc = 0x01BFDAu; m68k::step_one(ctx, bus, &rt); // op=0x5338
    if (m68k_cc(ctx, 0xAu)) goto L_01BFF0; // 0x01BFDE: Bcc
    ctx.pc = 0x01BFE0u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x01BFE6u; m68k::step_one(ctx, bus, &rt); // op=0x5238
    ctx.pc = 0x01BFEAu; m68k::step_one(ctx, bus, &rt); // op=0x0238
L_01BFF0:;
    ctx.pc = 0x01BFF0u; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x01BFF4u; m68k::step_one(ctx, bus, &rt); // op=0x1340
    ctx.pc = 0x01BFF8u; m68k::step_one(ctx, bus, &rt); // op=0x1340
    ctx.pc = 0x01BFFCu; m68k::step_one(ctx, bus, &rt); // op=0x1340
    ctx.pc = 0x01C000u; m68k::step_one(ctx, bus, &rt); // op=0x1340
    ctx.pc = 0x01C004u; m68k::step_one(ctx, bus, &rt); // op=0x1340
    ctx.pc = 0x01C008u; m68k::step_one(ctx, bus, &rt); // op=0x1340
    ctx.pc = 0x01C00Cu; m68k::step_one(ctx, bus, &rt); // op=0x1340
    ctx.pc = 0x01C010u; m68k::step_one(ctx, bus, &rt); // op=0x1340
    ctx.pc = 0x01C014u; m68k::step_one(ctx, bus, &rt); // op=0x1340
    ctx.pc = 0x01C018u; m68k::step_one(ctx, bus, &rt); // op=0x1340
    ctx.pc = 0x01C01Cu; m68k::step_one(ctx, bus, &rt); // op=0x5338
    if (m68k_cc(ctx, 0xAu)) goto L_01C032; // 0x01C020: Bcc
    ctx.pc = 0x01C022u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x01C028u; m68k::step_one(ctx, bus, &rt); // op=0x5238
    ctx.pc = 0x01C02Cu; m68k::step_one(ctx, bus, &rt); // op=0x0238
L_01C032:;
    ctx.pc = 0x01C032u; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x01C036u; m68k::step_one(ctx, bus, &rt); // op=0x1340
    ctx.pc = 0x01C03Au; m68k::step_one(ctx, bus, &rt); // op=0x1340
    ctx.pc = 0x01C03Eu; m68k::step_one(ctx, bus, &rt); // op=0x1340
    ctx.pc = 0x01C042u; m68k::step_one(ctx, bus, &rt); // op=0x1340
    ctx.pc = 0x01C046u; m68k::step_one(ctx, bus, &rt); // op=0x5338
    if (m68k_cc(ctx, 0xAu)) goto L_01C05C; // 0x01C04A: Bcc
    ctx.pc = 0x01C04Cu; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x01C052u; m68k::step_one(ctx, bus, &rt); // op=0x5338
    ctx.pc = 0x01C056u; m68k::step_one(ctx, bus, &rt); // op=0x0238
L_01C05C:;
    ctx.pc = 0x01C05Cu; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x01C062u; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x01C068: MOVEQ
    ctx.pc = 0x01C06Au; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x01C06Eu; m68k::step_one(ctx, bus, &rt); // op=0xD040
    ctx.pc = 0x01C070u; m68k::step_one(ctx, bus, &rt); // op=0x41F0
    ctx.pc = 0x01C074u; m68k::step_one(ctx, bus, &rt); // op=0x3290
    ctx.pc = 0x01C076u; m68k::step_one(ctx, bus, &rt); // op=0x3368
    ctx.pc = 0x01C07Cu; m68k::step_one(ctx, bus, &rt); // op=0x3368
    ctx.pc = 0x01C082u; m68k::step_one(ctx, bus, &rt); // op=0x3368
    ctx.pc = 0x01C088u; m68k::step_one(ctx, bus, &rt); // op=0x3368
    ctx.pc = 0x01C08Eu; m68k::step_one(ctx, bus, &rt); // op=0x3368
    ctx.pc = 0x01C094u; m68k::step_one(ctx, bus, &rt); // op=0x3368
    ctx.pc = 0x01C09Au; m68k::step_one(ctx, bus, &rt); // op=0x3368
    ctx.pc = 0x01C0A0u; m68k::step_one(ctx, bus, &rt); // op=0xD0FC
    ctx.pc = 0x01C0A4u; m68k::step_one(ctx, bus, &rt); // op=0xD2FC
    ctx.pc = 0x01C0A8u; m68k::step_one(ctx, bus, &rt); // op=0x3290
    ctx.pc = 0x01C0AAu; m68k::step_one(ctx, bus, &rt); // op=0x3368
    ctx.pc = 0x01C0B0u; m68k::step_one(ctx, bus, &rt); // op=0x3368
    ctx.pc = 0x01C0B6u; m68k::step_one(ctx, bus, &rt); // op=0x3368
    ctx.pc = 0x01C0BCu; m68k::step_one(ctx, bus, &rt); // op=0x3368
    ctx.pc = 0x01C0C2u; m68k::step_one(ctx, bus, &rt); // op=0x3368
    ctx.pc = 0x01C0C8u; m68k::step_one(ctx, bus, &rt); // op=0x3368
    ctx.pc = 0x01C0CEu; m68k::step_one(ctx, bus, &rt); // op=0x3368
    ctx.pc = 0x01C0D4u; m68k::step_one(ctx, bus, &rt); // op=0xD0FC
    ctx.pc = 0x01C0D8u; m68k::step_one(ctx, bus, &rt); // op=0xD2FC
    ctx.pc = 0x01C0DCu; m68k::step_one(ctx, bus, &rt); // op=0x3290
    ctx.pc = 0x01C0DEu; m68k::step_one(ctx, bus, &rt); // op=0x3368
    ctx.pc = 0x01C0E4u; m68k::step_one(ctx, bus, &rt); // op=0x3368
    ctx.pc = 0x01C0EAu; m68k::step_one(ctx, bus, &rt); // op=0x3368
    ctx.pc = 0x01C0F0u; m68k::step_one(ctx, bus, &rt); // op=0x3368
    ctx.pc = 0x01C0F6u; m68k::step_one(ctx, bus, &rt); // op=0x3368
    ctx.pc = 0x01C0FCu; m68k::step_one(ctx, bus, &rt); // op=0x3368
    ctx.pc = 0x01C102u; m68k::step_one(ctx, bus, &rt); // op=0x3368
    ctx.pc = 0x01C108u; m68k::step_one(ctx, bus, &rt); // op=0xD0FC
    ctx.pc = 0x01C10Cu; m68k::step_one(ctx, bus, &rt); // op=0xD2FC
    ctx.pc = 0x01C110u; m68k::step_one(ctx, bus, &rt); // op=0x3290
    ctx.pc = 0x01C112u; m68k::step_one(ctx, bus, &rt); // op=0x3368
    ctx.pc = 0x01C118u; m68k::step_one(ctx, bus, &rt); // op=0x3368
    ctx.pc = 0x01C11Eu; m68k::step_one(ctx, bus, &rt); // op=0x3368
    ctx.pc = 0x01C124u; m68k::step_one(ctx, bus, &rt); // op=0x3368
    ctx.pc = 0x01C12Au; m68k::step_one(ctx, bus, &rt); // op=0x3368
    ctx.pc = 0x01C130u; m68k::step_one(ctx, bus, &rt); // op=0x3368
    ctx.pc = 0x01C136u; m68k::step_one(ctx, bus, &rt); // op=0x3368
    ctx.pc = 0x01C13Cu; m68k::step_one(ctx, bus, &rt); // op=0xD0FC
    ctx.pc = 0x01C140u; m68k::step_one(ctx, bus, &rt); // op=0xD2FC
    // 0x01C144: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_01C1DC(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_01C1DC:;
    ctx.pc = 0x01C1DCu; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.pc = 0x01C1E2u; m68k::step_one(ctx, bus, &rt); // op=0x3E3C
L_01C1E6:;
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x01C1E6: MOVEQ
    ctx.pc = 0x01C1E8u; m68k::step_one(ctx, bus, &rt); // op=0x1010
    if (m68k_cc(ctx, 0x7u)) goto L_01C1F4; // 0x01C1EA: Bcc
    ctx.pc = 0x01C1ECu; m68k::step_one(ctx, bus, &rt); // op=0xE548
    ctx.pc = 0x01C1EEu; m68k::step_one(ctx, bus, &rt); // op=0x227B
    ctx.pc = 0x01C1F2u; m68k::step_one(ctx, bus, &rt);  // 0x01C1F2: indirect
L_01C1F4:;
    ctx.pc = 0x01C1F4u; m68k::step_one(ctx, bus, &rt); // op=0x5048
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[7] & 0xFFFFu) - 1u; ctx.d[7] = (ctx.d[7] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01C1E6; } // 0x01C1F6: DBcc
    // 0x01C1FA: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_01C388(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_01C388:;
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x01C388: MOVEQ
    ctx.pc = 0x01C38Au; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x01C38Eu; m68k::step_one(ctx, bus, &rt); // op=0x5238
    ctx.pc = 0x01C392u; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x5u)) goto L_01C3A0; // 0x01C398: Bcc
    ctx.pc = 0x01C39Au; m68k::step_one(ctx, bus, &rt); // op=0x11FC
L_01C3A0:;
    ctx.pc = 0x01C3A0u; m68k::step_one(ctx, bus, &rt); // op=0x0C38
    if (m68k_cc(ctx, 0x7u)) goto L_01C3C2; // 0x01C3A6: Bcc
    ctx.d[1] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x01C3A8: MOVEQ
    ctx.pc = 0x01C3AAu; m68k::step_one(ctx, bus, &rt); // op=0x1238
    ctx.pc = 0x01C3AEu; m68k::step_one(ctx, bus, &rt); // op=0x5301
    if (m68k_cc(ctx, 0x5u)) goto L_01C3C2; // 0x01C3B0: Bcc
    ctx.pc = 0x01C3B2u; m68k::step_one(ctx, bus, &rt); // op=0x47F8
L_01C3B6:;
    ctx.pc = 0x01C3B6u; m68k::step_one(ctx, bus, &rt); // op=0xB033
    if (m68k_cc(ctx, 0x6u)) goto L_01C3BE; // 0x01C3BA: Bcc
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_01C388; // 0x01C3BC: BRA
L_01C3BE:;
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01C3B6; } // 0x01C3BE: DBcc
L_01C3C2:;
    ctx.pc = 0x01C3C2u; m68k::step_one(ctx, bus, &rt); // op=0xE548
    ctx.pc = 0x01C3C4u; m68k::step_one(ctx, bus, &rt); // op=0x43FB
    ctx.pc = 0x01C3C8u; m68k::step_one(ctx, bus, &rt); // op=0x31D9
    ctx.pc = 0x01C3CCu; m68k::step_one(ctx, bus, &rt); // op=0x31D9
    ctx.pc = 0x01C3D0u; m68k::step_one(ctx, bus, &rt); // op=0x207B
    ctx.pc = 0x01C3D4u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x01C3DAu; m68k::step_one(ctx, bus, &rt); // op=0x303C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x01C3E4u); rt.call(0x001716u); // 0x01C3DE: JSR
    ctx.pc = 0x01C3E4u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x01C3EAu; m68k::step_one(ctx, bus, &rt); // op=0x303C
L_01C3EE:;
    ctx.pc = 0x01C3EEu; m68k::step_one(ctx, bus, &rt); // op=0x4299
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[0] & 0xFFFFu) - 1u; ctx.d[0] = (ctx.d[0] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01C3EE; } // 0x01C3F0: DBcc
    ctx.pc = 0x01C3F4u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x01C3FAu; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.d[1] = uint32_t(int32_t(63)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x01C400: MOVEQ
L_01C402:;
    ctx.d[2] = uint32_t(int32_t(63)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x01C402: MOVEQ
L_01C404:;
    ctx.pc = 0x01C404u; m68k::step_one(ctx, bus, &rt); // op=0x12D8
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[2] & 0xFFFFu) - 1u; ctx.d[2] = (ctx.d[2] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01C404; } // 0x01C406: DBcc
    ctx.pc = 0x01C40Au; m68k::step_one(ctx, bus, &rt); // op=0x43E9
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01C402; } // 0x01C40E: DBcc
    ctx.pc = 0x01C412u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x01C418u; m68k::step_one(ctx, bus, &rt); // op=0x41F9
    ctx.d[1] = uint32_t(int32_t(77)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x01C41E: MOVEQ
L_01C420:;
    ctx.pc = 0x01C420u; m68k::step_one(ctx, bus, &rt); // op=0x22D8
    ctx.pc = 0x01C422u; m68k::step_one(ctx, bus, &rt); // op=0x32FC
    ctx.pc = 0x01C426u; m68k::step_one(ctx, bus, &rt); // op=0x1368
    ctx.pc = 0x01C42Cu; m68k::step_one(ctx, bus, &rt); // op=0x32D8
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01C420; } // 0x01C42E: DBcc
    ctx.pc = 0x01C432u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x01C438u; m68k::step_one(ctx, bus, &rt); // op=0x323C
L_01C43C:;
    ctx.pc = 0x01C43Cu; m68k::step_one(ctx, bus, &rt); // op=0x4299
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01C43C; } // 0x01C43E: DBcc
    // 0x01C442: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_01CCF4(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_01CCF4:;
    ctx.pc = 0x01CCF4u; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x6u)) goto L_01CD14; // 0x01CCF8: Bcc
    ctx.pc = 0x01CCFAu; m68k::step_one(ctx, bus, &rt); // op=0x4DF9
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x01CD04u); rt.call(0x01D1DAu); // 0x01CD00: BSR
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x01CD04: MOVEQ
    ctx.pc = 0x01CD06u; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x01CD0Au; m68k::step_one(ctx, bus, &rt); // op=0xD040
    ctx.pc = 0x01CD0Cu; m68k::step_one(ctx, bus, &rt); // op=0x303B
    ctx.pc = 0x01CD10u; m68k::step_one(ctx, bus, &rt); rt.call(ctx.pc); return; // 0x01CD10: jump table
L_01CD14:;
    // 0x01CD14: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_01CD16(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_01CD16:;
    ctx.pc = 0x01CD16u; m68k::step_one(ctx, bus, &rt); // op=0x000E
    ctx.pc = 0x01CD1Au; m68k::step_one(ctx, bus, &rt); // op=0x00CC
    ctx.pc = 0x01CD20u; m68k::step_one(ctx, bus, &rt); // op=0x01A6
    ctx.pc = 0x01CD22u; m68k::step_one(ctx, bus, &rt); // op=0x025C
    ctx.pc = 0x01CD26u; m68k::step_one(ctx, bus, &rt); // op=0xF7B1
    if (m68k_cc(ctx, 0xAu)) goto L_01CD5A; // 0x01CD28: Bcc
    ctx.pc = 0x01CD2Au; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x01CD30u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x01CD36u; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x01CD3Au; m68k::step_one(ctx, bus, &rt); // op=0x5238
    ctx.pc = 0x01CD3Eu; m68k::step_one(ctx, bus, &rt); // op=0x0240
    if (m68k_cc(ctx, 0x7u)) goto L_01CD48; // 0x01CD42: Bcc
    ctx.pc = 0x01CD44u; m68k::step_one(ctx, bus, &rt); // op=0x43E9
L_01CD48:;
    ctx.pc = 0x01CD48u; m68k::step_one(ctx, bus, &rt); // op=0x23FC
    ctx.pc = 0x01CD52u; m68k::step_one(ctx, bus, &rt); // op=0x323C
    goto L_01D088; // 0x01CD56: BRA
L_01CD5A:;
    ctx.pc = 0x01CD5Au; m68k::step_one(ctx, bus, &rt); // op=0x5338
    if (m68k_cc(ctx, 0xAu)) goto L_01CD90; // 0x01CD5E: Bcc
    ctx.pc = 0x01CD60u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x01CD66u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x01CD6Cu; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x01CD70u; m68k::step_one(ctx, bus, &rt); // op=0x5238
    ctx.pc = 0x01CD74u; m68k::step_one(ctx, bus, &rt); // op=0x0240
    if (m68k_cc(ctx, 0x7u)) goto L_01CD7E; // 0x01CD78: Bcc
    ctx.pc = 0x01CD7Au; m68k::step_one(ctx, bus, &rt); // op=0x43E9
L_01CD7E:;
    ctx.pc = 0x01CD7Eu; m68k::step_one(ctx, bus, &rt); // op=0x23FC
    ctx.pc = 0x01CD88u; m68k::step_one(ctx, bus, &rt); // op=0x323C
    goto L_01D088; // 0x01CD8C: BRA
L_01CD90:;
    ctx.pc = 0x01CD90u; m68k::step_one(ctx, bus, &rt); // op=0x5338
    if (m68k_cc(ctx, 0xAu)) goto L_01CDDC; // 0x01CD94: Bcc
    ctx.pc = 0x01CD96u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    ctx.pc = 0x01CD9Cu; m68k::step_one(ctx, bus, &rt); // op=0x1038
    ctx.pc = 0x01CDA0u; m68k::step_one(ctx, bus, &rt); // op=0x5238
    ctx.pc = 0x01CDA4u; m68k::step_one(ctx, bus, &rt); // op=0x0240
    ctx.pc = 0x01CDA8u; m68k::step_one(ctx, bus, &rt); // op=0x103B
    ctx.pc = 0x01CDACu; m68k::step_one(ctx, bus, &rt); // op=0x0800
    if (m68k_cc(ctx, 0x6u)) goto L_01CDB8; // 0x01CDB0: Bcc
    ctx.pc = 0x01CDB2u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
L_01CDB8:;
    ctx.pc = 0x01CDB8u; m68k::step_one(ctx, bus, &rt); // op=0xEF48
    ctx.pc = 0x01CDBAu; m68k::step_one(ctx, bus, &rt); // op=0x3200
    ctx.pc = 0x01CDBCu; m68k::step_one(ctx, bus, &rt); // op=0xD040
    ctx.pc = 0x01CDBEu; m68k::step_one(ctx, bus, &rt); // op=0xD041
    ctx.pc = 0x01CDC0u; m68k::step_one(ctx, bus, &rt); // op=0x23FC
    ctx.pc = 0x01CDCAu; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.pc = 0x01CDD0u; m68k::step_one(ctx, bus, &rt); // op=0x43F1
    ctx.pc = 0x01CDD4u; m68k::step_one(ctx, bus, &rt); // op=0x323C
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x01CDDCu); rt.call(0x01D088u); // 0x01CDD8: BSR
L_01CDDC:;
    // 0x01CDDC: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_01D088:;
    ctx.pc = 0x01D088u; m68k::step_one(ctx, bus, &rt); // op=0x2C99
    ctx.pc = 0x01D08Au; m68k::step_one(ctx, bus, &rt); // op=0x2C99
    ctx.pc = 0x01D08Cu; m68k::step_one(ctx, bus, &rt); // op=0x2C99
    ctx.pc = 0x01D08Eu; m68k::step_one(ctx, bus, &rt); // op=0x2C99
    ctx.pc = 0x01D090u; m68k::step_one(ctx, bus, &rt); // op=0x2C99
    ctx.pc = 0x01D092u; m68k::step_one(ctx, bus, &rt); // op=0x2C99
    ctx.pc = 0x01D094u; m68k::step_one(ctx, bus, &rt); // op=0x2C99
    ctx.pc = 0x01D096u; m68k::step_one(ctx, bus, &rt); // op=0x2C99
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01D088; } // 0x01D098: DBcc
    // 0x01D09C: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_01D088(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_01D088:;
    ctx.pc = 0x01D088u; m68k::step_one(ctx, bus, &rt); // op=0x2C99
    ctx.pc = 0x01D08Au; m68k::step_one(ctx, bus, &rt); // op=0x2C99
    ctx.pc = 0x01D08Cu; m68k::step_one(ctx, bus, &rt); // op=0x2C99
    ctx.pc = 0x01D08Eu; m68k::step_one(ctx, bus, &rt); // op=0x2C99
    ctx.pc = 0x01D090u; m68k::step_one(ctx, bus, &rt); // op=0x2C99
    ctx.pc = 0x01D092u; m68k::step_one(ctx, bus, &rt); // op=0x2C99
    ctx.pc = 0x01D094u; m68k::step_one(ctx, bus, &rt); // op=0x2C99
    ctx.pc = 0x01D096u; m68k::step_one(ctx, bus, &rt); // op=0x2C99
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01D088; } // 0x01D098: DBcc
    // 0x01D09C: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_01D1DA(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
    goto L_01D1DA;
L_01D088:;
    ctx.pc = 0x01D088u; m68k::step_one(ctx, bus, &rt); // op=0x2C99
    ctx.pc = 0x01D08Au; m68k::step_one(ctx, bus, &rt); // op=0x2C99
    ctx.pc = 0x01D08Cu; m68k::step_one(ctx, bus, &rt); // op=0x2C99
    ctx.pc = 0x01D08Eu; m68k::step_one(ctx, bus, &rt); // op=0x2C99
    ctx.pc = 0x01D090u; m68k::step_one(ctx, bus, &rt); // op=0x2C99
    ctx.pc = 0x01D092u; m68k::step_one(ctx, bus, &rt); // op=0x2C99
    ctx.pc = 0x01D094u; m68k::step_one(ctx, bus, &rt); // op=0x2C99
    ctx.pc = 0x01D096u; m68k::step_one(ctx, bus, &rt); // op=0x2C99
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01D088; } // 0x01D098: DBcc
    // 0x01D09C: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_01D1DA:;
    ctx.pc = 0x01D1DAu; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x6u)) goto L_01D1E2; // 0x01D1DE: Bcc
    // 0x01D1E0: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_01D1E2:;
    ctx.pc = 0x01D1E2u; m68k::step_one(ctx, bus, &rt); // op=0x0478
    ctx.pc = 0x01D1E8u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
    ctx.d[0] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x01D1EE: MOVEQ
    ctx.pc = 0x01D1F0u; m68k::step_one(ctx, bus, &rt); // op=0x3038
    ctx.pc = 0x01D1F4u; m68k::step_one(ctx, bus, &rt); // op=0x43F1
    ctx.pc = 0x01D1F8u; m68k::step_one(ctx, bus, &rt); // op=0x0640
    ctx.pc = 0x01D1FCu; m68k::step_one(ctx, bus, &rt); // op=0xE588
    ctx.pc = 0x01D1FEu; m68k::step_one(ctx, bus, &rt); // op=0xE448
    ctx.pc = 0x01D200u; m68k::step_one(ctx, bus, &rt); // op=0x0040
    ctx.pc = 0x01D204u; m68k::step_one(ctx, bus, &rt); // op=0x4840
    ctx.pc = 0x01D206u; m68k::step_one(ctx, bus, &rt); // op=0x2D40
    ctx.pc = 0x01D20Au; m68k::step_one(ctx, bus, &rt); // op=0x323C
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_01D088; // 0x01D20E: BRA
}

void sub_01D382(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_01D382:;
    ctx.pc = 0x01D382u; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x6u)) goto L_01D46C; // 0x01D386: Bcc
    ctx.pc = 0x01D38Au; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x7u)) goto L_01D3A2; // 0x01D38E: Bcc
    ctx.pc = 0x01D390u; m68k::step_one(ctx, bus, &rt); // op=0x4238
    ctx.pc = 0x01D394u; m68k::step_one(ctx, bus, &rt); // op=0x203C
    ctx.pc = 0x01D39Au; m68k::step_one(ctx, bus, &rt); // op=0x2238
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x01D3A2u); rt.call(0x01D5A4u); // 0x01D39E: BSR
L_01D3A2:;
    ctx.pc = 0x01D3A2u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x7u)) goto L_01D3C2; // 0x01D3A6: Bcc
    if (m68k_cc(ctx, 0xAu)) goto L_01D3AE; // 0x01D3A8: Bcc
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x01D3AEu); rt.call(0x01D4D8u); // 0x01D3AA: BSR
L_01D3AE:;
    ctx.pc = 0x01D3AEu; m68k::step_one(ctx, bus, &rt); // op=0x4238
    ctx.pc = 0x01D3B2u; m68k::step_one(ctx, bus, &rt); // op=0x203C
    ctx.d[1] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x01D3B8: MOVEQ
    ctx.pc = 0x01D3BAu; m68k::step_one(ctx, bus, &rt); // op=0x3238
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x01D3C2u); rt.call(0x01D59Au); // 0x01D3BE: BSR
L_01D3C2:;
    ctx.pc = 0x01D3C2u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x7u)) goto L_01D41E; // 0x01D3C6: Bcc
    ctx.pc = 0x01D3C8u; m68k::step_one(ctx, bus, &rt); // op=0x4A78
    if (m68k_cc(ctx, 0x6u)) goto L_01D41E; // 0x01D3CC: Bcc
    ctx.pc = 0x01D3CEu; m68k::step_one(ctx, bus, &rt); // op=0x43F8
    ctx.pc = 0x01D3D2u; m68k::step_one(ctx, bus, &rt); // op=0x0C99
    if (m68k_cc(ctx, 0x7u)) goto L_01D456; // 0x01D3D8: Bcc
    ctx.pc = 0x01D3DAu; m68k::step_one(ctx, bus, &rt); // op=0x5221
    ctx.pc = 0x01D3DCu; m68k::step_one(ctx, bus, &rt); // op=0x0C11
    if (m68k_cc(ctx, 0x5u)) goto L_01D41E; // 0x01D3E0: Bcc
    ctx.pc = 0x01D3E2u; m68k::step_one(ctx, bus, &rt); // op=0x12BC
    ctx.pc = 0x01D3E6u; m68k::step_one(ctx, bus, &rt); // op=0x5221
    ctx.pc = 0x01D3E8u; m68k::step_one(ctx, bus, &rt); // op=0x0C11
    if (m68k_cc(ctx, 0x5u)) goto L_01D3FE; // 0x01D3EC: Bcc
    ctx.pc = 0x01D3EEu; m68k::step_one(ctx, bus, &rt); // op=0x12BC
    ctx.pc = 0x01D3F2u; m68k::step_one(ctx, bus, &rt); // op=0x5221
    ctx.pc = 0x01D3F4u; m68k::step_one(ctx, bus, &rt); // op=0x0C11
    if (m68k_cc(ctx, 0x5u)) goto L_01D3FE; // 0x01D3F8: Bcc
    ctx.pc = 0x01D3FAu; m68k::step_one(ctx, bus, &rt); // op=0x12BC
L_01D3FE:;
    ctx.pc = 0x01D3FEu; m68k::step_one(ctx, bus, &rt); // op=0x203C
    ctx.d[1] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x01D404: MOVEQ
    ctx.pc = 0x01D406u; m68k::step_one(ctx, bus, &rt); // op=0x1238
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x01D40Eu); rt.call(0x01D672u); // 0x01D40A: BSR
    ctx.pc = 0x01D40Eu; m68k::step_one(ctx, bus, &rt); // op=0x203C
    ctx.d[1] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x01D414: MOVEQ
    ctx.pc = 0x01D416u; m68k::step_one(ctx, bus, &rt); // op=0x1238
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x01D41Eu); rt.call(0x01D67Cu); // 0x01D41A: BSR
L_01D41E:;
    ctx.pc = 0x01D41Eu; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x7u)) goto L_01D42C; // 0x01D422: Bcc
    ctx.pc = 0x01D424u; m68k::step_one(ctx, bus, &rt); // op=0x4238
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x01D42Cu); rt.call(0x01D738u); // 0x01D428: BSR
L_01D42C:;
    ctx.pc = 0x01D42Cu; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x7u)) goto L_01D454; // 0x01D430: Bcc
    ctx.pc = 0x01D432u; m68k::step_one(ctx, bus, &rt); // op=0x4238
    ctx.pc = 0x01D436u; m68k::step_one(ctx, bus, &rt); // op=0x23FC
    ctx.d[1] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x01D440: MOVEQ
    ctx.pc = 0x01D442u; m68k::step_one(ctx, bus, &rt); // op=0x3238
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x01D44Au); rt.call(0x01D6D6u); // 0x01D446: BSR
    ctx.d[1] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x01D44A: MOVEQ
    ctx.pc = 0x01D44Cu; m68k::step_one(ctx, bus, &rt); // op=0x3238
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x01D454u); rt.call(0x01D6D6u); // 0x01D450: BSR
L_01D454:;
    // 0x01D454: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_01D456:;
    ctx.pc = 0x01D456u; m68k::step_one(ctx, bus, &rt); // op=0x4238
    ctx.pc = 0x01D45Au; m68k::step_one(ctx, bus, &rt); // op=0x41F8
    ctx.pc = 0x01D45Eu; m68k::step_one(ctx, bus, &rt); // op=0x2448
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x01D464u); rt.call(0x01BA50u); // 0x01D460: BSR
    ctx.pc = 0x01D464u; m68k::step_one(ctx, bus, &rt); // op=0x11FC
    // 0x01D46A: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_01D46C:;
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x01D470u); rt.call(0x01D544u); // 0x01D46C: BSR
    ctx.pc = 0x01D470u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x7u)) goto L_01D490; // 0x01D474: Bcc
    if (m68k_cc(ctx, 0xAu)) goto L_01D47C; // 0x01D476: Bcc
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x01D47Cu); rt.call(0x01D4D8u); // 0x01D478: BSR
L_01D47C:;
    ctx.pc = 0x01D47Cu; m68k::step_one(ctx, bus, &rt); // op=0x4238
    ctx.pc = 0x01D480u; m68k::step_one(ctx, bus, &rt); // op=0x203C
    ctx.d[1] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x01D486: MOVEQ
    ctx.pc = 0x01D488u; m68k::step_one(ctx, bus, &rt); // op=0x3238
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x01D490u); rt.call(0x01D59Au); // 0x01D48C: BSR
L_01D490:;
    ctx.pc = 0x01D490u; m68k::step_one(ctx, bus, &rt); // op=0x203C
    ctx.d[1] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x01D496: MOVEQ
    ctx.pc = 0x01D498u; m68k::step_one(ctx, bus, &rt); // op=0x1238
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x01D4A0u); rt.call(0x01D67Cu); // 0x01D49C: BSR
    ctx.pc = 0x01D4A0u; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x7u)) goto L_01D4AE; // 0x01D4A4: Bcc
    ctx.pc = 0x01D4A6u; m68k::step_one(ctx, bus, &rt); // op=0x4238
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x01D4AEu); rt.call(0x01D738u); // 0x01D4AA: BSR
L_01D4AE:;
    ctx.pc = 0x01D4AEu; m68k::step_one(ctx, bus, &rt); // op=0x4A38
    if (m68k_cc(ctx, 0x7u)) goto L_01D4D6; // 0x01D4B2: Bcc
    ctx.pc = 0x01D4B4u; m68k::step_one(ctx, bus, &rt); // op=0x4238
    ctx.pc = 0x01D4B8u; m68k::step_one(ctx, bus, &rt); // op=0x23FC
    ctx.d[1] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x01D4C2: MOVEQ
    ctx.pc = 0x01D4C4u; m68k::step_one(ctx, bus, &rt); // op=0x3238
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x01D4CCu); rt.call(0x01D6D6u); // 0x01D4C8: BSR
    ctx.d[1] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x01D4CC: MOVEQ
    ctx.pc = 0x01D4CEu; m68k::step_one(ctx, bus, &rt); // op=0x3238
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x01D4D6u); rt.call(0x01D6D6u); // 0x01D4D2: BSR
L_01D4D6:;
    // 0x01D4D6: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_01D4D8(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_01D4D8:;
    ctx.pc = 0x01D4D8u; m68k::step_one(ctx, bus, &rt); // op=0x23FC
    ctx.pc = 0x01D4E2u; m68k::step_one(ctx, bus, &rt); // op=0x45FA
    ctx.pc = 0x01D4E6u; m68k::step_one(ctx, bus, &rt); // op=0x343C
    goto L_01D508; // 0x01D4EA: BRA
L_01D508:;
    ctx.pc = 0x01D508u; m68k::step_one(ctx, bus, &rt); // op=0x43FA
L_01D50C:;
    ctx.pc = 0x01D50Cu; m68k::step_one(ctx, bus, &rt); // op=0x323C
    ctx.pc = 0x01D510u; m68k::step_one(ctx, bus, &rt); // op=0x101A
    if (m68k_cc(ctx, 0xBu)) goto L_01D528; // 0x01D512: Bcc
    ctx.pc = 0x01D514u; m68k::step_one(ctx, bus, &rt); // op=0x4880
    ctx.pc = 0x01D516u; m68k::step_one(ctx, bus, &rt); // op=0xEB48
    ctx.pc = 0x01D518u; m68k::step_one(ctx, bus, &rt); // op=0x47F1
L_01D51C:;
    ctx.pc = 0x01D51Cu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01D51C; } // 0x01D51E: DBcc
L_01D522:;
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[2] & 0xFFFFu) - 1u; ctx.d[2] = (ctx.d[2] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01D50C; } // 0x01D522: DBcc
    // 0x01D526: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_01D528:;
    ctx.pc = 0x01D528u; m68k::step_one(ctx, bus, &rt); // op=0x2CBC
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01D528; } // 0x01D52E: DBcc
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_01D522; // 0x01D532: BRA
}

void sub_01D4EC(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_01D4EC:;
    ctx.pc = 0x01D4ECu; m68k::step_one(ctx, bus, &rt); // op=0x4DF9
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x01D4F6u); rt.call(0x01D738u); // 0x01D4F2: BSR
    ctx.pc = 0x01D4F6u; m68k::step_one(ctx, bus, &rt); // op=0x23FC
    ctx.pc = 0x01D500u; m68k::step_one(ctx, bus, &rt); // op=0x45FA
    ctx.pc = 0x01D504u; m68k::step_one(ctx, bus, &rt); // op=0x343C
    ctx.pc = 0x01D508u; m68k::step_one(ctx, bus, &rt); // op=0x43FA
L_01D50C:;
    ctx.pc = 0x01D50Cu; m68k::step_one(ctx, bus, &rt); // op=0x323C
    ctx.pc = 0x01D510u; m68k::step_one(ctx, bus, &rt); // op=0x101A
    if (m68k_cc(ctx, 0xBu)) goto L_01D528; // 0x01D512: Bcc
    ctx.pc = 0x01D514u; m68k::step_one(ctx, bus, &rt); // op=0x4880
    ctx.pc = 0x01D516u; m68k::step_one(ctx, bus, &rt); // op=0xEB48
    ctx.pc = 0x01D518u; m68k::step_one(ctx, bus, &rt); // op=0x47F1
L_01D51C:;
    ctx.pc = 0x01D51Cu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01D51C; } // 0x01D51E: DBcc
L_01D522:;
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[2] & 0xFFFFu) - 1u; ctx.d[2] = (ctx.d[2] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01D50C; } // 0x01D522: DBcc
    // 0x01D526: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_01D528:;
    ctx.pc = 0x01D528u; m68k::step_one(ctx, bus, &rt); // op=0x2CBC
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[1] & 0xFFFFu) - 1u; ctx.d[1] = (ctx.d[1] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01D528; } // 0x01D52E: DBcc
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_01D522; // 0x01D532: BRA
}

void sub_01D544(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_01D544:;
    ctx.pc = 0x01D544u; m68k::step_one(ctx, bus, &rt); // op=0x23FC
    ctx.pc = 0x01D54Eu; m68k::step_one(ctx, bus, &rt); // op=0x3238
    ctx.pc = 0x01D552u; m68k::step_one(ctx, bus, &rt); // op=0x4841
    ctx.pc = 0x01D554u; m68k::step_one(ctx, bus, &rt); // op=0x3238
    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x01D55Au); rt.call(0x01D564u); // 0x01D558: BSR
    ctx.pc = 0x01D55Au; m68k::step_one(ctx, bus, &rt); // op=0x3238
    ctx.pc = 0x01D55Eu; m68k::step_one(ctx, bus, &rt); // op=0x4841
    ctx.pc = 0x01D560u; m68k::step_one(ctx, bus, &rt); // op=0x3238
    ctx.d[6] = uint32_t(int32_t(7)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x01D564: MOVEQ
    ctx.pc = 0x01D566u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
L_01D56C:;
    ctx.pc = 0x01D56Cu; m68k::step_one(ctx, bus, &rt); // op=0xE959
    ctx.pc = 0x01D56Eu; m68k::step_one(ctx, bus, &rt); // op=0x3401
    ctx.pc = 0x01D570u; m68k::step_one(ctx, bus, &rt); // op=0x0242
    ctx.pc = 0x01D574u; m68k::step_one(ctx, bus, &rt); // op=0x0C42
    if (m68k_cc(ctx, 0x5u)) goto L_01D57C; // 0x01D578: Bcc
    ctx.pc = 0x01D57Au; m68k::step_one(ctx, bus, &rt); // op=0x5E42
L_01D57C:;
    ctx.pc = 0x01D57Cu; m68k::step_one(ctx, bus, &rt); // op=0xEB4A
    ctx.pc = 0x01D57Eu; m68k::step_one(ctx, bus, &rt); // op=0x47F1
    ctx.pc = 0x01D582u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D584u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D586u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D588u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D58Au; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D58Cu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D58Eu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D590u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D592u; m68k::step_one(ctx, bus, &rt); // op=0x4841
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[6] & 0xFFFFu) - 1u; ctx.d[6] = (ctx.d[6] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01D56C; } // 0x01D594: DBcc
    // 0x01D598: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_01D564(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_01D564:;
    ctx.d[6] = uint32_t(int32_t(7)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x01D564: MOVEQ
    ctx.pc = 0x01D566u; m68k::step_one(ctx, bus, &rt); // op=0x43F9
L_01D56C:;
    ctx.pc = 0x01D56Cu; m68k::step_one(ctx, bus, &rt); // op=0xE959
    ctx.pc = 0x01D56Eu; m68k::step_one(ctx, bus, &rt); // op=0x3401
    ctx.pc = 0x01D570u; m68k::step_one(ctx, bus, &rt); // op=0x0242
    ctx.pc = 0x01D574u; m68k::step_one(ctx, bus, &rt); // op=0x0C42
    if (m68k_cc(ctx, 0x5u)) goto L_01D57C; // 0x01D578: Bcc
    ctx.pc = 0x01D57Au; m68k::step_one(ctx, bus, &rt); // op=0x5E42
L_01D57C:;
    ctx.pc = 0x01D57Cu; m68k::step_one(ctx, bus, &rt); // op=0xEB4A
    ctx.pc = 0x01D57Eu; m68k::step_one(ctx, bus, &rt); // op=0x47F1
    ctx.pc = 0x01D582u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D584u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D586u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D588u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D58Au; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D58Cu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D58Eu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D590u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D592u; m68k::step_one(ctx, bus, &rt); // op=0x4841
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[6] & 0xFFFFu) - 1u; ctx.d[6] = (ctx.d[6] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01D56C; } // 0x01D594: DBcc
    // 0x01D598: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_01D59A(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_01D59A:;
    ctx.pc = 0x01D59Au; m68k::step_one(ctx, bus, &rt); // op=0x45F9
    ctx.d[6] = uint32_t(int32_t(2)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x01D5A0: MOVEQ
    goto L_01D5AC; // 0x01D5A2: BRA
L_01D5AC:;
    ctx.d[4] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x01D5AC: MOVEQ
    ctx.pc = 0x01D5AEu; m68k::step_one(ctx, bus, &rt); // op=0x43FA
L_01D5B2:;
    ctx.d[2] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x01D5B2: MOVEQ
    ctx.pc = 0x01D5B4u; m68k::step_one(ctx, bus, &rt); // op=0x261A
L_01D5B6:;
    ctx.pc = 0x01D5B6u; m68k::step_one(ctx, bus, &rt); // op=0x9283
    if (m68k_cc(ctx, 0x5u)) goto L_01D5BE; // 0x01D5B8: Bcc
    ctx.pc = 0x01D5BAu; m68k::step_one(ctx, bus, &rt); // op=0x5242
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_01D5B6; // 0x01D5BC: BRA
L_01D5BE:;
    ctx.pc = 0x01D5BEu; m68k::step_one(ctx, bus, &rt); // op=0xD283
    ctx.pc = 0x01D5C0u; m68k::step_one(ctx, bus, &rt); // op=0x4A42
    if (m68k_cc(ctx, 0x7u)) goto L_01D5C8; // 0x01D5C2: Bcc
    ctx.pc = 0x01D5C4u; m68k::step_one(ctx, bus, &rt); // op=0x383C
L_01D5C8:;
    ctx.pc = 0x01D5C8u; m68k::step_one(ctx, bus, &rt); // op=0x4A44
    if (m68k_cc(ctx, 0x7u)) goto L_01D5F6; // 0x01D5CA: Bcc
    ctx.pc = 0x01D5CCu; m68k::step_one(ctx, bus, &rt); // op=0xED4A
    ctx.pc = 0x01D5CEu; m68k::step_one(ctx, bus, &rt); // op=0x2D40
    ctx.pc = 0x01D5D2u; m68k::step_one(ctx, bus, &rt); // op=0x47F1
    ctx.pc = 0x01D5D6u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D5D8u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D5DAu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D5DCu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D5DEu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D5E0u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D5E2u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D5E4u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D5E6u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D5E8u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D5EAu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D5ECu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D5EEu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D5F0u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D5F2u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D5F4u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
L_01D5F6:;
    ctx.pc = 0x01D5F6u; m68k::step_one(ctx, bus, &rt); // op=0x0680
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[6] & 0xFFFFu) - 1u; ctx.d[6] = (ctx.d[6] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01D5B2; } // 0x01D5FC: DBcc
    // 0x01D600: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_01D5A4(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_01D5A4:;
    ctx.pc = 0x01D5A4u; m68k::step_one(ctx, bus, &rt); // op=0x45F9
    ctx.d[6] = uint32_t(int32_t(5)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x01D5AA: MOVEQ
    ctx.d[4] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x01D5AC: MOVEQ
    ctx.pc = 0x01D5AEu; m68k::step_one(ctx, bus, &rt); // op=0x43FA
L_01D5B2:;
    ctx.d[2] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x01D5B2: MOVEQ
    ctx.pc = 0x01D5B4u; m68k::step_one(ctx, bus, &rt); // op=0x261A
L_01D5B6:;
    ctx.pc = 0x01D5B6u; m68k::step_one(ctx, bus, &rt); // op=0x9283
    if (m68k_cc(ctx, 0x5u)) goto L_01D5BE; // 0x01D5B8: Bcc
    ctx.pc = 0x01D5BAu; m68k::step_one(ctx, bus, &rt); // op=0x5242
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_01D5B6; // 0x01D5BC: BRA
L_01D5BE:;
    ctx.pc = 0x01D5BEu; m68k::step_one(ctx, bus, &rt); // op=0xD283
    ctx.pc = 0x01D5C0u; m68k::step_one(ctx, bus, &rt); // op=0x4A42
    if (m68k_cc(ctx, 0x7u)) goto L_01D5C8; // 0x01D5C2: Bcc
    ctx.pc = 0x01D5C4u; m68k::step_one(ctx, bus, &rt); // op=0x383C
L_01D5C8:;
    ctx.pc = 0x01D5C8u; m68k::step_one(ctx, bus, &rt); // op=0x4A44
    if (m68k_cc(ctx, 0x7u)) goto L_01D5F6; // 0x01D5CA: Bcc
    ctx.pc = 0x01D5CCu; m68k::step_one(ctx, bus, &rt); // op=0xED4A
    ctx.pc = 0x01D5CEu; m68k::step_one(ctx, bus, &rt); // op=0x2D40
    ctx.pc = 0x01D5D2u; m68k::step_one(ctx, bus, &rt); // op=0x47F1
    ctx.pc = 0x01D5D6u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D5D8u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D5DAu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D5DCu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D5DEu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D5E0u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D5E2u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D5E4u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D5E6u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D5E8u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D5EAu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D5ECu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D5EEu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D5F0u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D5F2u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D5F4u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
L_01D5F6:;
    ctx.pc = 0x01D5F6u; m68k::step_one(ctx, bus, &rt); // op=0x0680
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[6] & 0xFFFFu) - 1u; ctx.d[6] = (ctx.d[6] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01D5B2; } // 0x01D5FC: DBcc
    // 0x01D600: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_01D602(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_01D602:;
    ctx.pc = 0x01D602u; m68k::step_one(ctx, bus, &rt); // op=0x23FC
    ctx.pc = 0x01D60Cu; m68k::step_one(ctx, bus, &rt); // op=0x4DF9
    ctx.pc = 0x01D612u; m68k::step_one(ctx, bus, &rt); // op=0x45F9
    ctx.d[6] = uint32_t(int32_t(1)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x01D618: MOVEQ
    ctx.d[4] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x01D61A: MOVEQ
    ctx.pc = 0x01D61Cu; m68k::step_one(ctx, bus, &rt); // op=0x43FA
L_01D620:;
    ctx.d[2] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x01D620: MOVEQ
    ctx.pc = 0x01D622u; m68k::step_one(ctx, bus, &rt); // op=0x261A
L_01D624:;
    ctx.pc = 0x01D624u; m68k::step_one(ctx, bus, &rt); // op=0x9283
    if (m68k_cc(ctx, 0x5u)) goto L_01D62C; // 0x01D626: Bcc
    ctx.pc = 0x01D628u; m68k::step_one(ctx, bus, &rt); // op=0x5242
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_01D624; // 0x01D62A: BRA
L_01D62C:;
    ctx.pc = 0x01D62Cu; m68k::step_one(ctx, bus, &rt); // op=0xD283
    ctx.pc = 0x01D62Eu; m68k::step_one(ctx, bus, &rt); // op=0xED4A
    ctx.pc = 0x01D630u; m68k::step_one(ctx, bus, &rt); // op=0x47F1
    ctx.pc = 0x01D634u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D636u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D638u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D63Au; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D63Cu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D63Eu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D640u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D642u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D644u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D646u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D648u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D64Au; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D64Cu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D64Eu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D650u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D652u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[6] & 0xFFFFu) - 1u; ctx.d[6] = (ctx.d[6] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01D620; } // 0x01D654: DBcc
    // 0x01D658: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_01D672(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_01D672:;
    ctx.pc = 0x01D672u; m68k::step_one(ctx, bus, &rt); // op=0x45F9
    ctx.d[6] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x01D678: MOVEQ
    goto L_01D684; // 0x01D67A: BRA
L_01D684:;
    ctx.d[4] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x01D684: MOVEQ
    ctx.pc = 0x01D686u; m68k::step_one(ctx, bus, &rt); // op=0x43FA
L_01D68A:;
    ctx.d[2] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x01D68A: MOVEQ
    ctx.pc = 0x01D68Cu; m68k::step_one(ctx, bus, &rt); // op=0x261A
L_01D68E:;
    ctx.pc = 0x01D68Eu; m68k::step_one(ctx, bus, &rt); // op=0x9283
    if (m68k_cc(ctx, 0x5u)) goto L_01D696; // 0x01D690: Bcc
    ctx.pc = 0x01D692u; m68k::step_one(ctx, bus, &rt); // op=0x5242
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_01D68E; // 0x01D694: BRA
L_01D696:;
    ctx.pc = 0x01D696u; m68k::step_one(ctx, bus, &rt); // op=0xD283
    ctx.pc = 0x01D698u; m68k::step_one(ctx, bus, &rt); // op=0x4A42
    if (m68k_cc(ctx, 0x7u)) goto L_01D6A0; // 0x01D69A: Bcc
    ctx.pc = 0x01D69Cu; m68k::step_one(ctx, bus, &rt); // op=0x383C
L_01D6A0:;
    ctx.pc = 0x01D6A0u; m68k::step_one(ctx, bus, &rt); // op=0xED4A
    ctx.pc = 0x01D6A2u; m68k::step_one(ctx, bus, &rt); // op=0x2D40
    ctx.pc = 0x01D6A6u; m68k::step_one(ctx, bus, &rt); // op=0x47F1
    ctx.pc = 0x01D6AAu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6ACu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6AEu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6B0u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6B2u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6B4u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6B6u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6B8u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6BAu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6BCu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6BEu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6C0u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6C2u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6C4u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6C6u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6C8u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6CAu; m68k::step_one(ctx, bus, &rt); // op=0x0680
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[6] & 0xFFFFu) - 1u; ctx.d[6] = (ctx.d[6] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01D68A; } // 0x01D6D0: DBcc
    // 0x01D6D4: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_01D67C(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_01D67C:;
    ctx.pc = 0x01D67Cu; m68k::step_one(ctx, bus, &rt); // op=0x45F9
    ctx.d[6] = uint32_t(int32_t(1)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x01D682: MOVEQ
    ctx.d[4] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x01D684: MOVEQ
    ctx.pc = 0x01D686u; m68k::step_one(ctx, bus, &rt); // op=0x43FA
L_01D68A:;
    ctx.d[2] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x01D68A: MOVEQ
    ctx.pc = 0x01D68Cu; m68k::step_one(ctx, bus, &rt); // op=0x261A
L_01D68E:;
    ctx.pc = 0x01D68Eu; m68k::step_one(ctx, bus, &rt); // op=0x9283
    if (m68k_cc(ctx, 0x5u)) goto L_01D696; // 0x01D690: Bcc
    ctx.pc = 0x01D692u; m68k::step_one(ctx, bus, &rt); // op=0x5242
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_01D68E; // 0x01D694: BRA
L_01D696:;
    ctx.pc = 0x01D696u; m68k::step_one(ctx, bus, &rt); // op=0xD283
    ctx.pc = 0x01D698u; m68k::step_one(ctx, bus, &rt); // op=0x4A42
    if (m68k_cc(ctx, 0x7u)) goto L_01D6A0; // 0x01D69A: Bcc
    ctx.pc = 0x01D69Cu; m68k::step_one(ctx, bus, &rt); // op=0x383C
L_01D6A0:;
    ctx.pc = 0x01D6A0u; m68k::step_one(ctx, bus, &rt); // op=0xED4A
    ctx.pc = 0x01D6A2u; m68k::step_one(ctx, bus, &rt); // op=0x2D40
    ctx.pc = 0x01D6A6u; m68k::step_one(ctx, bus, &rt); // op=0x47F1
    ctx.pc = 0x01D6AAu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6ACu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6AEu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6B0u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6B2u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6B4u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6B6u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6B8u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6BAu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6BCu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6BEu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6C0u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6C2u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6C4u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6C6u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6C8u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D6CAu; m68k::step_one(ctx, bus, &rt); // op=0x0680
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[6] & 0xFFFFu) - 1u; ctx.d[6] = (ctx.d[6] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01D68A; } // 0x01D6D0: DBcc
    // 0x01D6D4: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
}

void sub_01D6D6(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_01D6D6:;
    ctx.pc = 0x01D6D6u; m68k::step_one(ctx, bus, &rt); // op=0x45F9
    ctx.d[6] = uint32_t(int32_t(3)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x01D6DC: MOVEQ
    ctx.d[4] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x01D6DE: MOVEQ
    ctx.pc = 0x01D6E0u; m68k::step_one(ctx, bus, &rt); // op=0x43FA
L_01D6E4:;
    ctx.d[2] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x01D6E4: MOVEQ
    ctx.pc = 0x01D6E6u; m68k::step_one(ctx, bus, &rt); // op=0x261A
L_01D6E8:;
    ctx.pc = 0x01D6E8u; m68k::step_one(ctx, bus, &rt); // op=0x9283
    if (m68k_cc(ctx, 0x5u)) goto L_01D6F0; // 0x01D6EA: Bcc
    ctx.pc = 0x01D6ECu; m68k::step_one(ctx, bus, &rt); // op=0x5242
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_01D6E8; // 0x01D6EE: BRA
L_01D6F0:;
    ctx.pc = 0x01D6F0u; m68k::step_one(ctx, bus, &rt); // op=0xD283
    ctx.pc = 0x01D6F2u; m68k::step_one(ctx, bus, &rt); // op=0x4A42
    if (m68k_cc(ctx, 0x7u)) goto L_01D6FA; // 0x01D6F4: Bcc
    ctx.pc = 0x01D6F6u; m68k::step_one(ctx, bus, &rt); // op=0x383C
L_01D6FA:;
    ctx.pc = 0x01D6FAu; m68k::step_one(ctx, bus, &rt); // op=0x4A44
    if (m68k_cc(ctx, 0x7u)) goto L_01D72A; // 0x01D6FC: Bcc
    ctx.pc = 0x01D6FEu; m68k::step_one(ctx, bus, &rt); // op=0xED4A
    ctx.pc = 0x01D700u; m68k::step_one(ctx, bus, &rt); // op=0x47F1
    ctx.pc = 0x01D704u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D706u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D708u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D70Au; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D70Cu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D70Eu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D710u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D712u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D714u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D716u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D718u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D71Au; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D71Cu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D71Eu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D720u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D722u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
L_01D724:;
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[6] & 0xFFFFu) - 1u; ctx.d[6] = (ctx.d[6] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01D6E4; } // 0x01D724: DBcc
    // 0x01D728: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_01D72A:;
    ctx.d[5] = uint32_t(int32_t(15)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x01D72A: MOVEQ
L_01D72C:;
    ctx.pc = 0x01D72Cu; m68k::step_one(ctx, bus, &rt); // op=0x2CBC
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[5] & 0xFFFFu) - 1u; ctx.d[5] = (ctx.d[5] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01D72C; } // 0x01D732: DBcc
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_01D724; // 0x01D736: BRA
}

void sub_01D738(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_01D738:;
    ctx.pc = 0x01D738u; m68k::step_one(ctx, bus, &rt); // op=0x203C
    ctx.d[1] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x01D73E: MOVEQ
    ctx.pc = 0x01D740u; m68k::step_one(ctx, bus, &rt); // op=0x1238
    ctx.pc = 0x01D744u; m68k::step_one(ctx, bus, &rt); // op=0x45F9
    ctx.d[6] = uint32_t(int32_t(1)); ctx.set_nz(ctx.d[6], 32); ctx.sr &= ~0x03u; // 0x01D74A: MOVEQ
    ctx.d[4] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x01D74C: MOVEQ
    ctx.pc = 0x01D74Eu; m68k::step_one(ctx, bus, &rt); // op=0x43FA
L_01D752:;
    ctx.pc = 0x01D752u; m68k::step_one(ctx, bus, &rt); // op=0x2D40
    ctx.d[2] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[2], 32); ctx.sr &= ~0x03u; // 0x01D756: MOVEQ
    ctx.pc = 0x01D758u; m68k::step_one(ctx, bus, &rt); // op=0x261A
L_01D75A:;
    ctx.pc = 0x01D75Au; m68k::step_one(ctx, bus, &rt); // op=0x9283
    if (m68k_cc(ctx, 0x5u)) goto L_01D762; // 0x01D75C: Bcc
    ctx.pc = 0x01D75Eu; m68k::step_one(ctx, bus, &rt); // op=0x5242
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_01D75A; // 0x01D760: BRA
L_01D762:;
    ctx.pc = 0x01D762u; m68k::step_one(ctx, bus, &rt); // op=0xD283
    ctx.pc = 0x01D764u; m68k::step_one(ctx, bus, &rt); // op=0x4A42
    if (m68k_cc(ctx, 0x7u)) goto L_01D76C; // 0x01D766: Bcc
    ctx.pc = 0x01D768u; m68k::step_one(ctx, bus, &rt); // op=0x383C
L_01D76C:;
    ctx.pc = 0x01D76Cu; m68k::step_one(ctx, bus, &rt); // op=0x4A44
    if (m68k_cc(ctx, 0x7u)) goto L_01D792; // 0x01D76E: Bcc
L_01D770:;
    ctx.pc = 0x01D770u; m68k::step_one(ctx, bus, &rt); // op=0xEB4A
    ctx.pc = 0x01D772u; m68k::step_one(ctx, bus, &rt); // op=0x47F1
    ctx.pc = 0x01D776u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D778u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D77Au; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D77Cu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D77Eu; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D780u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D782u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
    ctx.pc = 0x01D784u; m68k::step_one(ctx, bus, &rt); // op=0x2C9B
L_01D786:;
    ctx.pc = 0x01D786u; m68k::step_one(ctx, bus, &rt); // op=0x0680
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[6] & 0xFFFFu) - 1u; ctx.d[6] = (ctx.d[6] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01D752; } // 0x01D78C: DBcc
    // 0x01D790: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_01D792:;
    ctx.pc = 0x01D792u; m68k::step_one(ctx, bus, &rt); // op=0x4A46
    if (m68k_cc(ctx, 0x7u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_01D770; } // 0x01D794: Bcc
    ctx.d[5] = uint32_t(int32_t(7)); ctx.set_nz(ctx.d[5], 32); ctx.sr &= ~0x03u; // 0x01D796: MOVEQ
L_01D798:;
    ctx.pc = 0x01D798u; m68k::step_one(ctx, bus, &rt); // op=0x2CBC
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[5] & 0xFFFFu) - 1u; ctx.d[5] = (ctx.d[5] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_01D798; } // 0x01D79E: DBcc
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_01D786; // 0x01D7A2: BRA
}

void sub_0705E2(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {
    uint32_t _spin = 0;
L_0705E2:;
    ctx.pc = 0x0705E2u; m68k::step_one(ctx, bus, &rt); // op=0x33FC
    // 0x0705EA: NOP
    // 0x0705EC: NOP
    // 0x0705EE: NOP
L_0705F0:;
    ctx.pc = 0x0705F0u; m68k::step_one(ctx, bus, &rt); // op=0x0839
    if (m68k_cc(ctx, 0x6u)) { if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_0705F0; } // 0x0705F8: Bcc
    ctx.pc = 0x0705FAu; m68k::step_one(ctx, bus, &rt); // op=0x0839
    if (m68k_cc(ctx, 0x7u)) goto L_070618; // 0x070602: Bcc
    ctx.pc = 0x070604u; m68k::step_one(ctx, bus, &rt); // op=0x33FC
    // 0x07060C: NOP
    // 0x07060E: NOP
    // 0x070610: NOP
    // 0x070612: NOP
    // 0x070614: NOP
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_0705E2; // 0x070616: BRA
L_070618:;
    ctx.pc = 0x070618u; m68k::step_one(ctx, bus, &rt); // op=0x4DF9
    ctx.pc = 0x07061Eu; m68k::step_one(ctx, bus, &rt); // op=0x422E
    ctx.pc = 0x070622u; m68k::step_one(ctx, bus, &rt); // op=0x4A2E
    if (m68k_cc(ctx, 0x6u)) goto L_0708E6; // 0x070626: Bcc
    ctx.pc = 0x07062Au; m68k::step_one(ctx, bus, &rt); // op=0x532E
    if (m68k_cc(ctx, 0x6u)) goto L_070634; // 0x07062E: Bcc
    ctx.pc = 0x070630u; m68k::step_one(ctx, bus, &rt);  // 0x070630: indirect
L_070634:;
    ctx.pc = 0x070634u; m68k::step_one(ctx, bus, &rt); // op=0x102E
    if (m68k_cc(ctx, 0x7u)) goto L_07063E; // 0x070638: Bcc
    ctx.pc = 0x07063Au; m68k::step_one(ctx, bus, &rt);  // 0x07063A: indirect
L_07063E:;
    ctx.pc = 0x07063Eu; m68k::step_one(ctx, bus, &rt); // op=0x4A2E
    if (m68k_cc(ctx, 0x7u)) goto L_070648; // 0x070642: Bcc
    ctx.pc = 0x070644u; m68k::step_one(ctx, bus, &rt);  // 0x070644: indirect
L_070648:;
    ctx.pc = 0x070648u; m68k::step_one(ctx, bus, &rt); // op=0x4A6E
    if (m68k_cc(ctx, 0x7u)) goto L_070652; // 0x07064C: Bcc
    ctx.pc = 0x07064Eu; m68k::step_one(ctx, bus, &rt);  // 0x07064E: indirect
L_070652:;
    ctx.pc = 0x070652u; m68k::step_one(ctx, bus, &rt); // op=0x0C2E
    if (m68k_cc(ctx, 0x7u)) goto L_07065E; // 0x070658: Bcc
    ctx.pc = 0x07065Au; m68k::step_one(ctx, bus, &rt);  // 0x07065A: indirect
L_07065E:;
    ctx.pc = 0x07065Eu; m68k::step_one(ctx, bus, &rt); // op=0x4BEE
    ctx.pc = 0x070662u; m68k::step_one(ctx, bus, &rt); // op=0x4A15
    if (m68k_cc(ctx, 0xAu)) goto L_07066A; // 0x070664: Bcc
    ctx.pc = 0x070666u; m68k::step_one(ctx, bus, &rt);  // 0x070666: indirect
L_07066A:;
    ctx.pc = 0x07066Au; m68k::step_one(ctx, bus, &rt); // op=0x422E
    ctx.d[7] = uint32_t(int32_t(5)); ctx.set_nz(ctx.d[7], 32); ctx.sr &= ~0x03u; // 0x07066E: MOVEQ
L_070670:;
    ctx.pc = 0x070670u; m68k::step_one(ctx, bus, &rt); // op=0xDAFC
    ctx.pc = 0x070674u; m68k::step_one(ctx, bus, &rt); // op=0x4A15
    if (m68k_cc(ctx, 0xAu)) goto L_07067C; // 0x070676: Bcc
    ctx.pc = 0x070678u; m68k::step_one(ctx, bus, &rt);  // 0x070678: indirect
L_07067C:;
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[7] & 0xFFFFu) - 1u; ctx.d[7] = (ctx.d[7] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_070670; } // 0x07067C: DBcc
    ctx.d[7] = uint32_t(int32_t(2)); ctx.set_nz(ctx.d[7], 32); ctx.sr &= ~0x03u; // 0x070680: MOVEQ
L_070682:;
    ctx.pc = 0x070682u; m68k::step_one(ctx, bus, &rt); // op=0xDAFC
    ctx.pc = 0x070686u; m68k::step_one(ctx, bus, &rt); // op=0x4A15
    if (m68k_cc(ctx, 0xAu)) goto L_07068E; // 0x070688: Bcc
    ctx.pc = 0x07068Au; m68k::step_one(ctx, bus, &rt);  // 0x07068A: indirect
L_07068E:;
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[7] & 0xFFFFu) - 1u; ctx.d[7] = (ctx.d[7] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_070682; } // 0x07068E: DBcc
    ctx.pc = 0x070692u; m68k::step_one(ctx, bus, &rt); // op=0x1D7C
    ctx.d[7] = uint32_t(int32_t(2)); ctx.set_nz(ctx.d[7], 32); ctx.sr &= ~0x03u; // 0x070698: MOVEQ
L_07069A:;
    ctx.pc = 0x07069Au; m68k::step_one(ctx, bus, &rt); // op=0xDAFC
    ctx.pc = 0x07069Eu; m68k::step_one(ctx, bus, &rt); // op=0x4A15
    if (m68k_cc(ctx, 0xAu)) goto L_0706A6; // 0x0706A0: Bcc
    ctx.pc = 0x0706A2u; m68k::step_one(ctx, bus, &rt);  // 0x0706A2: indirect
L_0706A6:;
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[7] & 0xFFFFu) - 1u; ctx.d[7] = (ctx.d[7] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_07069A; } // 0x0706A6: DBcc
    ctx.d[7] = uint32_t(int32_t(2)); ctx.set_nz(ctx.d[7], 32); ctx.sr &= ~0x03u; // 0x0706AA: MOVEQ
L_0706AC:;
    ctx.pc = 0x0706ACu; m68k::step_one(ctx, bus, &rt); // op=0xDAFC
    ctx.pc = 0x0706B0u; m68k::step_one(ctx, bus, &rt); // op=0x4A15
    if (m68k_cc(ctx, 0xAu)) goto L_0706B8; // 0x0706B2: Bcc
    ctx.pc = 0x0706B4u; m68k::step_one(ctx, bus, &rt);  // 0x0706B4: indirect
L_0706B8:;
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[7] & 0xFFFFu) - 1u; ctx.d[7] = (ctx.d[7] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_0706AC; } // 0x0706B8: DBcc
    ctx.pc = 0x0706BCu; m68k::step_one(ctx, bus, &rt); // op=0x1D7C
    ctx.pc = 0x0706C2u; m68k::step_one(ctx, bus, &rt); // op=0xDAFC
    ctx.pc = 0x0706C6u; m68k::step_one(ctx, bus, &rt); // op=0x4A15
    if (m68k_cc(ctx, 0xAu)) goto L_0706CE; // 0x0706C8: Bcc
    ctx.pc = 0x0706CAu; m68k::step_one(ctx, bus, &rt);  // 0x0706CA: indirect
L_0706CE:;
    ctx.pc = 0x0706CEu; m68k::step_one(ctx, bus, &rt); // op=0xDAFC
    ctx.pc = 0x0706D2u; m68k::step_one(ctx, bus, &rt); // op=0x4A15
    if (m68k_cc(ctx, 0xAu)) goto L_0706DA; // 0x0706D4: Bcc
    ctx.pc = 0x0706D6u; m68k::step_one(ctx, bus, &rt);  // 0x0706D6: indirect
L_0706DA:;
    ctx.pc = 0x0706DAu; m68k::step_one(ctx, bus, &rt); // op=0x33FC
    // 0x0706E2: RTS
    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;
L_0708E6:;
    if (m68k_cc(ctx, 0xBu)) goto L_07092A; // 0x0708E6: Bcc
    ctx.pc = 0x0708E8u; m68k::step_one(ctx, bus, &rt); // op=0x0C2E
    if (m68k_cc(ctx, 0x7u)) goto L_070994; // 0x0708EE: Bcc
    ctx.pc = 0x0708F2u; m68k::step_one(ctx, bus, &rt); // op=0x1D7C
    ctx.d[3] = uint32_t(int32_t(2)); ctx.set_nz(ctx.d[3], 32); ctx.sr &= ~0x03u; // 0x0708F8: MOVEQ
    ctx.pc = 0x0708FAu; m68k::step_one(ctx, bus, &rt); // op=0x103C
    ctx.d[1] = uint32_t(int32_t(0)); ctx.set_nz(ctx.d[1], 32); ctx.sr &= ~0x03u; // 0x0708FE: MOVEQ
L_070900:;
    ctx.pc = 0x070900u; m68k::step_one(ctx, bus, &rt);  // 0x070900: indirect
    ctx.pc = 0x070904u; m68k::step_one(ctx, bus, &rt);  // 0x070904: indirect
    ctx.pc = 0x070908u; m68k::step_one(ctx, bus, &rt); // op=0x5200
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[3] & 0xFFFFu) - 1u; ctx.d[3] = (ctx.d[3] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_070900; } // 0x07090A: DBcc
    ctx.d[3] = uint32_t(int32_t(2)); ctx.set_nz(ctx.d[3], 32); ctx.sr &= ~0x03u; // 0x07090E: MOVEQ
    ctx.d[0] = uint32_t(int32_t(40)); ctx.set_nz(ctx.d[0], 32); ctx.sr &= ~0x03u; // 0x070910: MOVEQ
L_070912:;
    ctx.pc = 0x070912u; m68k::step_one(ctx, bus, &rt); // op=0x1203
    ctx.pc = 0x070914u; m68k::step_one(ctx, bus, &rt);  // 0x070914: indirect
    ctx.pc = 0x070918u; m68k::step_one(ctx, bus, &rt); // op=0x5801
    ctx.pc = 0x07091Au; m68k::step_one(ctx, bus, &rt);  // 0x07091A: indirect
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[3] & 0xFFFFu) - 1u; ctx.d[3] = (ctx.d[3] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_070912; } // 0x07091E: DBcc
    ctx.pc = 0x070922u; m68k::step_one(ctx, bus, &rt);  // 0x070922: indirect
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_0706DA; // 0x070926: BRA
L_07092A:;
    ctx.pc = 0x07092Au; m68k::step_one(ctx, bus, &rt); // op=0x422E
    ctx.d[3] = uint32_t(int32_t(48)); ctx.set_nz(ctx.d[3], 32); ctx.sr &= ~0x03u; // 0x07092E: MOVEQ
    ctx.pc = 0x070930u; m68k::step_one(ctx, bus, &rt); // op=0x4BEE
    ctx.d[4] = uint32_t(int32_t(6)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x070934: MOVEQ
L_070936:;
    ctx.pc = 0x070936u; m68k::step_one(ctx, bus, &rt); // op=0x0815
    if (m68k_cc(ctx, 0x7u)) goto L_07094E; // 0x07093A: Bcc
    ctx.pc = 0x07093Cu; m68k::step_one(ctx, bus, &rt); // op=0x0815
    if (m68k_cc(ctx, 0x6u)) goto L_07094E; // 0x070940: Bcc
    ctx.pc = 0x070942u; m68k::step_one(ctx, bus, &rt); // op=0x103C
    ctx.pc = 0x070946u; m68k::step_one(ctx, bus, &rt); // op=0x122D
    ctx.pc = 0x07094Au; m68k::step_one(ctx, bus, &rt);  // 0x07094A: indirect
L_07094E:;
    ctx.pc = 0x07094Eu; m68k::step_one(ctx, bus, &rt); // op=0xDAC3
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[4] & 0xFFFFu) - 1u; ctx.d[4] = (ctx.d[4] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_070936; } // 0x070950: DBcc
    ctx.pc = 0x070954u; m68k::step_one(ctx, bus, &rt); // op=0x4BEE
    ctx.d[4] = uint32_t(int32_t(2)); ctx.set_nz(ctx.d[4], 32); ctx.sr &= ~0x03u; // 0x070958: MOVEQ
L_07095A:;
    ctx.pc = 0x07095Au; m68k::step_one(ctx, bus, &rt); // op=0x0815
    if (m68k_cc(ctx, 0x7u)) goto L_070972; // 0x07095E: Bcc
    ctx.pc = 0x070960u; m68k::step_one(ctx, bus, &rt); // op=0x0815
    if (m68k_cc(ctx, 0x6u)) goto L_070972; // 0x070964: Bcc
    ctx.pc = 0x070966u; m68k::step_one(ctx, bus, &rt); // op=0x103C
    ctx.pc = 0x07096Au; m68k::step_one(ctx, bus, &rt); // op=0x122D
    ctx.pc = 0x07096Eu; m68k::step_one(ctx, bus, &rt);  // 0x07096E: indirect
L_070972:;
    ctx.pc = 0x070972u; m68k::step_one(ctx, bus, &rt); // op=0xDAC3
    if (!m68k_cc(ctx, 0x1u)) { uint16_t _c = uint16_t(ctx.d[4] & 0xFFFFu) - 1u; ctx.d[4] = (ctx.d[4] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_07095A; } // 0x070974: DBcc
    ctx.pc = 0x070978u; m68k::step_one(ctx, bus, &rt); // op=0x4BEE
    ctx.pc = 0x07097Cu; m68k::step_one(ctx, bus, &rt); // op=0x0815
    if (m68k_cc(ctx, 0x7u)) goto L_070994; // 0x070980: Bcc
    ctx.pc = 0x070982u; m68k::step_one(ctx, bus, &rt); // op=0x0815
    if (m68k_cc(ctx, 0x6u)) goto L_070994; // 0x070986: Bcc
    ctx.pc = 0x070988u; m68k::step_one(ctx, bus, &rt); // op=0x103C
    ctx.pc = 0x07098Cu; m68k::step_one(ctx, bus, &rt); // op=0x122D
    ctx.pc = 0x070990u; m68k::step_one(ctx, bus, &rt);  // 0x070990: indirect
L_070994:;
    if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_0706DA; // 0x070994: BRA
}

void register_all_lifted(GenesisRuntime& rt) {
    static GenesisRuntime* s_rt = nullptr; s_rt = &rt;
    rt.register_function(0x000206u, [](M68kContext& c, GenesisBus& b) { sub_000206(c, b, *s_rt); });
    rt.register_function(0x000396u, [](M68kContext& c, GenesisBus& b) { sub_000396(c, b, *s_rt); });
    rt.register_function(0x000B10u, [](M68kContext& c, GenesisBus& b) { sub_000B10(c, b, *s_rt); });
    rt.register_function(0x000B6Eu, [](M68kContext& c, GenesisBus& b) { sub_000B6E(c, b, *s_rt); });
    rt.register_function(0x000D84u, [](M68kContext& c, GenesisBus& b) { sub_000D84(c, b, *s_rt); });
    rt.register_function(0x001126u, [](M68kContext& c, GenesisBus& b) { sub_001126(c, b, *s_rt); });
    rt.register_function(0x0011B6u, [](M68kContext& c, GenesisBus& b) { sub_0011B6(c, b, *s_rt); });
    rt.register_function(0x001222u, [](M68kContext& c, GenesisBus& b) { sub_001222(c, b, *s_rt); });
    rt.register_function(0x0012C4u, [](M68kContext& c, GenesisBus& b) { sub_0012C4(c, b, *s_rt); });
    rt.register_function(0x00134Au, [](M68kContext& c, GenesisBus& b) { sub_00134A(c, b, *s_rt); });
    rt.register_function(0x00138Eu, [](M68kContext& c, GenesisBus& b) { sub_00138E(c, b, *s_rt); });
    rt.register_function(0x001394u, [](M68kContext& c, GenesisBus& b) { sub_001394(c, b, *s_rt); });
    rt.register_function(0x0013A0u, [](M68kContext& c, GenesisBus& b) { sub_0013A0(c, b, *s_rt); });
    rt.register_function(0x001418u, [](M68kContext& c, GenesisBus& b) { sub_001418(c, b, *s_rt); });
    rt.register_function(0x001438u, [](M68kContext& c, GenesisBus& b) { sub_001438(c, b, *s_rt); });
    rt.register_function(0x001482u, [](M68kContext& c, GenesisBus& b) { sub_001482(c, b, *s_rt); });
    rt.register_function(0x0014C4u, [](M68kContext& c, GenesisBus& b) { sub_0014C4(c, b, *s_rt); });
    rt.register_function(0x001526u, [](M68kContext& c, GenesisBus& b) { sub_001526(c, b, *s_rt); });
    rt.register_function(0x001578u, [](M68kContext& c, GenesisBus& b) { sub_001578(c, b, *s_rt); });
    rt.register_function(0x0015AAu, [](M68kContext& c, GenesisBus& b) { sub_0015AA(c, b, *s_rt); });
    rt.register_function(0x0015D6u, [](M68kContext& c, GenesisBus& b) { sub_0015D6(c, b, *s_rt); });
    rt.register_function(0x0015E4u, [](M68kContext& c, GenesisBus& b) { sub_0015E4(c, b, *s_rt); });
    rt.register_function(0x001656u, [](M68kContext& c, GenesisBus& b) { sub_001656(c, b, *s_rt); });
    rt.register_function(0x0016E4u, [](M68kContext& c, GenesisBus& b) { sub_0016E4(c, b, *s_rt); });
    rt.register_function(0x001716u, [](M68kContext& c, GenesisBus& b) { sub_001716(c, b, *s_rt); });
    rt.register_function(0x0017ACu, [](M68kContext& c, GenesisBus& b) { sub_0017AC(c, b, *s_rt); });
    rt.register_function(0x001884u, [](M68kContext& c, GenesisBus& b) { sub_001884(c, b, *s_rt); });
    rt.register_function(0x001894u, [](M68kContext& c, GenesisBus& b) { sub_001894(c, b, *s_rt); });
    rt.register_function(0x001934u, [](M68kContext& c, GenesisBus& b) { sub_001934(c, b, *s_rt); });
    rt.register_function(0x001946u, [](M68kContext& c, GenesisBus& b) { sub_001946(c, b, *s_rt); });
    rt.register_function(0x001954u, [](M68kContext& c, GenesisBus& b) { sub_001954(c, b, *s_rt); });
    rt.register_function(0x001D80u, [](M68kContext& c, GenesisBus& b) { sub_001D80(c, b, *s_rt); });
    rt.register_function(0x001D86u, [](M68kContext& c, GenesisBus& b) { sub_001D86(c, b, *s_rt); });
    rt.register_function(0x001DB8u, [](M68kContext& c, GenesisBus& b) { sub_001DB8(c, b, *s_rt); });
    rt.register_function(0x001DFAu, [](M68kContext& c, GenesisBus& b) { sub_001DFA(c, b, *s_rt); });
    rt.register_function(0x001E26u, [](M68kContext& c, GenesisBus& b) { sub_001E26(c, b, *s_rt); });
    rt.register_function(0x001E46u, [](M68kContext& c, GenesisBus& b) { sub_001E46(c, b, *s_rt); });
    rt.register_function(0x001E74u, [](M68kContext& c, GenesisBus& b) { sub_001E74(c, b, *s_rt); });
    rt.register_function(0x001EA4u, [](M68kContext& c, GenesisBus& b) { sub_001EA4(c, b, *s_rt); });
    rt.register_function(0x001EDEu, [](M68kContext& c, GenesisBus& b) { sub_001EDE(c, b, *s_rt); });
    rt.register_function(0x001F20u, [](M68kContext& c, GenesisBus& b) { sub_001F20(c, b, *s_rt); });
    rt.register_function(0x001F50u, [](M68kContext& c, GenesisBus& b) { sub_001F50(c, b, *s_rt); });
    rt.register_function(0x001F70u, [](M68kContext& c, GenesisBus& b) { sub_001F70(c, b, *s_rt); });
    rt.register_function(0x001F9Eu, [](M68kContext& c, GenesisBus& b) { sub_001F9E(c, b, *s_rt); });
    rt.register_function(0x001FDEu, [](M68kContext& c, GenesisBus& b) { sub_001FDE(c, b, *s_rt); });
    rt.register_function(0x0020D0u, [](M68kContext& c, GenesisBus& b) { sub_0020D0(c, b, *s_rt); });
    rt.register_function(0x0020ECu, [](M68kContext& c, GenesisBus& b) { sub_0020EC(c, b, *s_rt); });
    rt.register_function(0x002104u, [](M68kContext& c, GenesisBus& b) { sub_002104(c, b, *s_rt); });
    rt.register_function(0x002120u, [](M68kContext& c, GenesisBus& b) { sub_002120(c, b, *s_rt); });
    rt.register_function(0x00297Cu, [](M68kContext& c, GenesisBus& b) { sub_00297C(c, b, *s_rt); });
    rt.register_function(0x002984u, [](M68kContext& c, GenesisBus& b) { sub_002984(c, b, *s_rt); });
    rt.register_function(0x0029B6u, [](M68kContext& c, GenesisBus& b) { sub_0029B6(c, b, *s_rt); });
    rt.register_function(0x002DC4u, [](M68kContext& c, GenesisBus& b) { sub_002DC4(c, b, *s_rt); });
    rt.register_function(0x002EE8u, [](M68kContext& c, GenesisBus& b) { sub_002EE8(c, b, *s_rt); });
    rt.register_function(0x00346Eu, [](M68kContext& c, GenesisBus& b) { sub_00346E(c, b, *s_rt); });
    rt.register_function(0x0034F4u, [](M68kContext& c, GenesisBus& b) { sub_0034F4(c, b, *s_rt); });
    rt.register_function(0x003580u, [](M68kContext& c, GenesisBus& b) { sub_003580(c, b, *s_rt); });
    rt.register_function(0x003592u, [](M68kContext& c, GenesisBus& b) { sub_003592(c, b, *s_rt); });
    rt.register_function(0x0037AEu, [](M68kContext& c, GenesisBus& b) { sub_0037AE(c, b, *s_rt); });
    rt.register_function(0x003BE8u, [](M68kContext& c, GenesisBus& b) { sub_003BE8(c, b, *s_rt); });
    rt.register_function(0x003C4Au, [](M68kContext& c, GenesisBus& b) { sub_003C4A(c, b, *s_rt); });
    rt.register_function(0x003C74u, [](M68kContext& c, GenesisBus& b) { sub_003C74(c, b, *s_rt); });
    rt.register_function(0x003E4Au, [](M68kContext& c, GenesisBus& b) { sub_003E4A(c, b, *s_rt); });
    rt.register_function(0x003F4Cu, [](M68kContext& c, GenesisBus& b) { sub_003F4C(c, b, *s_rt); });
    rt.register_function(0x003FE8u, [](M68kContext& c, GenesisBus& b) { sub_003FE8(c, b, *s_rt); });
    rt.register_function(0x004108u, [](M68kContext& c, GenesisBus& b) { sub_004108(c, b, *s_rt); });
    rt.register_function(0x004130u, [](M68kContext& c, GenesisBus& b) { sub_004130(c, b, *s_rt); });
    rt.register_function(0x004186u, [](M68kContext& c, GenesisBus& b) { sub_004186(c, b, *s_rt); });
    rt.register_function(0x004216u, [](M68kContext& c, GenesisBus& b) { sub_004216(c, b, *s_rt); });
    rt.register_function(0x004284u, [](M68kContext& c, GenesisBus& b) { sub_004284(c, b, *s_rt); });
    rt.register_function(0x0045ECu, [](M68kContext& c, GenesisBus& b) { sub_0045EC(c, b, *s_rt); });
    rt.register_function(0x0048ACu, [](M68kContext& c, GenesisBus& b) { sub_0048AC(c, b, *s_rt); });
    rt.register_function(0x004972u, [](M68kContext& c, GenesisBus& b) { sub_004972(c, b, *s_rt); });
    rt.register_function(0x004BF4u, [](M68kContext& c, GenesisBus& b) { sub_004BF4(c, b, *s_rt); });
    rt.register_function(0x004CF0u, [](M68kContext& c, GenesisBus& b) { sub_004CF0(c, b, *s_rt); });
    rt.register_function(0x0050F4u, [](M68kContext& c, GenesisBus& b) { sub_0050F4(c, b, *s_rt); });
    rt.register_function(0x00537Eu, [](M68kContext& c, GenesisBus& b) { sub_00537E(c, b, *s_rt); });
    rt.register_function(0x00580Cu, [](M68kContext& c, GenesisBus& b) { sub_00580C(c, b, *s_rt); });
    rt.register_function(0x0058E0u, [](M68kContext& c, GenesisBus& b) { sub_0058E0(c, b, *s_rt); });
    rt.register_function(0x005F06u, [](M68kContext& c, GenesisBus& b) { sub_005F06(c, b, *s_rt); });
    rt.register_function(0x006234u, [](M68kContext& c, GenesisBus& b) { sub_006234(c, b, *s_rt); });
    rt.register_function(0x00625Eu, [](M68kContext& c, GenesisBus& b) { sub_00625E(c, b, *s_rt); });
    rt.register_function(0x0062F8u, [](M68kContext& c, GenesisBus& b) { sub_0062F8(c, b, *s_rt); });
    rt.register_function(0x006358u, [](M68kContext& c, GenesisBus& b) { sub_006358(c, b, *s_rt); });
    rt.register_function(0x006984u, [](M68kContext& c, GenesisBus& b) { sub_006984(c, b, *s_rt); });
    rt.register_function(0x0069B2u, [](M68kContext& c, GenesisBus& b) { sub_0069B2(c, b, *s_rt); });
    rt.register_function(0x006A72u, [](M68kContext& c, GenesisBus& b) { sub_006A72(c, b, *s_rt); });
    rt.register_function(0x006CC8u, [](M68kContext& c, GenesisBus& b) { sub_006CC8(c, b, *s_rt); });
    rt.register_function(0x006CFCu, [](M68kContext& c, GenesisBus& b) { sub_006CFC(c, b, *s_rt); });
    rt.register_function(0x006D5Cu, [](M68kContext& c, GenesisBus& b) { sub_006D5C(c, b, *s_rt); });
    rt.register_function(0x006E3Cu, [](M68kContext& c, GenesisBus& b) { sub_006E3C(c, b, *s_rt); });
    rt.register_function(0x006ED8u, [](M68kContext& c, GenesisBus& b) { sub_006ED8(c, b, *s_rt); });
    rt.register_function(0x006FD6u, [](M68kContext& c, GenesisBus& b) { sub_006FD6(c, b, *s_rt); });
    rt.register_function(0x00715Au, [](M68kContext& c, GenesisBus& b) { sub_00715A(c, b, *s_rt); });
    rt.register_function(0x00715Cu, [](M68kContext& c, GenesisBus& b) { sub_00715C(c, b, *s_rt); });
    rt.register_function(0x007186u, [](M68kContext& c, GenesisBus& b) { sub_007186(c, b, *s_rt); });
    rt.register_function(0x0071B0u, [](M68kContext& c, GenesisBus& b) { sub_0071B0(c, b, *s_rt); });
    rt.register_function(0x0071B2u, [](M68kContext& c, GenesisBus& b) { sub_0071B2(c, b, *s_rt); });
    rt.register_function(0x0071DEu, [](M68kContext& c, GenesisBus& b) { sub_0071DE(c, b, *s_rt); });
    rt.register_function(0x00725Cu, [](M68kContext& c, GenesisBus& b) { sub_00725C(c, b, *s_rt); });
    rt.register_function(0x00725Eu, [](M68kContext& c, GenesisBus& b) { sub_00725E(c, b, *s_rt); });
    rt.register_function(0x0072A6u, [](M68kContext& c, GenesisBus& b) { sub_0072A6(c, b, *s_rt); });
    rt.register_function(0x0072A8u, [](M68kContext& c, GenesisBus& b) { sub_0072A8(c, b, *s_rt); });
    rt.register_function(0x0072DEu, [](M68kContext& c, GenesisBus& b) { sub_0072DE(c, b, *s_rt); });
    rt.register_function(0x00732Au, [](M68kContext& c, GenesisBus& b) { sub_00732A(c, b, *s_rt); });
    rt.register_function(0x0073ECu, [](M68kContext& c, GenesisBus& b) { sub_0073EC(c, b, *s_rt); });
    rt.register_function(0x007422u, [](M68kContext& c, GenesisBus& b) { sub_007422(c, b, *s_rt); });
    rt.register_function(0x00748Eu, [](M68kContext& c, GenesisBus& b) { sub_00748E(c, b, *s_rt); });
    rt.register_function(0x0074AEu, [](M68kContext& c, GenesisBus& b) { sub_0074AE(c, b, *s_rt); });
    rt.register_function(0x0074E8u, [](M68kContext& c, GenesisBus& b) { sub_0074E8(c, b, *s_rt); });
    rt.register_function(0x00754Cu, [](M68kContext& c, GenesisBus& b) { sub_00754C(c, b, *s_rt); });
    rt.register_function(0x00756Au, [](M68kContext& c, GenesisBus& b) { sub_00756A(c, b, *s_rt); });
    rt.register_function(0x00DAE8u, [](M68kContext& c, GenesisBus& b) { sub_00DAE8(c, b, *s_rt); });
    rt.register_function(0x00DAF8u, [](M68kContext& c, GenesisBus& b) { sub_00DAF8(c, b, *s_rt); });
    rt.register_function(0x00DDB8u, [](M68kContext& c, GenesisBus& b) { sub_00DDB8(c, b, *s_rt); });
    rt.register_function(0x00DE12u, [](M68kContext& c, GenesisBus& b) { sub_00DE12(c, b, *s_rt); });
    rt.register_function(0x00DF04u, [](M68kContext& c, GenesisBus& b) { sub_00DF04(c, b, *s_rt); });
    rt.register_function(0x00DF16u, [](M68kContext& c, GenesisBus& b) { sub_00DF16(c, b, *s_rt); });
    rt.register_function(0x00E08Eu, [](M68kContext& c, GenesisBus& b) { sub_00E08E(c, b, *s_rt); });
    rt.register_function(0x00E09Cu, [](M68kContext& c, GenesisBus& b) { sub_00E09C(c, b, *s_rt); });
    rt.register_function(0x00E1F0u, [](M68kContext& c, GenesisBus& b) { sub_00E1F0(c, b, *s_rt); });
    rt.register_function(0x00E23Eu, [](M68kContext& c, GenesisBus& b) { sub_00E23E(c, b, *s_rt); });
    rt.register_function(0x0141F2u, [](M68kContext& c, GenesisBus& b) { sub_0141F2(c, b, *s_rt); });
    rt.register_function(0x0158DEu, [](M68kContext& c, GenesisBus& b) { sub_0158DE(c, b, *s_rt); });
    rt.register_function(0x017CD2u, [](M68kContext& c, GenesisBus& b) { sub_017CD2(c, b, *s_rt); });
    rt.register_function(0x01BA50u, [](M68kContext& c, GenesisBus& b) { sub_01BA50(c, b, *s_rt); });
    rt.register_function(0x01BE5Au, [](M68kContext& c, GenesisBus& b) { sub_01BE5A(c, b, *s_rt); });
    rt.register_function(0x01BF9Cu, [](M68kContext& c, GenesisBus& b) { sub_01BF9C(c, b, *s_rt); });
    rt.register_function(0x01C1DCu, [](M68kContext& c, GenesisBus& b) { sub_01C1DC(c, b, *s_rt); });
    rt.register_function(0x01C388u, [](M68kContext& c, GenesisBus& b) { sub_01C388(c, b, *s_rt); });
    rt.register_function(0x01CCF4u, [](M68kContext& c, GenesisBus& b) { sub_01CCF4(c, b, *s_rt); });
    rt.register_function(0x01CD16u, [](M68kContext& c, GenesisBus& b) { sub_01CD16(c, b, *s_rt); });
    rt.register_function(0x01D088u, [](M68kContext& c, GenesisBus& b) { sub_01D088(c, b, *s_rt); });
    rt.register_function(0x01D1DAu, [](M68kContext& c, GenesisBus& b) { sub_01D1DA(c, b, *s_rt); });
    rt.register_function(0x01D382u, [](M68kContext& c, GenesisBus& b) { sub_01D382(c, b, *s_rt); });
    rt.register_function(0x01D4D8u, [](M68kContext& c, GenesisBus& b) { sub_01D4D8(c, b, *s_rt); });
    rt.register_function(0x01D4ECu, [](M68kContext& c, GenesisBus& b) { sub_01D4EC(c, b, *s_rt); });
    rt.register_function(0x01D544u, [](M68kContext& c, GenesisBus& b) { sub_01D544(c, b, *s_rt); });
    rt.register_function(0x01D564u, [](M68kContext& c, GenesisBus& b) { sub_01D564(c, b, *s_rt); });
    rt.register_function(0x01D59Au, [](M68kContext& c, GenesisBus& b) { sub_01D59A(c, b, *s_rt); });
    rt.register_function(0x01D5A4u, [](M68kContext& c, GenesisBus& b) { sub_01D5A4(c, b, *s_rt); });
    rt.register_function(0x01D602u, [](M68kContext& c, GenesisBus& b) { sub_01D602(c, b, *s_rt); });
    rt.register_function(0x01D672u, [](M68kContext& c, GenesisBus& b) { sub_01D672(c, b, *s_rt); });
    rt.register_function(0x01D67Cu, [](M68kContext& c, GenesisBus& b) { sub_01D67C(c, b, *s_rt); });
    rt.register_function(0x01D6D6u, [](M68kContext& c, GenesisBus& b) { sub_01D6D6(c, b, *s_rt); });
    rt.register_function(0x01D738u, [](M68kContext& c, GenesisBus& b) { sub_01D738(c, b, *s_rt); });
    rt.register_function(0x0705E2u, [](M68kContext& c, GenesisBus& b) { sub_0705E2(c, b, *s_rt); });
}
