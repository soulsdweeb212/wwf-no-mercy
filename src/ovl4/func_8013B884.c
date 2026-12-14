#include "common.h"

typedef struct { char p0[0x20]; u32 fl; } W;
typedef struct {
    char p0[8];
    s32 id;
    char pc[8];
    s32 f14;
    s32 f18;
    char p1c[0x64];
    u16 h80;
    u16 h82;
    char p84[0x310 - 0x84];
    SLOT_OF(W) w310;
    char p314[0x358 - 0x314];
} P;
typedef struct { char p[0x38]; u32 f38; } H;
typedef struct { char p[0x2E4]; SLOT_OF(H) h2E4; } G;
extern P D_80159990[];
s32 func_800EDACC(G *, P *, s32);

s32 func_8013B884(G *a, P *b) {
    u32 m;
    s32 v;
    if (b->h80 & 0xC0) {
        v = 0x111;
        switch (b->f14) {
        case 0x44:
        case 0x45:
            v = 0x112;
            break;
        case 0x7F:
        case 0x80:
            v = 0x111;
            break;
        case 0x48:
        case 0x49:
        case 0x4A:
        case 0x4B:
            if (b->h80 & 0x40) {
                m = SLOT_PTR(W, b->w310)->fl;
            } else {
                m = SLOT_PTR(W, D_80159990[b->id].w310)->fl;
            }
            if (m & 0x800000) {
                v = 0x111;
            } else {
                v = 0x112;
            }
            break;
        case 0x82:
            if (b->f18 < 3 && (b->h82 & 1)) {
                v = 0x119;
            }
            break;
        }
    } else {
        if (func_800EDACC(a, b, 0x113)) {
            return 0x113;
        }
        if (b->h80 & 8) {
            v = 0x112;
        } else {
            v = 0x111;
        }
    }
    if (v == 0x111) m = 0x20000;
    if (v == 0x112) m = 0x40000;
    if (v == 0x119) m = 0x400000;
    if (!(SLOT_PTR(H, a->h2E4)->f38 & m)) {
        v = 0;
    }
    return v;
}
