#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Move {
    char pad0[0xD];
    s8 unkD[3];
    char pad10[0x10];
    s32 unk20;
} Move;                         /* 0x24 */
typedef struct Man {
    char pad0[0x8];
    s32 unk8;
    char padC[0x8];
    s32 unk14;
    char pad18[0x24];
    s32 unk3C;
    char pad40[0x4];
    s32 unk44;
    char pad48[0x3A];
    u16 unk82;
    char pad84[0x1A];
    s16 unk9E;
    char padA0[0x4];
    s16 unkA4;
    char padA6[0x6E];
    Vec3 unk114[34];
    char pad2AC[0x44];
    u8 unk2F0;
    u8 unk2F1;
    char pad2F2[0x1E];
    SLOT_OF(Move) unk310;
    char pad314[0x44];
} Man;                                  /* 0x358 */
typedef struct Item {
    char pad0[0x44];
    Vec3 unk44;
    char pad50[0x64];
} Item;                         /* 0xB4 */

extern Man D_80159990[];
extern Item D_8016AE10[];
extern f32 D_8016B728[][28];
extern s8 *D_80146844[];
extern s8 D_8014689C[];

void func_80120D98(Man *, s32, s32, s32 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 */
f32 func_8012EA74(Vec3 *, Vec3 *);
#endif
f32 func_80142730(Man *, s32, Vec3 *);

/* number of the man (or 100 + item) that the strike hits, -1 = none */
s32 func_8012069C(Man *man, s32 item, s32 kind) {
    s32 list[11];
    Vec3 pos;
    Vec3 centre;
    Vec3 hand;
    Vec3 tip;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 count;
    s32 body;
    s32 part;
    s8 *parts;
    f32 radius;
    f32 low;
    f32 high;
    f32 itemRadius;
    Man *other;
    Item *obj;

    if (kind == 0x18 || (man->unkA4 >= man->unk2F0 && man->unk2F1 >= man->unkA4)) {
        func_80120D98(man, item, kind, list);
        if (kind == 0x18) {
            radius = func_80142730(man, item, &pos);
        } else {
            pos = man->unk114[1];
        }
        for (i = 0; (n = list[i]) != -1; i++) {
            if (n < 100) {
                other = &D_80159990[n];
                centre = other->unk114[1];
                low = 10000.0f;
                for (j = 1; j < 20; j++) {
                    if (other->unk114[j].y < low) {
                        low = other->unk114[j].y;
                    }
                }
                high = low + D_8016B728[n][20];
            } else {
                obj = &D_8016AE10[n - 100];
                centre = obj->unk44;
                high = obj->unk44.y + 126.0;
                low = obj->unk44.y - 126.0;
                itemRadius = 60.0f;
            }
            switch (kind) {
            case 0x14:
            case 0x17:
                if (n < 100) {
                    return n;
                }
                break;
            case 2:
            case 4:
                if (n < 100 && n == man->unk8 && (man->unk82 & other->unk82 & 0x3C5)) {
                    return n;
                }
                break;
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 0x1C:
            case 0x1F:
                if (func_8012EA74(&pos, &centre) <= 460.0) {
                    k = 0;
                    do {
                        parts = D_80146844[SLOT_PTR(Move, man->unk310)->unkD[k]];
                        while (*parts != -1) {
                            part = *parts;
                            hand = man->unk114[part];
                            radius = D_8016B728[man->unk9E][part];
                            if (n < 100) {
                                for (j = 0; (body = D_8014689C[j]) != -1; j++) {
                                    if (func_8012EA74(&hand, &other->unk114[body]) <= radius + D_8016B728[n][body] && hand.y <= high && low <= hand.y) {
                                        return n;
                                    }
                                }
                            } else if (func_8012EA74(&hand, &centre) <= radius + itemRadius && hand.y <= high && low <= hand.y) {
                                return n;
                            }
                            parts++;
                        }
                        if (++k >= 3) {
                            break;
                        }
                    } while (1);
                }
                break;
            case 1:
            case 3:
            case 0x11:
            case 0x12:
            case 0x13:
            case 0x15:
            case 0x16:
            case 0x18:
            case 0x19:
            case 0x1A:
            case 0x1B:
            case 0x1D:
            case 0x1E:
                if (func_8012EA74(&pos, &centre) <= 460.0) {
                    count = (kind == 3 || kind == 0x18) ? 1 : 3;
                    for (k = 0; k < count; k++) {
                        if (kind == 3) {
                            radius = func_80142730(man, man->unk3C, &tip);
                            hand = tip;
                        } else if (kind == 0x18) {
                            hand = pos;
                        } else {
                            part = SLOT_PTR(Move, man->unk310)->unkD[k];
                            hand = man->unk114[part];
                            radius = D_8016B728[man->unk9E][part];
                        }
                        if (n < 100) {
                            for (j = 0; (body = D_8014689C[j]) != -1; j++) {
                                if (func_8012EA74(&hand, &other->unk114[body]) <= radius + D_8016B728[n][body] && hand.y <= high && low <= hand.y) {
                                    return n;
                                }
                            }
                        } else if (func_8012EA74(&hand, &centre) <= radius + itemRadius && hand.y <= high && low <= hand.y) {
                            return n;
                        }
                    }
                }
                break;
            }
        }
    }
    return -1;
}
