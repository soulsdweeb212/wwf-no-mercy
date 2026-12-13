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
    s32 unk14;
    s32 unk18;
    s32 unk1C;                          /* frame counter */
    u16 unk20;
    char pad22[0x2];
    s32 unk24;
    Place unk28;
    Place unk44;                        /* position */
    Place unk60;                        /* speed */
    Place unk7C;                        /* acceleration */
    char pad98[0x10];
    Vec3 unkA8;                         /* position when let go */
} Item;                                 /* 0xB4 */
typedef struct Man {
    char pad0[0x8];
    s32 unk8;
    char padC[0x30];
    s32 unk3C;
    char pad40[0x42];
    u16 unk82;
    char pad84[0x6B];
    u8 unkEF;
    char padF0[0x1C];
    s32 unk10C;
    char pad110[0x10];
    Vec3 unk120;
    char pad12C[0x358 - 0x12C];
} Man;                                  /* 0x358 */
extern Man D_80159990[];
extern Item D_8016AE10[];
void bzero(void *, s32);
s32 func_8012DFF4(void);
s32 func_8012E0DC(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
s32 func_8012E13C(s32, s32);
#endif
void func_8012E208(s32 *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EAC4 */
void func_8012EAC4(s32, f32, Vec3 *);
#endif
void func_80140000(s32);
void func_801400C4(s32);

/* the man lets go of his item: 0 knocked away, 1 thrown away, 2 dropped, 3 thrown at somebody, 4 destroyed */
void func_80141880(Man *man, s32 how) {
    Item *item;

    if (man->unkEF & 1) {
        if (how == 4) {
            man->unkEF = 0;
            func_801400C4(man->unk3C);
            return;
        }
        man->unkEF = 0;
        item = &D_8016AE10[man->unk3C];
        item->unk8 = -1;
        item->unk10 = -1;
        item->unkA8 = man->unk120;
        if (man->unk82 & 1) {
            if (item->unkA8.x >= 225.0) {
                item->unkA8.x = 200.0f;
            }
            if (item->unkA8.x <= -225.0) {
                item->unkA8.x = -200.0f;
            }
            if (item->unkA8.z >= 225.0) {
                item->unkA8.z = 200.0f;
            }
            if (item->unkA8.z <= -225.0) {
                item->unkA8.z = -200.0f;
            }
        }
        func_80140000(man->unk3C);
        item->unk1C = 0;
        item->unk20 |= 8;
        bzero(&item->unk60, sizeof(Place));
        bzero(&item->unk7C, sizeof(Place));
        switch (how) {
        case 0:
            item->unk20 |= 0x10;
            item->unk60.pos.y = func_8012DFF4() % 7 + 16.0;
            item->unk7C.pos.y = -1.75f;
            item->unk60.unk18 = (func_8012DFF4() % 10 - 5) * (4096 / 360.0);
            break;
        case 1:
            item->unk20 |= 0x20;
            func_8012EAC4(func_8012E13C(man->unk10C, 0x38E), 3.0f, &item->unk60.pos);
            item->unk60.pos.y = -5.25f;
            item->unk7C.pos.y = -1.75f;
            break;
        case 2:
            item->unk20 |= 0x440;
            item->unk60.pos.y = -10.0f;
            if (item->unk20 & 0x100) {
                item->unk44.unkC = -0x400;
                item->unk44.unk10 = 0;
            } else {
                func_8012E208(&item->unk44.unkC, (func_8012E0DC(item->unk44.unkC) >= 0x400) << 11, 0x400);
                func_8012E208(&item->unk44.unk14, (func_8012E0DC(item->unk44.unk14) >= 0x400) << 11, 0x400);
            }
            break;
        case 3:
            item->unk20 |= 0x80;
            func_8012EAC4(man->unk10C, 30.0f, &item->unk60.pos);
            item->unk60.pos.y = 5.0f;
            item->unk7C.pos.y = -1.75f;
            item->unk60.unk18 = (func_8012DFF4() % 20 - 10) * (4096 / 360.0);
            if (man->unk82 & 4) {
                if (D_80159990[man->unk8].unk82 & 1) {
                    item->unk60.pos.y = func_8012DFF4() % 5 + 17.0;
                    item->unk60.pos.x *= 0.65;
                    item->unk60.pos.z *= 0.65;
                }
            }
            item->unk7C.pos.x = -(item->unk60.pos.x * (1 / 75.0));
            item->unk7C.pos.z = -(item->unk60.pos.z * (1 / 75.0));
            break;
        }
    }
}
