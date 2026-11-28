#include "common.h"

/* identical to func_8001195C (matched), with its names changed by decompdecomp */
extern s16 D_80069F26;
extern s16 D_80069F26;
extern s32 D_80047FF4;
extern void *D_8006A220;
extern u8 *D_8006A224;
extern s32 func_8000062C(s32, void *, s32);
extern void *func_800007D4(s32);
extern s32 func_8000093C(void *);
extern s32 func_80003BD0(s32 *, s32);
extern s32 func_80003C94(s32 *, s32, void *);

s16 func_80011980(s16 a) {
    return *(s16 *)((char *)&D_80069F26 + a * 0xC0);
}

void func_800119A4(void) {
    s32 sp10[4];
    u32 i;
    u16 *p;
    u16 *q;
    if (D_80047FF4 != 0) {
        D_8006A220 = func_800007D4(0x5A6C);
        p = func_800007D4(4);
        for (i = 0; i < 0x169B; i++) {
            func_80003BD0(sp10, (i + 0x2DD9) & 0xFFFF);
            func_8000062C(sp10[0], p, 4);
            q = (u16 *)((char *)D_8006A220 + i * 4);
            q[0] = p[0];
            q[1] = p[1];
        }
        func_8000093C(p);
        D_80047FF4 = 0;
    }
}

u8 func_80011AE8(s16 a) {
    u8 *e = D_8006A224 + *(s16 *)((char *)&D_80069F26 + a * 0xC0) * 0x24 - 0x67284;
    u8 t = e[0xD];
    if (t != 0 && *(s16 *)((char *)&D_80069F26 + a * 0xC0) >= t) {
        return e[0xE];
    }
    return e[0] >> 4;
}

void func_80011B68(void) {
    s32 a[4];
    s32 b[4];
    func_80003BD0(a, 0x2BF);
    D_8006A224 = func_800007D4(a[2]);
    func_80003C94(b, 0x2BF, D_8006A224);
}
