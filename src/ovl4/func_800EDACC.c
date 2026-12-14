#include "common.h"

typedef struct { char p[0x3C]; u16 f3C; } P;
typedef struct { char p0[0x78]; u32 f78; char p7c[6]; u16 f82; char p84[0x6A]; u8 fEE; char pEF[0x1F5]; SLOT_OF(P) f2E4; } X;
typedef struct { char p0[0x80]; u16 f80; u16 f82; char p84[2]; u16 f86; } Y;

s32 func_800EDACC(X *a, Y *b, s32 c) {
    s32 r = 0;
    switch (c) {
    case 0x93:
        if (!(a->f78 & 0x200)) return 0;
        if (!(SLOT_PTR(P, a->f2E4)->f3C & 0x80)) break;
        if ((a->f78 & 5) == 5) return 1;
        break;
    case 0x97:
        if (!(a->f78 & 0x400)) return 0;
        if (!(SLOT_PTR(P, a->f2E4)->f3C & 0x100)) break;
        if ((a->f78 & 5) == 5) return 1;
        break;
    case 0x5E:
    case 0x5F:
        if (!(SLOT_PTR(P, a->f2E4)->f3C & 4)) return 0;
        if (!(a->fEE & 4)) return 0;
        if (!(b->f80 & 0x20)) return 0;
        if (!(b->f86 & 0x220)) return 0;
        if (a->f82 & b->f82 & 5) return 1;
        break;
    case 0x113:
        if (!(SLOT_PTR(P, a->f2E4)->f3C & 0x800)) return 0;
        if (!(a->fEE & 4)) return 0;
        if (!(b->f80 & 8)) return 1;
        break;
    case 0x101:
        if (!(SLOT_PTR(P, a->f2E4)->f3C & 0x200)) return 0;
        if (!(a->fEE & 4)) return 0;
        if (!(b->f80 & 8)) return 1;
        break;
    case 0x106:
        if (!(SLOT_PTR(P, a->f2E4)->f3C & 0x400)) return 0;
        if (!(a->fEE & 4)) return 0;
        if (b->f80 & 8) return 1;
        break;
    case 0x6A:
        r = c - 0x6A;
        break;
    case 0x6B:
        r = c - 0x6B;
        break;
    }
    return r;
}
