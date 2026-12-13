#include "common.h"

typedef struct E E;
typedef struct { char p0[0x20]; s32 f20; } Sub310;
struct E {
    char p0[8]; s32 f8; char pC[8]; s32 f14; s32 f18; char p1C[0x64]; u16 h80; u16 h82; char p84[0x28C]; Sub310 *f310; char p314[0x44];
};
typedef struct { char p0[0x38]; s32 f38; } Sub2E4;
typedef struct A_8013A738 { char p0[0x2E4]; Sub2E4 *f2E4; } A;
extern s32 func_800EDACC(A *, E *, s32);
extern char D_80159CA0[];

s32 func_8013A738(A *a, E *p) {
    s32 m;
    s32 n;
    s32 t;
    s32 x;
    s32 y;
    Sub310 *q;

    if (p->f14 == 0x82 && p->f18 < 3) {
        m = 0x100000;
        if (p->h82 & 0x44) {
            m = 0x200000;
        }
        if (a->f2E4->f38 & m) {
            if (m & 0x200000) {
                return 0x118;
            }
            return 0x117;
        }
    }
    if ((p->h82 & 0x402) && (a->f2E4->f38 & 0x80)) {
        return 0x107;
    }
    n = 0;
    if (p->h82 & 1) {
        x = p->h80;
        if (x & 0xC0) {
            t = p->f14;
            if (t >= 0x44) {
                if (t < 0x46) {
                    n = 8;
                } else if (t < 0x4C) {
                    if (t >= 0x48) {
                        if (x & 0x40) {
                            q = p->f310;
                        } else {
                            y = p->f8;
                            t = y << 3;
                            t -= y;
                            t <<= 2;
                            t -= y;
                            t <<= 2;
                            t -= y;
                            t <<= 3;
                            q = *(Sub310 **)(D_80159CA0 + t);
                        }
                        x = q->f20;
                        if (!(x & 0x800000)) {
                            n = 8;
                        }
                    }
                }
            }
        } else if (x & 8) {
            n = 8;
        }
        if (n) {
            if (func_800EDACC(a, p, 0x106)) {
                return 0x106;
            }
            if (a->f2E4->f38 & 0x40) {
                return 0x105;
            }
        } else {
            if (func_800EDACC(a, p, 0x101)) {
                return 0x101;
            }
            if (a->f2E4->f38 & 0x20) {
                return 0x100;
            }
        }
    }
    n = 0;
    if (p->h82 & 0x44) {
        x = p->h80;
        if (x & 0xC0) {
            t = p->f14;
            if (t >= 0x44) {
                if (t < 0x46) {
                    n = 8;
                } else if (t < 0x4C) {
                    if (t >= 0x48) {
                        if (x & 0x40) {
                            q = p->f310;
                        } else {
                            y = p->f8;
                            t = y << 3;
                            t -= y;
                            t <<= 2;
                            t -= y;
                            t <<= 2;
                            t -= y;
                            t <<= 3;
                            q = *(Sub310 **)(D_80159CA0 + t);
                        }
                        x = q->f20;
                        if (!(x & 0x800000)) {
                            n = 8;
                        }
                    }
                }
            }
        } else if (x & 8) {
            n = 8;
        }
        if (n) {
            if (a->f2E4->f38 & 0x100) {
                return 0x108;
            }
        } else if (a->f2E4->f38 & 0x80) {
            return 0x107;
        }
    }
    return 0;
}
