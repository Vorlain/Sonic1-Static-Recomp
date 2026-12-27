#!/usr/bin/env python3
"""
Reusable Sega Genesis / Mega Drive 68000 Static Recompiler Lifter
Usage: python tools/lift_68k.py roms/your_game.bin output_project_dir
"""
import os, sys

def be16(buf, off):
    return (buf[off] << 8) | buf[off + 1] if off + 1 < len(buf) else 0

def be32(buf, off):
    return (buf[off] << 24) | (buf[off + 1] << 16) | (buf[off + 2] << 8) | buf[off + 3] if off + 3 < len(buf) else 0

def s8(v):  return v - 0x100 if (v & 0x80) else v
def s16(v): return v - 0x10000 if (v & 0x8000) else v
def s32(v): return v - 0x100000000 if (v & 0x80000000) else v

def ea_extra_words(mode, reg, size_bytes):
    if mode in (0, 1, 2, 3, 4): return 0
    if mode in (5, 6): return 1
    if mode == 7:
        if reg in (0, 2, 3): return 1
        if reg == 1: return 2
        if reg == 4: return 2 if size_bytes == 4 else 1
    return 0

def decode_insn(rom, pc):
    if pc + 2 > len(rom):
        return pc + 2, True, [], [], [f"    // EOF at 0x{pc:06X}"]
    op = be16(rom, pc)
    cur = pc + 2
    branches, calls = [], []

    if op == 0x4E72:
        cur += 2
        return cur, False, [], [], [f"    ctx.pc = 0x{pc:06X}u; m68k::step_one(ctx, bus, &rt); // 0x{pc:06X}: STOP"]
    if op == 0x4E71:
        return cur, False, [], [], [f"    // 0x{pc:06X}: NOP"]
    if op == 0x4E75:
        return cur, True, [], [], [f"    // 0x{pc:06X}: RTS", "    ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;"]
    if op == 0x4E73:
        return cur, True, [], [], [f"    // 0x{pc:06X}: RTE", "    ctx.sr = bus.read16(ctx.a[7]); ctx.a[7] += 2u; ctx.pc = bus.read32(ctx.a[7]); ctx.a[7] += 4u; return;"]

    if (op & 0xF100) == 0x7000:
        dn = (op >> 9) & 7
        imm = s8(op & 0xFF)
        return cur, False, [], [], [f"    ctx.d[{dn}] = uint32_t(int32_t({imm})); ctx.set_nz(ctx.d[{dn}], 32); ctx.sr &= ~0x03u; // 0x{pc:06X}: MOVEQ"]

    top4 = (op >> 12) & 0xF
    if top4 == 0x6:
        cc = (op >> 8) & 0xF
        disp = s8(op & 0xFF)
        base = cur
        if disp == 0: disp = s16(be16(rom, cur)); cur += 2
        elif disp == -1: disp = s32(be32(rom, cur)); cur += 4
        target = (base + disp) & 0xFFFFFF
        if cc == 0x0:
            branches.append(target)
            yl = "if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } " if target <= pc else ""
            return cur, True, branches, calls, [f"    {yl}goto L_{target:06X}; // 0x{pc:06X}: BRA"]
        elif cc == 0x1:
            calls.append(target)
            return cur, False, branches, calls, [f"    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x{cur:06X}u); rt.call(0x{target:06X}u); // 0x{pc:06X}: BSR"]
        else:
            branches.append(target)
            yl = "{ if ((++_spin & 0x3FFFu) == 0u) { rt.step_frame(); if (rt.quit_requested()) return; } goto L_" + f"{target:06X}; }}" if target <= pc else f"goto L_{target:06X};"
            return cur, False, branches, calls, [f"    if (m68k_cc(ctx, 0x{cc:X}u)) {yl} // 0x{pc:06X}: Bcc"]

    if (op & 0xF0F8) == 0x50C8:
        cc = (op >> 8) & 0xF; dn = op & 7; base = cur
        disp = s16(be16(rom, cur)); cur += 2
        target = (base + disp) & 0xFFFFFF
        branches.append(target)
        return cur, False, branches, calls, [
            f"    if (!m68k_cc(ctx, 0x{cc:X}u)) {{ uint16_t _c = uint16_t(ctx.d[{dn}] & 0xFFFFu) - 1u; ctx.d[{dn}] = (ctx.d[{dn}] & 0xFFFF0000u) | _c; if (_c != 0xFFFFu) goto L_{target:06X}; }} // 0x{pc:06X}: DBcc"
        ]

    if (op & 0xFF80) == 0x4E80:
        is_jsr = ((op >> 6) & 1) == 0; mode = (op >> 3) & 7; reg = op & 7
        if mode == 7 and reg in (0, 1):
            if reg == 0: target = s16(be16(rom, cur)) & 0xFFFFFF; cur += 2
            else: target = be32(rom, cur) & 0xFFFFFF; cur += 4
            if is_jsr:
                calls.append(target)
                return cur, False, branches, calls, [f"    ctx.a[7] -= 4u; bus.write32(ctx.a[7], 0x{cur:06X}u); rt.call(0x{target:06X}u); // 0x{pc:06X}: JSR"]
            else:
                branches.append(target)
                return cur, True, branches, calls, [f"    goto L_{target:06X}; // 0x{pc:06X}: JMP"]
        if mode == 7 and reg == 3:
            ext = be16(rom, cur); cur += 2
            tbl = (pc + 2 + s8(ext & 0xFF)) & 0xFFFFFF
            if 0 < tbl < len(rom): calls.append(tbl)
            # Scan consecutive BRA.W (0x6000) or offset-word jump table entries
            for idx in range(32):
                ent = tbl + idx * 4
                if ent + 4 <= len(rom) and be16(rom, ent) == 0x6000:
                    jt_tgt = (ent + 2 + s16(be16(rom, ent + 2))) & 0xFFFFFF
                    if 0 < jt_tgt < len(rom): calls.append(jt_tgt)
                else:
                    break
            return cur, not is_jsr, branches, calls, [
                f"    ctx.pc = 0x{pc:06X}u; m68k::step_one(ctx, bus, &rt); {'rt.call(ctx.pc); return;' if not is_jsr else ''} // 0x{pc:06X}: jump table"
            ]
        cur += ea_extra_words(mode, reg, 4) * 2
        return cur, not is_jsr, branches, calls, [
            f"    ctx.pc = 0x{pc:06X}u; m68k::step_one(ctx, bus, &rt); {'return;' if not is_jsr else ''} // 0x{pc:06X}: indirect"
        ]

    words = 1
    if top4 in (1, 2, 3):
        sz = 1 if top4 == 1 else (2 if top4 == 3 else 4)
        words += ea_extra_words((op >> 3) & 7, op & 7, sz) + ea_extra_words((op >> 6) & 7, (op >> 9) & 7, sz)
    elif (op & 0xFB80) == 0x4880 and ((op >> 3) & 7) >= 2:
        words += 1 + ea_extra_words((op >> 3) & 7, op & 7, 4)
    elif top4 == 0x5 and ((op >> 6) & 3) != 3:
        sz = 1 if ((op >> 6) & 3) == 0 else (2 if ((op >> 6) & 3) == 1 else 4)
        words += ea_extra_words((op >> 3) & 7, op & 7, sz)
    elif top4 == 0x5 and ((op >> 6) & 3) == 3 and ((op >> 3) & 7) != 1:
        words += ea_extra_words((op >> 3) & 7, op & 7, 1)
    elif (op & 0xF9C0) == 0x40C0:
        words += ea_extra_words((op >> 3) & 7, op & 7, 2)
    elif (op & 0xFFC0) == 0x4840 and ((op >> 3) & 7) >= 2:
        words += ea_extra_words((op >> 3) & 7, op & 7, 4)
    elif (op & 0xF1C0) == 0x41C0 or (op & 0xFF00) in (0x4200, 0x4400, 0x4600, 0x4A00):
        sz = 4 if (op & 0xF1C0) == 0x41C0 else (1 if ((op >> 6) & 3) == 0 else (2 if ((op >> 6) & 3) == 1 else 4))
        words += ea_extra_words((op >> 3) & 7, op & 7, sz)
    elif top4 == 0xE and ((op >> 6) & 3) == 3:
        words += ea_extra_words((op >> 3) & 7, op & 7, 2)
    elif top4 in (0x0, 0x8, 0x9, 0xB, 0xC, 0xD):
        if (op & 0xFF00) == 0x0800: # BTST/BCHG/BCLR/BSET #imm, <ea>
            words += 1 + ea_extra_words((op >> 3) & 7, op & 7, 1)
        elif (op & 0xFF00) in (0x0000, 0x0200, 0x0400, 0x0600, 0x0A00, 0x0C00):
            sz = 1 if ((op >> 6) & 3) == 0 else (2 if ((op >> 6) & 3) == 1 else 4)
            words += (2 if sz == 4 else 1) + ea_extra_words((op >> 3) & 7, op & 7, sz)
        elif ((op >> 6) & 3) != 3:
            sz = 1 if ((op >> 6) & 3) == 0 else (2 if ((op >> 6) & 3) == 1 else 4)
            words += ea_extra_words((op >> 3) & 7, op & 7, sz)
        else:
            # ADDA/SUBA/CMPA (opmode 3=word, 7=long), MULU/MULS/DIVU/DIVS (word)
            sz = 4 if (top4 in (0x9, 0xB, 0xD) and ((op >> 8) & 1)) else 2
            words += ea_extra_words((op >> 3) & 7, op & 7, sz)

    return pc + words * 2, False, [], [], [f"    ctx.pc = 0x{pc:06X}u; m68k::step_one(ctx, bus, &rt); // op=0x{op:04X}"]

