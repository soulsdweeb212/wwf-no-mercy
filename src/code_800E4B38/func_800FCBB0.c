#include "common.h"

typedef struct {
    char pad0[0x14];
    s32 state;
    s32 sub;
    char pad1C[0x82 - 0x1C];
    u16 unk82;
    char pad84[2];
    u16 unk86;
    char pad88[4];
    u16 unk8C;
    char pad8E[0x10];
    s16 unk9E;
    char padA0[0x54];
    u8 unkF4;
} Ent;
extern u8 *D_8015A6F0;

s32 func_800FCBB0(Ent *e, Ent *o, s32 ret) {
    u16 f;

    if (e->state != 0x30) {
        ret = 0;
    }
    switch (e->state) {
    case 1: ret = 0x2B; break;
    case 2:
        ret = e->unk86;
        if (ret & 0x20) {
            if (e->unk9E != o->unk9E && (ret & 8)) {
                ret = ((ret & 0x40) ? 0x1F : 0) | 0x1E;
            } else {
                ret = 3;
            }
        } else {
            ret = 2;
        }
        break;
    case 3:
        ret = 4;
        if (e->unk86 & 0x20) {
            ret = 3;
        }
        break;
    case 4: ret = 5; break;
    case 5:
        if (e->sub == 2) ret = 6;
        break;
    case 6:
        if (e->sub < 4) {
            ret = 0xF;
        } else if ((u32)(e->sub - 4) < 3) {
            ret = 0x13;
        }
        break;
    case 7: ret = 0x10; break;
    case 8: ret = 0x12; break;
    case 9: ret = 0x14; break;
    case 10: ret = 0x15; break;
    case 11: ret = 7; break;
    case 12:
        if (e->unk9E == o->unk9E || e->sub >= 2) ret = 8;
        break;
    case 13:
        if (e->unk9E == o->unk9E) {
            ret = 0xB;
            break;
        }
        switch (e->sub) {
        case 0: ret = 1; break;
        case 1: ret = 0x11; break;
        case 2: ret = 0x18; break;
        case 3: ret = 0xD; break;
        case 4:
            if (!(e->unkF4 & 0xB)) break;
        case 5:
            ret = 0x19;
            break;
        case 6: ret = 0x1A; break;
        case 7: ret = 0x1B; break;
        case 8: ret = 0xE; break;
        }
        break;
    case 45: ret = 0x2A; break;
    case 14: ret = 0x22; break;
    case 15: ret = 0x23; break;
    case 16: ret = 0x1C; break;
    case 17: ret = 0x1D; break;
    case 18: ret = 0x27; break;
    case 19: ret = 0x28; break;
    case 20: ret = 0x26; break;
    case 21: ret = 0x20; break;
    case 22: ret = 0x21; break;
    case 23: ret = 0x2C; break;
    case 24: ret = 0x2D; break;
    case 25: ret = 0x2E; break;
    case 26: ret = 0x2F; break;
    case 27: ret = 0xC; break;
    case 28: ret = 9; break;
    case 29: ret = 0xA; break;
    case 31: ret = 0x30; break;
    case 32: ret = 0x31; break;
    case 33: ret = 0x32; break;
    case 34: ret = 0x33; break;
    case 35: ret = 0x34; break;
    case 36: ret = 0x35; break;
    case 37: ret = 0x36; break;
    case 38: ret = 0x37; break;
    case 39: ret = 0x38; break;
    case 40: ret = 0x39; break;
    case 41: ret = 0x3A; break;
    case 42:
        if ((D_8015A6F0[0x80] & 0x40) && (e->unk82 & 2)) ret = 0x29;
        break;
    case 43: ret = 0x3B; break;
    case 44: ret = 0x3C; break;
    case 200: ret = 0x3D; break;
    }
    f = e->unk8C;
    if (f & 0x20) ret = 0x16;
    if (f & 0x40) ret = 0x17;
    return ret;
}
