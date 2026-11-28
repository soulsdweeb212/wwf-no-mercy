#include "common.h"

extern u8 *func_8000B530(void);
extern s32 func_8000A690(void);
extern s32 D_80047E90;
extern u8 D_800980BC[];
extern s32 func_80007E40(u8);
extern u8 D_80045880[], D_800458C0[], D_80064260[], D_80065060[], D_80065E60[];

u8 *func_8000A830(void) {
    u8 *p;
    if (D_80047E90 != 0) {
        p = func_8000B530();
    } else {
        p = D_800980BC + func_8000A690() * 0x114;
    }
    return p;
}

s32 func_80008630(s32 c) {
    if ((u8)(c - 0x30) < 10) return (u8)c - 0x30;
    if ((u8)(c - 0x61) < 26) return (u8)c - 0x57;
    if ((u8)(c - 0x41) < 26) return (u8)c - 0x37;
    return 0;
}

u8 *func_800084E0(u8 *a, s32 f) {
    s32 i = func_80007E40(*a);
    if (f & 0x8000) {
        if (i >= 0) return D_80065E60 + i * 0x45;
        return D_800458C0;
    }
    if (f & 0x2000) {
        if (i < 0) return D_80045880;
        return D_80065060 + i * 0x1E;
    }
    if (i < 0) return D_80045880;
    return D_80064260 + i * 0x1E;
}

s32 func_80008594(u8 *a, s32 f) {
    u8 *p;
    s32 lo, hi;
    if (f & 0x8000) {
        if (f & 4) return 0x18;
        p = func_800084E0(a, f);
        if (p == 0) return 6;
        lo = p[0];
        hi = p[1];
        if (hi < lo) return 6;
        return hi - lo + 1;
    }
    if (f & 0x4000) return 8;
    if (f & 4) return 0xE;
    p = func_800084E0(a, f);
    if (p == 0) return 4;
    lo = p[1] >> 4;
    hi = p[1] & 0xF;
    if (hi < lo) return 4;
    return hi - lo + 1;
}