def main():
    if len(sys.argv) < 3:
        print("Usage: python tools/lift_68k.py <rom.bin> <out_dir>")
        sys.exit(1)

    rom_path, out_dir = sys.argv[1], sys.argv[2]
    with open(rom_path, "rb") as f:
        rom = f.read()

    title = rom[0x120:0x150].decode("ascii", errors="replace").strip()
    ssp   = be32(rom, 0x00)
    entry = be32(rom, 0x04) & 0xFFFFFF
    hint  = be32(rom, 0x70) & 0xFFFFFF
    vint  = be32(rom, 0x78) & 0xFFFFFF
    print(f"[ROM] Title='{title}' Size={len(rom)}B SSP=0x{ssp:08X} Entry=0x{entry:06X} HInt=0x{hint:06X} VInt=0x{vint:06X}")

    funcs, work, lifted = set(), [entry], {}
    if 0 < hint < len(rom): work.append(hint)
    if 0 < vint < len(rom): work.append(vint)

    while work:
        fn_pc = work.pop()
        if fn_pc in funcs or fn_pc == 0 or fn_pc >= len(rom): continue
        funcs.add(fn_pc)
        visited, labels, insns, bqueue = set(), {fn_pc}, {}, [fn_pc]
        while bqueue:
            pc = bqueue.pop()
            while pc not in visited and 0 < pc < len(rom):
                visited.add(pc)
                npc, term, brs, cls, code = decode_insn(rom, pc)
                insns[pc] = (npc, code)
                for b in brs:
                    labels.add(b)
                    if b not in visited: bqueue.append(b)
                for c in cls:
                    if c not in funcs: work.append(c)
                if term: break
                pc = npc
        lifted[fn_pc] = (sorted(labels), insns)

    os.makedirs(out_dir, exist_ok=True)
    cpp_path = os.path.join(out_dir, "rom_recomp.cpp")
    with open(cpp_path, "w", encoding="utf-8") as out:
        out.write('#include "genesis/genesis_runtime.h"\n#include "genesis/m68k_fallback.h"\n\n')
        out.write("static inline bool m68k_cc(const M68kContext& c, uint8_t cc) {\n    switch (cc) {\n")
        out.write("        case 0x0: return true; case 0x1: return false;\n")
        out.write("        case 0x2: return !c.flag_c() && !c.flag_z(); case 0x3: return c.flag_c() || c.flag_z();\n")
        out.write("        case 0x4: return !c.flag_c(); case 0x5: return c.flag_c();\n")
        out.write("        case 0x6: return !c.flag_z(); case 0x7: return c.flag_z();\n")
        out.write("        case 0x8: return !c.flag_v(); case 0x9: return c.flag_v();\n")
        out.write("        case 0xA: return !c.flag_n(); case 0xB: return c.flag_n();\n")
        out.write("        case 0xC: return c.flag_n() == c.flag_v(); case 0xD: return c.flag_n() != c.flag_v();\n")
        out.write("        case 0xE: return !c.flag_z() && (c.flag_n() == c.flag_v());\n")
        out.write("        case 0xF: return c.flag_z() || (c.flag_n() != c.flag_v());\n")
        out.write("        default: return true;\n    }\n}\n\n")
        for fn_pc in sorted(lifted.keys()):
            labels, insns = lifted[fn_pc]
            lset = set(labels)
            out.write(f"void sub_{fn_pc:06X}(M68kContext& ctx, GenesisBus& bus, GenesisRuntime& rt) {{\n    uint32_t _spin = 0;\n")
            if insns and min(insns.keys()) < fn_pc:
                out.write(f"    goto L_{fn_pc:06X};\n")
            for pc in sorted(insns.keys()):
                if pc in lset: out.write(f"L_{pc:06X}:;\n")
                for line in insns[pc][1]: out.write(line + "\n")
            out.write("}\n\n")
        out.write("void register_all_lifted(GenesisRuntime& rt) {\n    static GenesisRuntime* s_rt = nullptr; s_rt = &rt;\n")
        for fn_pc in sorted(lifted.keys()):
            out.write(f"    rt.register_function(0x{fn_pc:06X}u, [](M68kContext& c, GenesisBus& b) {{ sub_{fn_pc:06X}(c, b, *s_rt); }});\n")
        out.write("}\n")
    print(f"[LIFTER] Emitted {len(lifted)} functions to {cpp_path}")

if __name__ == "__main__":
    main()











