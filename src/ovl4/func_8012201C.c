#include "common.h"

#define F(p,t,o) (*(t *)((u8 *)(p) + (o)))
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80017780 and func_800EB6D4 */
s32 func_80017780(s16, s32);
s32 func_800EB6D4(void *, s32);
#endif
s32 func_800EB77C(void *, s32, void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC990 */
s32 func_800EC990(void *, void *, s32);
#endif

s32 func_8012201C(void *a, void *b) {
    s32 f = F(a, s32, 0x70) & 0x100000;
    s32 v;
    if (!f && F(a, s32, 0xC) == F(b, s16, 0x9E)) return 0;
    if (F(a, u16, 0x8A) & 2) {
        if (F(a, s32, 0x14) == 0x4C) return 0;
        if (f) {
            func_80017780(F(a, s16, 0x9E), 0x15);
            func_800EB6D4(a, 0x68);
            return 1;
        }
        switch (F(b, s32, 0x14)) {
        case 7: case 8: case 0x22: case 0x23: case 0x26: case 0x27:
            if (!(F(b, u16, 0x82) & F(a, u16, 0x82) & 0x3C5)) return 0;
        case 0x20: case 0xBF: case 0xCC:
            func_80017780(F(a, s16, 0x9E), 0x15);
            func_800EB6D4(a, 0x68);
            return 1;
        }
    } else if (f) {
        func_800EB6D4(a, 0x90);
        return 1;
    } else if (F(b, s32, 0x14) == 0xB7) {
        func_800EB77C(a, 0xBA, b, 0xBB);
        return 1;
    } else if (!(F(a, u16, 0x82) & 8)) {
        F(a, s32, 0x7C) = 0;
        switch (F(b, s32, 0x14)) {
        case 7:
            if (F(b, s16, 0x308) == 0xCC) return 0;
        case 8: case 0x22: case 0x23: case 0x26: case 0x27:
            if (!(F(b, u16, 0x82) & F(a, u16, 0x82) & 0x3C5)) return 0;
        case 0x20: case 0xBF:
            if ((u16)(F(b, u16, 0x308) - 0xAE) < 2) F(a, s32, 0x7C) |= 1;
            switch (F(b, s16, 0x308)) {
            case 0xBA: v = 2; break;
            case 0xBC: v = 4; break;
            case 0xBE: v = 8; break;
            case 0xC0: v = 0x10; break;
            case 0xC2: v = 0x20; break;
            case 0xC4: v = 0x40; break;
            case 0xC6: v = 0x80; break;
            case 0xC8: v = 0x100; break;
            case 0xCA: v = 0x200; break;
            case 0xDB: v = 0x400; break;
            case 0x6B: v = 0x800; break;
            case 0x6C: v = 0x1000; break;
            case 0x6D: v = 0x2000; break;
            case 0x49: v = 0x4000; break;
            default: v = 0; break;
            }
            F(a, s32, 0x7C) |= v;
            func_80017780(F(a, s16, 0x9E), 0x15);
            v = F(a, s32, 0x7C);
            if (v & 0x3800) {
                func_800EB77C(a, 0x66, b, 0x67);
            } else if (v & 0x4400) {
                func_800EB77C(a, 0x86, b, 0x87);
                if (F(a, s32, 0x7C) & 0x400) F(a, s32, 0x78) = 0x4020000;
                else F(a, s32, 0x78) = 0x4000000;
            } else {
                func_800EC990(a, b, 1);
                if (F(a, s32, 0x7C) & 1) func_800EB77C(a, 0x69, b, 0x6A);
                else func_800EB77C(a, 0x64, b, 0x65);
            }
            return 1;
        case 0xCC:
            func_80017780(F(a, s16, 0x9E), 0x116);
            func_800EB77C(a, 0xCD, b, 0xCE);
            return 1;
        }
    }
    return 0;
}
