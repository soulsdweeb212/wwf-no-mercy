#include "common.h"

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct Place {
    Vec3 pos;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} Place;                                /* 0x1C */
typedef struct Item {
    s32 unk0;
    s32 unk4;                           /* kind */
    s32 unk8;                           /* holder */
    s32 unkC;                           /* last holder */
    s32 unk10;                          /* last one hit */
    s32 unk14;                          /* men on it */
    s32 unk18;
    s32 unk1C;
    u16 unk20;
    char pad22[0x2];
    s32 unk24;                          /* frames it shakes */
    Place unk28;                        /* where that began */
    Place unk44;                        /* position */
    Place unk60;                        /* speed */
    Place unk7C;                        /* acceleration */
    char pad98[0x1C];
} Item;                                 /* 0xB4 */
extern Item D_8016AE10[];
void bzero(void *, s32);
s32 func_8012DFF4(void);
s32 func_8012E040(s32);
s32 func_8012E0DC(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
s32 func_8012E13C(s32, s32);
#endif
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ED34 */
s32 func_8012ED34(f32, f32);
#endif
void func_8012EDCC(Vec3 *);
void func_8012EE4C(Vec3 *, f32, Vec3 *);

/* an item (the ladder) is hit: it shakes or falls over */
void func_80141D70(s32 index, s32 hit, Vec3 *dir) {
    Item *item = &D_8016AE10[index];
    s32 taken;
    s32 chance;
    s32 power;
    s32 angle;

    if (item->unk14 != -1 || item->unk18 != -1) {
        taken = 1;
    } else {
        taken = 0;
    }
    switch (hit) {
    case 0:
    case 1:
    case 5:
        chance = 0;
        break;
    case 2:
    case 3:
    case 4:
    case 11:
        chance = 1000;
        break;
    case 6:
    case 7:
        chance = taken ? 250 : 1000;
        break;
    case 8:
    case 9:
    case 10:
        chance = taken ? 500 : 1000;
        break;
    }
    if (func_8012E040(chance)) {
        hit = 2;
    } else if (hit != 0) {
        hit = 1;
    }
    switch (hit) {
    case 0:
    case 1:
        if (!(item->unk20 & 0x4000)) {
            item->unk20 |= 0x2000;
            if (hit == 0) {
                item->unk24 = func_8012DFF4() % 10 + 9;
            } else {
                item->unk24 = func_8012DFF4() % 20 + 20;
            }
            item->unk28 = item->unk44;
        }
        break;
    case 2:
        item->unk20 = (item->unk20 | 0x4000) & ~0x2000;
        bzero(&item->unk60, sizeof(Place));
        bzero(&item->unk7C, sizeof(Place));
        power = func_8012DFF4() % 15 + 10;
        if (item->unk14 == -1 && item->unk18 == -1) {
            item->unk60.pos = *dir;
            func_8012EDCC(&item->unk60.pos);
            power *= 2;
            func_8012EE4C(&item->unk60.pos, func_8012DFF4() % 3 + 5, &item->unk60.pos);
            item->unk60.pos.y = 0.0f;
            item->unk7C.pos.x = -(item->unk60.pos.x * 0.025);
            item->unk7C.pos.z = -(item->unk60.pos.z * 0.025);
        }
        angle = func_8012E294(-func_8012E13C(item->unk44.unk14, item->unk44.unk18), func_8012ED34(dir->x, dir->z));
        if (func_8012E0DC(angle) < 0x11D || func_8012E0DC(angle) >= 0x6E3) {
            if (func_8012E0DC(angle) > 0x400) {
                item->unk60.unk10 = -power;
            } else {
                item->unk60.unk10 = power;
            }
        } else {
            if (angle > 0) {
                item->unk60.unkC = -power;
            } else {
                item->unk60.unkC = power;
            }
        }
        item->unk7C.unkC = item->unk60.unkC * (1.0 / 6);
        item->unk7C.unk10 = item->unk60.unk10 * (1.0 / 6);
        item->unk28 = item->unk44;
        if (item->unk28.pos.y >= 153.0) {
            item->unk28.pos.y = 90.0f;
        } else {
            item->unk28.pos.y = 0.0f;
        }
        break;
    }
}
