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
    case 27: case 28: ret = 0x2B; break;
    case 3: case 30:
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
    case 4:
        ret = 4;
        if (e->unk86 & 0x20) {
            ret = 3;
        }
        break;
    case 6: ret = 5; break;
    case 82:
        if (e->sub == 2) ret = 6;
        break;
    case 49:
        if (e->sub < 4) {
            ret = 0xF;
        } else if ((u32)(e->sub - 4) < 3) {
            ret = 0x13;
        }
        break;
    case 50: ret = 0x10; break;
    case 51: case 109: ret = 0x12; break;
    case 24: case 52: ret = 0x14; break;
    case 60: ret = 0x15; break;
    case 46: case 69: case 71: case 73: case 75: case 83: case 84: ret = 7; break;
    case 7: case 8: case 26: case 31: case 32: case 33: case 35: case 36: case 37: case 38: case 39: case 41: case 42: case 43: case 44: case 183: ret = 8; break;
    case 34:
        if (e->unk9E == o->unk9E || e->sub >= 2) ret = 8;
        break;
    case 1: case 2: case 129: ret = 1; break;
    case 53: ret = 0x11; break;
    case 80:
        if (e->unk9E == o->unk9E) {
            ret = 0xB;
            break;
        }
        switch (e->sub) {
        case 0: case 1: case 2: case 3: ret = 1; break;
        case 5: ret = 0x11; break;
        case 4: case 7: case 8: ret = 0xB; break;
        }
        break;
    case 79: ret = 0x18; break;
    case 81: ret = 0xD; break;
    case 10:
        if (!(e->unkF4 & 0xB)) break;
    case 121: case 122: case 123: case 124: case 125:
        ret = 0x19;
        break;
    case 113: case 114: case 117: case 118: case 119: case 120: ret = 0x1A; break;
    case 115: case 116: ret = 0x1B; break;
    case 9: case 76: case 77: case 107: ret = 0xE; break;
    case 158: case 159: ret = 0x2A; break;
    case 105: ret = 0x22; break;
    case 106: ret = 0x23; break;
    case 11: ret = 0x1C; break;
    case 12: ret = 0x1D; break;
    case 127: ret = 0x27; break;
    case 128: ret = 0x28; break;
    case 130: ret = 0x26; break;
    case 17: case 19: ret = 0x20; break;
    case 18: case 20: ret = 0x21; break;
    case 85: case 93: case 95: ret = 0x2C; break;
    case 86: case 94: case 96: ret = 0x2D; break;
    case 21: case 22: case 45: ret = 0x2E; break;
    case 78: ret = 0x2F; break;
    case 90: case 92: ret = 0xC; break;
    case 40: case 97: ret = 9; break;
    case 98: ret = 0xA; break;
    case 111: case 155: ret = 0x30; break;
    case 110: case 154: ret = 0x31; break;
    case 138: ret = 0x32; break;
    case 151: ret = 0x33; break;
    case 163: ret = 0x34; break;
    case 54: ret = 0x35; break;
    case 56: ret = 0x36; break;
    case 165: ret = 0x37; break;
    case 66: case 68: case 74: ret = 0x38; break;
    case 70: case 72: ret = 0x39; break;
    case 29: ret = 0x3A; break;
    case 112:
        if ((D_8015A6F0[0x80] & 0x40) && (e->unk82 & 2)) ret = 0x29;
        break;
    case 198: ret = 0x3B; break;
    case 196: ret = 0x3C; break;
    case 99: ret = 0xF; break;
    case 200: ret = 0x3D; break;
    }
    f = e->unk8C;
    if (f & 0x20) ret = 0x16;
    if (f & 0x40) ret = 0x17;
    return ret;
}
