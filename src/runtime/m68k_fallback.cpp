#include "genesis/m68k_fallback.h"
#include "genesis/genesis_runtime.h"
#include <algorithm>
#include <cstdio>

namespace {

inline uint32_t sz_mask(int sz) { return sz == 1 ? 0xFFu : (sz == 2 ? 0xFFFFu : 0xFFFFFFFFu); }
inline uint32_t sz_sign(int sz) { return sz == 1 ? 0x80u : (sz == 2 ? 0x8000u : 0x80000000u); }

void set_flags_add(M68kContext& ctx, uint32_t src, uint32_t dst, uint32_t res, int sz, bool set_x = true) {
    uint32_t m = sz_mask(sz), s = sz_sign(sz);
    src &= m; dst &= m; res &= m;
    ctx.set_nz(res, sz * 8);
    bool c = (uint64_t(src) + uint64_t(dst)) > m;
    bool v = ((src ^ res) & (dst ^ res) & s) != 0;
    ctx.sr &= ~0x03u;
    if (c) ctx.sr |= 0x01u;
    if (v) ctx.sr |= 0x02u;
    if (set_x) { ctx.sr &= ~0x10u; if (c) ctx.sr |= 0x10u; }
}

void set_flags_sub(M68kContext& ctx, uint32_t src, uint32_t dst, uint32_t res, int sz, bool set_x = true) {
    uint32_t m = sz_mask(sz), s = sz_sign(sz);
    src &= m; dst &= m; res &= m;
    ctx.set_nz(res, sz * 8);
    bool c = src > dst;
    bool v = ((src ^ dst) & (res ^ dst) & s) != 0;
    ctx.sr &= ~0x03u;
    if (c) ctx.sr |= 0x01u;
    if (v) ctx.sr |= 0x02u;
    if (set_x) { ctx.sr &= ~0x10u; if (c) ctx.sr |= 0x10u; }
}

uint32_t calc_ea(M68kContext& ctx, GenesisBus& bus, uint8_t mode, uint8_t reg, int size, bool advance_postinc = true) {
    auto fetch_ext = [&]() -> uint16_t { uint16_t w = bus.read16(ctx.pc); ctx.pc += 2u; return w; };
    switch (mode) {
        case 2: return ctx.a[reg];
        case 3: {
            uint32_t ea = ctx.a[reg];
            if (advance_postinc) ctx.a[reg] += (reg == 7 && size == 1) ? 2u : uint32_t(size);
            return ea;
        }
        case 4: {
            ctx.a[reg] -= (reg == 7 && size == 1) ? 2u : uint32_t(size);
            return ctx.a[reg];
        }
        case 5: { int16_t d = int16_t(fetch_ext()); return ctx.a[reg] + int32_t(d); }
        case 6: {
            uint16_t ext = fetch_ext(); int8_t d = int8_t(ext & 0xFFu);
            uint32_t idx = (ext & 0x8000u) ? ctx.a[(ext >> 12) & 7u] : ctx.d[(ext >> 12) & 7u];
            if ((ext & 0x0800u) == 0) idx = uint32_t(int32_t(int16_t(idx & 0xFFFFu)));
            return ctx.a[reg] + int32_t(d) + idx;
        }
        case 7:
            switch (reg) {
                case 0: return uint32_t(int32_t(int16_t(fetch_ext())));
                case 1: { uint32_t hi = fetch_ext(), lo = fetch_ext(); return (hi << 16) | lo; }
                case 2: { uint32_t base = ctx.pc; int16_t d = int16_t(fetch_ext()); return base + int32_t(d); }
                case 3: {
                    uint32_t base = ctx.pc; uint16_t ext = fetch_ext(); int8_t d = int8_t(ext & 0xFFu);
                    uint32_t idx = (ext & 0x8000u) ? ctx.a[(ext >> 12) & 7u] : ctx.d[(ext >> 12) & 7u];
                    if ((ext & 0x0800u) == 0) idx = uint32_t(int32_t(int16_t(idx & 0xFFFFu)));
                    return base + int32_t(d) + idx;
                }
            }
            break;
    }
    return 0;
}

uint32_t read_ea(M68kContext& ctx, GenesisBus& bus, uint8_t mode, uint8_t reg, int size, uint32_t& ea_out, GenesisRuntime* rt = nullptr) {
    ea_out = 0;
    if (mode == 0) return ctx.d[reg] & sz_mask(size);
    if (mode == 1) return ctx.a[reg] & sz_mask(size);
    if (mode == 7 && reg == 4) {
        if (size == 1) return bus.read16(ctx.pc) & 0xFFu;
        if (size == 2) { uint16_t w = bus.read16(ctx.pc); ctx.pc += 2u; return w; }
        uint32_t l = bus.read32(ctx.pc); ctx.pc += 4u; return l;
    }
    ea_out = calc_ea(ctx, bus, mode, reg, size, true);
    if ((ea_out & 0xFFFFFEu) == 0xC00004u && rt) {
        static uint32_t vdp_polls = 0;
        if ((++vdp_polls & 0x0Fu) == 0u) rt->step_frame();
    }
    if (size == 1) return bus.read8(ea_out);
    if (size == 2) return bus.read16(ea_out);
    return bus.read32(ea_out);
}

void write_ea(M68kContext& ctx, GenesisBus& bus, uint8_t mode, uint8_t reg, int size, uint32_t ea, uint32_t val) {
    uint32_t m = sz_mask(size); val &= m;
    if (mode == 0) ctx.d[reg] = (ctx.d[reg] & ~m) | val;
    else if (mode == 1) ctx.a[reg] = (size == 2) ? uint32_t(int32_t(int16_t(val))) : val;
    else if (size == 1) bus.write8(ea, uint8_t(val));
    else if (size == 2) bus.write16(ea, uint16_t(val));
    else bus.write32(ea, val);
}

bool cond_true(const M68kContext& ctx, uint8_t cc) {
    switch (cc & 0x0Fu) {
        case 0x0: return true;  case 0x1: return false;
        case 0x2: return !ctx.flag_c() && !ctx.flag_z();
        case 0x3: return ctx.flag_c() || ctx.flag_z();
        case 0x4: return !ctx.flag_c(); case 0x5: return ctx.flag_c();
        case 0x6: return !ctx.flag_z(); case 0x7: return ctx.flag_z();
        case 0x8: return !ctx.flag_v(); case 0x9: return ctx.flag_v();
        case 0xA: return !ctx.flag_n(); case 0xB: return ctx.flag_n();
        case 0xC: return ctx.flag_n() == ctx.flag_v();
        case 0xD: return ctx.flag_n() != ctx.flag_v();
        case 0xE: return !ctx.flag_z() && (ctx.flag_n() == ctx.flag_v());
        case 0xF: return ctx.flag_z() || (ctx.flag_n() != ctx.flag_v());
    }
    return false;
}

} // namespace

