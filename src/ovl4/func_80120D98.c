#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Move { char pad0[0x20]; s32 unk20; } Move;
typedef struct Man {
    char pad0[0x8];
    s32 unk8;
    s32 unkC;
    char pad10[0x4];
    s32 unk14;
    char pad18[0x60];
    s32 unk78;
    char pad7C[0x4];
    u16 unk80;
    u16 unk82;
    char pad84[0x1A];
    s16 unk9E;
    s16 unkA0;
    char padA2[0x2];
    s16 unkA4;
    char padA6[0x56];
    Vec3 unkFC;
    char pad108[0x1E9];
    u8 unk2F1;
    char pad2F2[0x1E];
    SLOT_OF(Move) unk310;
    char pad314[0x44];
} Man;                          /* 0x358 */

typedef struct Item {
    s32 unk0;
    s32 unk4;
    char pad8[8];
    s32 unk10;
    char pad14[0xC];
    s32 unk20;
    char pad24[0x20];
    Vec3 unk44;
    char pad50[0x64];
} Item;                         /* 0xB4 */

extern Man D_80159990[];
extern Item D_8016AE10[];

f32 func_8012E0F0(f32);

/* list of the men (and items, 100 + n) that can be hit; ends with -1, the opponent first */
void func_80120D98(Man *man, s32 item, s32 kind, s32 *list) {
    s32 i;
    s32 n;
    s32 not80;
    s32 not82;
    s32 want;
    s32 state;
    s32 mask;
    u32 bits;
    Item *obj;
    s32 tmp;

    for (i = 0; i < 11; i++) {
        list[i] = -1;
    }
    not80 = 0;
    not82 = 0;
    want = -1;
    state = -1;
    switch (kind) {
    case 0:
        if (man->unk78 & 8) {
            not80 = 0xC3;
            not82 = 0x1A;
            want = 0x20;
        } else {
            not80 = 3;
            if (man->unk78 & 0x20) {
                not82 = 6;
            } else {
                state = 0x52;
                if (man->unk82 & 1) {
                    not82 = 4;
                } else if (man->unk82 & 0x3C0) {
                    not82 = 4;
                }
            }
        }
        break;
    case 1:
    case 3:
    case 0x15:
    case 0x16:
    case 0x19:
    case 0x1C:
    case 0x1D:
    case 0x1E:
        not80 = 0xD;
        if (man->unk82 & 1) {
            not82 = 4;
        } else if (man->unk82 & 4) {
            not82 = 0x3C1;
        }
        state = 9;
        break;
    case 0xA:
    case 0xD:
        not80 = 0xD;
        if (man->unk82 & 1) {
            not82 = 4;
        } else if (!(man->unk82 & 2)) {
            not82 = 3;
        }
        break;
    case 5:
    case 8:
    case 9:
    case 0xC:
    case 0x1F:
        not80 = 5;
        if (man->unkA4 < man->unk2F1 || (SLOT_PTR(Move, man->unk310)->unk20 & 0x100)) {
            not80 = 0xD;
        } else if (man->unkA4 == man->unk2F1) {
            want = 8;
        }
        if (man->unk82 & 1) {
            not82 = 0x404;
        } else if (man->unk82 & 4) {
            not82 = 3;
        }
        state = 0x82;
        break;
    case 6:
    case 7:
    case 0xB:
    case 0xE:
        not80 = 5;
        if (man->unkA4 < man->unk2F1) {
            want = 0x80000;
        } else if (man->unkA4 == man->unk2F1) {
            want = 8;
        }
        if (man->unk82 & 1) {
            not82 |= 4;
        } else if (man->unk82 & 4) {
            not82 |= 3;
        }
        break;
    case 0xF:
    case 0x10:
        not80 = 5;
        if (man->unk82 & 1) {
            not82 = 4;
        } else if (man->unk82 & 4) {
            not82 = 3;
        }
        state = 0x82;
        break;
    case 0x11:
        not80 = 0xD;
        not82 = 6;
        break;
    case 0x12:
        not80 = 5;
        not82 = 5;
        break;
    case 0x13:
        not80 = 0xD;
        not82 = 3;
        break;
    case 2:
    case 4:
        not80 = 5;
        want = 8;
        break;
    case 0x17:
        not80 = 0xD;
        break;
    case 0x14:
        not80 = 0x205;
        want = 0x100;
        break;
    case 0x18:
        not80 = 0xD;
        state = 9;
        break;
    case 0x1A:
        not80 = 0xD;
        want = 0x80000;
        break;
    case 0x1B:
        not80 = 0xD;
        not82 = 0x3C3;
        break;
    }
    mask = not80 | (not82 << 16);
    n = 0;
    for (i = 0; i < 4; i++) {
        if (i == man->unk9E) {
            continue;
        }
        if (D_80159990[i].unkA0 == -1) {
            continue;
        }
        if (kind == 0x18 && i == D_8016AE10[item].unk10) {
            continue;
        }
        bits = D_80159990[i].unk80 | (D_80159990[i].unk82 << 16);
        if (D_80159990[i].unk14 != state) {
            if (bits & mask) {
                continue;
            }
            if (!(bits & want)) {
                continue;
            }
        }
        if (kind == 0 && i == man->unkC) {
            continue;
        }
        list[n++] = i;
    }
    if (kind != 0x19 && kind != 0x1A) {
        for (i = 0; i < 7; i++) {
            obj = &D_8016AE10[i];
#ifdef TARGET_PC
            /* PC: the field at +0x20 has 16 bits, and the N64 reads it with the two bytes behind it as one number.
             * 0x41040000 and 0x1040000 lie in the high half, the field itself: 0x4104 and 0x104 there. */
            if (obj->unk4 == 0x19 && (*(u16 *)&obj->unk20 & 0x4104) == 0x104 &&
#else
            if (obj->unk4 == 0x19 && (obj->unk20 & 0x41040000) == 0x1040000 &&
#endif
                (func_8012E0F0(obj->unk44.y - man->unkFC.y) < 150.0 || kind == 0x18)) {
                list[n++] = i + 100;
            }
        }
    }
    for (i = 0; list[i] != -1; i++) {
        if (list[i] == man->unk8) {
            if (i != 0) {
                tmp = list[0];
                list[0] = list[i];
                list[i] = tmp;
            }
            break;
        }
    }
}