namespace m68k {

bool step_one(M68kContext& ctx, GenesisBus& bus, GenesisRuntime* rt) {
    if (rt && rt->quit_requested()) return false;
    uint32_t op_pc = ctx.pc;
    uint16_t op = bus.read16(ctx.pc);
    ctx.pc += 2u;

    if (op == 0x4E71u) return true;
    if (op == 0x4E72u) { ctx.sr = bus.read16(ctx.pc); ctx.pc += 2u; if (rt) rt->step_frame(); return true; }
    if ((op & 0xFFF0u) == 0x4E60u) { return true; } // MOVE An,USP / MOVE USP,An
    if (op == 0x4E75u) { ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return true; }
    if (op == 0x4E73u) { ctx.sr = bus.read16(ctx.a[7]); ctx.a[7] += 2u; ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return true; }
    if (op == 0x4E77u) { ctx.sr = (ctx.sr & 0xFF00u) | (bus.read16(ctx.a[7]) & 0xFFu); ctx.a[7] += 2u; return true; }

    if ((op & 0xFFC0u) == 0x40C0u) { write_ea(ctx, bus, (op>>3)&7, op&7, 2, calc_ea(ctx,bus,(op>>3)&7,op&7,2), ctx.sr); return true; }
    if ((op & 0xFFC0u) == 0x46C0u) { uint32_t ea = 0; ctx.sr = uint16_t(read_ea(ctx, bus, (op>>3)&7, op&7, 2, ea, rt)); return true; }
    if ((op & 0xFFC0u) == 0x44C0u) { uint32_t ea = 0; uint16_t v = uint16_t(read_ea(ctx, bus, (op>>3)&7, op&7, 2, ea, rt)); ctx.sr = (ctx.sr & 0xFF00u) | (v & 0xFFu); return true; }

    if ((op & 0xFFF8u) == 0x4840u) { uint8_t d = op & 7; ctx.d[d] = (ctx.d[d] >> 16) | (ctx.d[d] << 16); ctx.set_nz(ctx.d[d], 32); ctx.sr &= ~3u; return true; }
    if ((op & 0xFFF8u) == 0x4880u) { uint8_t d = op & 7; uint16_t v = uint16_t(int16_t(int8_t(ctx.d[d] & 0xFFu))); ctx.d[d] = (ctx.d[d] & 0xFFFF0000u) | v; ctx.set_nz(v, 16); ctx.sr &= ~3u; return true; }
    if ((op & 0xFFF8u) == 0x48C0u) { uint8_t d = op & 7; ctx.d[d] = uint32_t(int32_t(int16_t(ctx.d[d] & 0xFFFFu))); ctx.set_nz(ctx.d[d], 32); ctx.sr &= ~3u; return true; }

    if ((op & 0xFFC0u) == 0x4840u && ((op >> 3) & 7) != 0) {
        uint32_t ea = calc_ea(ctx, bus, (op >> 3) & 7, op & 7, 4);
        ctx.a[7] -= 4u; bus.write32(ctx.a[7], ea); return true;
    }

    if ((op & 0xFB80u) == 0x4880u && ((op >> 3) & 7) >= 2) {
        bool to_mem = ((op >> 10) & 1u) == 0;
        int sz = ((op >> 6) & 1u) ? 4 : 2;
        uint8_t mode = (op >> 3) & 7u, reg = op & 7u;
        uint16_t mask = bus.read16(ctx.pc); ctx.pc += 2u;
        if (to_mem) {
            if (mode == 4u) {
                uint32_t addr = ctx.a[reg];
                for (int i = 0; i < 16; ++i) {
                    if (mask & (1u << i)) {
                        addr -= uint32_t(sz); int r = 15 - i;
                        uint32_t v = (r < 8) ? ctx.d[r] : ctx.a[r - 8];
                        if (sz == 2) bus.write16(addr, uint16_t(v)); else bus.write32(addr, v);
                    }
                }
                ctx.a[reg] = addr;
            } else {
                uint32_t addr = calc_ea(ctx, bus, mode, reg, sz);
                for (int i = 0; i < 16; ++i) {
                    if (mask & (1u << i)) {
                        uint32_t v = (i < 8) ? ctx.d[i] : ctx.a[i - 8];
                        if (sz == 2) bus.write16(addr, uint16_t(v)); else bus.write32(addr, v);
                        addr += uint32_t(sz);
                    }
                }
            }
        } else {
            uint32_t addr = calc_ea(ctx, bus, mode, reg, sz, false);
            for (int i = 0; i < 16; ++i) {
                if (mask & (1u << i)) {
                    uint32_t v = (sz == 2) ? uint32_t(int32_t(int16_t(bus.read16(addr)))) : bus.read32(addr);
                    if (i < 8) ctx.d[i] = v; else ctx.a[i - 8] = v;
                    addr += uint32_t(sz);
                }
            }
            if (mode == 3u) ctx.a[reg] = addr;
        }
        return true;
    }

    if ((op & 0xF100u) == 0x7000u) {
        uint8_t dn = (op >> 9) & 7u;
        ctx.d[dn] = uint32_t(int32_t(int8_t(op & 0xFFu)));
        ctx.set_nz(ctx.d[dn], 32); ctx.sr &= ~0x03u; return true;
    }

    uint8_t top4 = (op >> 12) & 0x0Fu;
    if (top4 == 1u || top4 == 2u || top4 == 3u) {
        int size = (top4 == 1u) ? 1 : (top4 == 3u ? 2 : 4);
        uint8_t sm = (op >> 3) & 7u, sr = op & 7u, dr = (op >> 9) & 7u, dm = (op >> 6) & 7u;
        uint32_t sea = 0, dea = 0;
        uint32_t val = read_ea(ctx, bus, sm, sr, size, sea, rt);
        if (sm == 7 && sr == 4 && size == 1) ctx.pc += 2u;
        if (dm >= 2u) dea = calc_ea(ctx, bus, dm, dr, size, true);
        write_ea(ctx, bus, dm, dr, size, dea, val);
        if (dm != 1u) { ctx.set_nz(val, size * 8); ctx.sr &= ~0x03u; }
        return true;
    }
    if ((op & 0xF1C0u) == 0x41C0u) {
        ctx.a[(op >> 9) & 7u] = calc_ea(ctx, bus, (op >> 3) & 7u, op & 7u, 4);
        return true;
    }

    if ((op & 0xFF00u) == 0x4200u || (op & 0xFF00u) == 0x4400u || (op & 0xFF00u) == 0x4600u || (op & 0xFF00u) == 0x4A00u) {
        uint8_t kind = (op >> 8) & 0xFFu, sz_b = (op >> 6) & 3u;
        int size = (sz_b == 0) ? 1 : (sz_b == 1 ? 2 : 4);
        uint8_t mode = (op >> 3) & 7u, reg = op & 7u; uint32_t ea = 0;
        uint32_t val = (kind == 0x42u) ? 0u : read_ea(ctx, bus, mode, reg, size, ea, rt);
        if (kind == 0x42u && mode >= 2u) ea = calc_ea(ctx, bus, mode, reg, size);
        if (kind == 0x42u) { write_ea(ctx, bus, mode, reg, size, ea, 0); ctx.sr = (ctx.sr & ~0x0Fu) | 0x04u; }
        else if (kind == 0x44u) { uint32_t r = (0u - val) & sz_mask(size); write_ea(ctx, bus, mode, reg, size, ea, r); set_flags_sub(ctx, val, 0, r, size); }
        else if (kind == 0x46u) { uint32_t r = (~val) & sz_mask(size); write_ea(ctx, bus, mode, reg, size, ea, r); ctx.set_nz(r, size * 8); ctx.sr &= ~3u; }
        else { ctx.set_nz(val, size * 8); ctx.sr &= ~3u; }
        return true;
    }

    if (top4 == 0x5u && ((op >> 6) & 3u) != 3u) {
        uint32_t q = (op >> 9) & 7u; if (q == 0) q = 8u;
        bool is_sub = ((op >> 8) & 1u) != 0;
        uint8_t sz_b = (op >> 6) & 3u; int size = (sz_b == 0) ? 1 : (sz_b == 1 ? 2 : 4);
        uint8_t mode = (op >> 3) & 7u, reg = op & 7u;
        if (mode == 1u) { ctx.a[reg] = is_sub ? (ctx.a[reg] - q) : (ctx.a[reg] + q); return true; }
        uint32_t ea = 0, dst = read_ea(ctx, bus, mode, reg, size, ea, rt);
        uint32_t res = is_sub ? ((dst - q) & sz_mask(size)) : ((dst + q) & sz_mask(size));
        write_ea(ctx, bus, mode, reg, size, ea, res);
        if (is_sub) set_flags_sub(ctx, q, dst, res, size); else set_flags_add(ctx, q, dst, res, size);
        return true;
    }

    if (top4 == 0x5u && ((op >> 6) & 3u) == 3u) {
        uint8_t cc = (op >> 8) & 0x0Fu, mode = (op >> 3) & 7u, reg = op & 7u;
        if (mode == 1u) {
            uint32_t base = ctx.pc; int16_t disp = int16_t(bus.read16(ctx.pc)); ctx.pc += 2u;
            if (!cond_true(ctx, cc)) {
                uint16_t cnt = uint16_t(ctx.d[reg] & 0xFFFFu) - 1u;
                ctx.d[reg] = (ctx.d[reg] & 0xFFFF0000u) | cnt;
                if (cnt != 0xFFFFu) ctx.pc = base + int32_t(disp);
            }
            return true;
        }
        uint32_t ea = (mode >= 2u) ? calc_ea(ctx, bus, mode, reg, 1) : 0;
        write_ea(ctx, bus, mode, reg, 1, ea, cond_true(ctx, cc) ? 0xFFu : 0x00u);
        return true;
    }

    if (top4 == 0x6u) {
        uint8_t cc = (op >> 8) & 0x0Fu; int32_t disp = int8_t(op & 0xFFu); uint32_t base = ctx.pc;
        if (disp == 0) { disp = int16_t(bus.read16(ctx.pc)); ctx.pc += 2u; }
        else if (disp == -1) { disp = int32_t(bus.read32(ctx.pc)); ctx.pc += 4u; }
        uint32_t target = base + disp;
        if (cc == 0x1u) {
            ctx.a[7] -= 4u; bus.write32(ctx.a[7], ctx.pc);
            if (rt) { call_indirect(target, ctx, bus, rt); return true; }
            ctx.pc = target; return true;
        }
        if (cond_true(ctx, cc)) ctx.pc = target;
        return true;
    }

    if ((op & 0xFF80u) == 0x4E80u) {
        bool is_jsr = ((op >> 6) & 1u) == 0;
        uint32_t ea = calc_ea(ctx, bus, (op >> 3) & 7u, op & 7u, 4);
        if (is_jsr) {
            ctx.a[7] -= 4u; bus.write32(ctx.a[7], ctx.pc);
            if (rt) { call_indirect(ea, ctx, bus, rt); return true; }
        }
        ctx.pc = ea; return true;
    }

    if (top4 == 0x0u && ((op >> 8) & 1u) == 0 && (((op >> 9) & 7u) != 4u)) {
        uint8_t kind = (op >> 9) & 7u, sz_b = (op >> 6) & 3u;
        int size = (sz_b == 0) ? 1 : (sz_b == 1 ? 2 : 4);
        uint32_t imm = (size == 1) ? (bus.read16(ctx.pc) & 0xFFu) : (size == 2 ? bus.read16(ctx.pc) : bus.read32(ctx.pc));
        ctx.pc += (size == 4) ? 4u : 2u;
        uint8_t mode = (op >> 3) & 7u, reg = op & 7u; uint32_t ea = 0;
        uint32_t dst = read_ea(ctx, bus, mode, reg, size, ea, rt);
        uint32_t res = 0;
        if (kind == 0) { res = (dst | imm) & sz_mask(size); write_ea(ctx, bus, mode, reg, size, ea, res); ctx.set_nz(res, size*8); ctx.sr &= ~3u; }
        else if (kind == 1) { res = (dst & imm) & sz_mask(size); write_ea(ctx, bus, mode, reg, size, ea, res); ctx.set_nz(res, size*8); ctx.sr &= ~3u; }
        else if (kind == 2) { res = (dst - imm) & sz_mask(size); write_ea(ctx, bus, mode, reg, size, ea, res); set_flags_sub(ctx, imm, dst, res, size); }
        else if (kind == 3) { res = (dst + imm) & sz_mask(size); write_ea(ctx, bus, mode, reg, size, ea, res); set_flags_add(ctx, imm, dst, res, size); }
        else if (kind == 5) { res = (dst ^ imm) & sz_mask(size); write_ea(ctx, bus, mode, reg, size, ea, res); ctx.set_nz(res, size*8); ctx.sr &= ~3u; }
        else if (kind == 6) { res = (dst - imm) & sz_mask(size); set_flags_sub(ctx, imm, dst, res, size, false); }
        return true;
    }

    if (top4 == 0x0u && (((op >> 8) & 1u) == 1u || ((op >> 8) & 0xFu) == 0x8u)) {
        uint8_t bit = ((op >> 8) & 1u) ? uint8_t(ctx.d[(op >> 9) & 7u]) : uint8_t(bus.read16(ctx.pc));
        if (((op >> 8) & 1u) == 0) ctx.pc += 2u;
        uint8_t bkind = (op >> 6) & 3u, mode = (op >> 3) & 7u, reg = op & 7u;
        int size = (mode == 0u) ? 4 : 1;
        bit &= (size == 4) ? 31u : 7u;
        uint32_t ea = 0, val = read_ea(ctx, bus, mode, reg, size, ea, rt);
        ctx.sr = (ctx.sr & ~0x04u) | (((val & (1u << bit)) == 0) ? 0x04u : 0x00u);
        if (bkind == 1u) val ^= (1u << bit);
        else if (bkind == 2u) val &= ~(1u << bit);
        else if (bkind == 3u) val |= (1u << bit);
        if (bkind != 0u) write_ea(ctx, bus, mode, reg, size, ea, val);
        return true;
    }

    if (top4 == 0x8u || top4 == 0x9u || top4 == 0xBu || top4 == 0xCu || top4 == 0xDu) {
        uint8_t reg_x = (op >> 9) & 7u, opmode = (op >> 6) & 7u, mode = (op >> 3) & 7u, reg = op & 7u;
        // EXG Dx,Dy / Ax,Ay / Dx,Ay
        if (top4 == 0xCu && (op & 0x0130u) == 0x0100u && (opmode == 5u || opmode == 6u)) {
            if ((op & 0x00F8u) == 0x0040u) { std::swap(ctx.d[reg_x], ctx.d[reg]); return true; }
            if ((op & 0x00F8u) == 0x0048u) { std::swap(ctx.a[reg_x], ctx.a[reg]); return true; }
            if ((op & 0x00F8u) == 0x0088u) { std::swap(ctx.d[reg_x], ctx.a[reg]); return true; }
        }
        // MULU.W / MULS.W
        if (top4 == 0xCu && (opmode == 3u || opmode == 7u)) {
            uint32_t ea = 0;
            uint16_t src = uint16_t(read_ea(ctx, bus, mode, reg, 2, ea, rt));
            uint32_t res = (opmode == 3u)
                ? (uint32_t(uint16_t(ctx.d[reg_x] & 0xFFFFu)) * uint32_t(src))
                : uint32_t(int32_t(int16_t(ctx.d[reg_x] & 0xFFFFu)) * int32_t(int16_t(src)));
            ctx.d[reg_x] = res;
            ctx.set_nz(res, 32);
            ctx.sr &= ~0x03u;
            return true;
        }
        // DIVU.W / DIVS.W
        if (top4 == 0x8u && (opmode == 3u || opmode == 7u)) {
            uint32_t ea = 0;
            uint16_t src = uint16_t(read_ea(ctx, bus, mode, reg, 2, ea, rt));
            if (src != 0) {
                if (opmode == 3u) {
                    uint32_t q = ctx.d[reg_x] / uint32_t(src);
                    uint32_t r = ctx.d[reg_x] % uint32_t(src);
                    if (q > 0xFFFFu) { ctx.sr |= 0x02u; ctx.sr &= ~0x01u; }
                    else { ctx.d[reg_x] = (r << 16) | (q & 0xFFFFu); ctx.set_nz(q, 16); ctx.sr &= ~0x03u; }
                } else {
                    int32_t num = int32_t(ctx.d[reg_x]);
                    int32_t den = int32_t(int16_t(src));
                    int32_t q = num / den;
                    int32_t r = num % den;
                    if (q < -32768 || q > 32767) { ctx.sr |= 0x02u; ctx.sr &= ~0x01u; }
                    else { ctx.d[reg_x] = (uint32_t(uint16_t(r)) << 16) | uint16_t(q); ctx.set_nz(uint16_t(q), 16); ctx.sr &= ~0x03u; }
                }
            }
            return true;
        }
        if ((top4 == 0x9u || top4 == 0xBu || top4 == 0xDu) && (opmode == 3u || opmode == 7u)) {
            int size = (opmode == 3u) ? 2 : 4; uint32_t ea = 0;
            uint32_t src = read_ea(ctx, bus, mode, reg, size, ea, rt);
            if (size == 2) src = uint32_t(int32_t(int16_t(src)));
            if (top4 == 0xDu) ctx.a[reg_x] += src;
            else if (top4 == 0x9u) ctx.a[reg_x] -= src;
            else { uint32_t res = ctx.a[reg_x] - src; set_flags_sub(ctx, src, ctx.a[reg_x], res, 4, false); }
            return true;
        }
        int size = ((opmode & 3u) == 0u) ? 1 : (((opmode & 3u) == 1u) ? 2 : 4);
        bool ea_dst = (opmode >= 4u);
        uint32_t ea = 0;
        uint32_t ea_val = read_ea(ctx, bus, mode, reg, size, ea, rt);
        uint32_t dn_val = ctx.d[reg_x] & sz_mask(size);
        uint32_t src = ea_dst ? dn_val : ea_val;
        uint32_t dst = ea_dst ? ea_val : dn_val;
        uint32_t res = 0;
        if (top4 == 0xDu) { res = (dst + src) & sz_mask(size); set_flags_add(ctx, src, dst, res, size); }
        else if (top4 == 0x9u) { res = (dst - src) & sz_mask(size); set_flags_sub(ctx, src, dst, res, size); }
        else if (top4 == 0xBu && !ea_dst) { res = (dst - src) & sz_mask(size); set_flags_sub(ctx, src, dst, res, size, false); return true; }
        else if (top4 == 0xBu && ea_dst) { res = (dst ^ src) & sz_mask(size); ctx.set_nz(res, size*8); ctx.sr &= ~3u; }
        else if (top4 == 0xCu) { res = (dst & src) & sz_mask(size); ctx.set_nz(res, size*8); ctx.sr &= ~3u; }
        else if (top4 == 0x8u) { res = (dst | src) & sz_mask(size); ctx.set_nz(res, size*8); ctx.sr &= ~3u; }
        if (ea_dst) write_ea(ctx, bus, mode, reg, size, ea, res);
        else ctx.d[reg_x] = (ctx.d[reg_x] & ~sz_mask(size)) | res;
        return true;
    }

    if (top4 == 0xEu) {
        uint8_t sz_b = (op >> 6) & 3u;
        if (sz_b != 3u) {
            int size = (sz_b == 0) ? 1 : (sz_b == 1 ? 2 : 4);
            uint32_t cnt = (op >> 9) & 7u;
            if ((op & 0x0020u) != 0) cnt = ctx.d[cnt] & 63u; else if (cnt == 0) cnt = 8u;
            bool left = ((op >> 8) & 1u) != 0;
            uint8_t kind = (op >> 3) & 3u, dn = op & 7u;
            uint32_t m = sz_mask(size), s = sz_sign(size), v = ctx.d[dn] & m;
            bool x = (ctx.sr & 0x10u) != 0;
            bool c = (kind == 2u) ? x : false;
            for (uint32_t i = 0; i < cnt; ++i) {
                if (left) {
                    c = (v & s) != 0;
                    uint32_t lsb = (kind == 3u && c) ? 1u : ((kind == 2u && x) ? 1u : 0u);
                    v = ((v << 1) | lsb) & m;
                    if (kind == 2u) x = c;
                } else {
                    c = (v & 1u) != 0;
                    uint32_t msb = (kind == 0u && (v & s)) ? s : ((kind == 3u && c) ? s : ((kind == 2u && x) ? s : 0u));
                    v = (v >> 1) | msb;
                    if (kind == 2u) x = c;
                }
            }
            ctx.d[dn] = (ctx.d[dn] & ~m) | v;
            ctx.set_nz(v, size * 8);
            ctx.sr &= ~0x03u; if (c) ctx.sr |= 0x01u;
            if (cnt > 0 && kind != 3u) { ctx.sr &= ~0x10u; if (c) ctx.sr |= 0x10u; }
            return true;
        } else {
            uint8_t kind = (op >> 9) & 3u;
            bool left = ((op >> 8) & 1u) != 0;
            uint8_t mode = (op >> 3) & 7u, reg = op & 7u;
            uint32_t ea = 0, v = read_ea(ctx, bus, mode, reg, 2, ea, rt);
            bool x = (ctx.sr & 0x10u) != 0;
            bool c = false;
            if (left) {
                c = (v & 0x8000u) != 0;
                uint32_t lsb = (kind == 3u && c) ? 1u : ((kind == 2u && x) ? 1u : 0u);
                v = ((v << 1) | lsb) & 0xFFFFu;
            } else {
                c = (v & 1u) != 0;
                uint32_t msb = (kind == 0u && (v & 0x8000u)) ? 0x8000u : ((kind == 3u && c) ? 0x8000u : ((kind == 2u && x) ? 0x8000u : 0u));
                v = (v >> 1) | msb;
            }
            write_ea(ctx, bus, mode, reg, 2, ea, v);
            ctx.set_nz(v, 16);
            ctx.sr &= ~0x03u; if (c) ctx.sr |= 0x01u;
            if (kind != 3u) { ctx.sr &= ~0x10u; if (c) ctx.sr |= 0x10u; }
            return true;
        }
    }

    std::fprintf(stderr, "[m68k_fallback] Unhandled opcode 0x%04X at PC=0x%06X\n", op, op_pc); std::fflush(stderr);
    return false;
}

void run_until_return(M68kContext& ctx, GenesisBus& bus, uint32_t stop_sp, GenesisRuntime* rt, uint32_t max_steps) {
    uint32_t spin = 0;
    for (uint32_t i = 0; i < max_steps; ++i) {
        if (i > 0 && ctx.a[7] > stop_sp) break;
        if (rt && rt->quit_requested()) break;
        uint32_t prev_pc = ctx.pc;
        if (!step_one(ctx, bus, rt)) break;
        if (rt && ((ctx.pc == 0x00298Cu || ctx.pc == 0x00086Cu) || (ctx.pc <= prev_pc && (++spin & 0x3FFFu) == 0u))) {
            rt->step_frame();
            i = 0;
        }
    }
}

void call_indirect(uint32_t target, M68kContext& ctx, GenesisBus& bus, GenesisRuntime* rt) {
    target &= 0xFFFFFFu;
    if (rt) {
        uint32_t saved_sp = ctx.a[7];
        ctx.pc = target;
        rt->call(target);
        if (ctx.a[7] < saved_sp) run_until_return(ctx, bus, saved_sp, rt);
    }
}

} // namespace m68k







