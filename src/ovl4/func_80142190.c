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
    s32 unk4;                           /* kind, 0x19 = ladder */
    s32 unk8;                           /* holder */
    s32 unkC;                           /* last holder */
    s32 unk10;                          /* last one hit */
    s32 unk14;                          /* men on it */
    s32 unk18;
    s32 unk1C;                          /* frame counter */
    u16 unk20;
    char pad22[0x2];
    s32 unk24;                          /* frames it shakes */
    Place unk28;                        /* where that began */
    Place unk44;                        /* position */
    Place unk60;                        /* speed */
    Place unk7C;                        /* acceleration */
    char pad98[0x10];
    Vec3 unkA8;
} Item;                                 /* 0xB4 */
typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    char pad18[0x340];
} Man;                                  /* 0x358 */
extern Man D_80159990[];
extern Item D_8016AE10[];
s32 func_80025674(s32, s32);
void func_80036140(f32 (*)[4], f32, f32, f32);
void func_80038900(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80038B20 */
void func_80038B20(f32 (*)[4], f32, f32, f32, f32 *, f32 *, f32 *);
#endif
s32 func_8012DFF4(void);
s32 func_8012E040(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C and func_8012EAC4 */
s32 func_8012E13C(s32, s32);
void func_8012EAC4(s32, f32, Vec3 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EE14 */
Vec3 *func_8012EE14(Vec3 *, Vec3 *, Vec3 *);
#endif
void func_80140FD4(s32, Vec3 *);
void func_80141D70(s32, s32, Vec3 *);

/* moves the ladder: stands, shakes or falls over */
void func_80142190(s32 index) {
    f32 tilt[4][4];
    f32 turn[4][4];
    Vec3 top;
    Vec3 v;
    Item *item = &D_8016AE10[index];
    s32 angle;

    if (item->unk4 == 0x19) {
        if (item->unk20 & 0x100) {
            if (!(item->unk20 & 0x4000) && ++item->unk1C == 0x17) {
                if (D_80159990[item->unkC].unk14 == 0x8D) {
                    func_80025674(0, 4);
                    item->unk20 |= 0x8000;
                } else {
                    angle = -func_8012E13C(item->unk44.unk14, item->unk44.unk18);
                    if (func_8012E040(500)) {
                        angle = func_8012E13C(angle, 0x800);
                    }
                    func_8012EAC4(angle, 1.0f, &v);
                    func_80141D70(index, 2, &v);
                }
            }
        }
        if (item->unk20 & 0x2000) {
            if (item->unk24 & 4) {
                item->unk44.pos.x = item->unk28.pos.x + func_8012DFF4() % 3 - 1.25;
                item->unk44.pos.z = item->unk28.pos.z + func_8012DFF4() % 3 - 1.25;
            } else {
                item->unk44.pos.x = item->unk28.pos.x;
                item->unk44.pos.z = item->unk28.pos.z;
            }
            if (--item->unk24 < 0) {
                item->unk20 &= ~0x2000;
            }
        }
        if (item->unk20 & 0x4000) {
            func_8012EE14(&item->unk44.pos, &item->unk60.pos, &item->unk44.pos);
            func_8012EE14(&item->unk28.pos, &item->unk60.pos, &item->unk28.pos);
            func_8012EE14(&item->unk60.pos, &item->unk7C.pos, &item->unk60.pos);
            func_80140FD4(index, &v);
            func_8012EE14(&item->unk44.pos, &v, &item->unk44.pos);
            func_8012EE14(&item->unk28.pos, &v, &item->unk28.pos);
            item->unk44.unkC = func_8012E13C(item->unk44.unkC, item->unk60.unkC);
            item->unk44.unk10 = func_8012E13C(item->unk44.unk10, item->unk60.unk10);
            item->unk44.unk14 = func_8012E13C(item->unk44.unk14, item->unk60.unk14);
            item->unk60.unkC = func_8012E13C(item->unk60.unkC, item->unk7C.unkC);
            item->unk60.unk10 = func_8012E13C(item->unk60.unk10, item->unk7C.unk10);
            item->unk60.unk14 = func_8012E13C(item->unk60.unk14, item->unk7C.unk14);
            if (item->unk44.unkC >= 0) {
                if (item->unk44.unkC >= 0x400) {
                    item->unk44.unkC = 0x800;
                } else {
                    item->unk44.unkC = 0;
                }
            }
            if (item->unk44.unk10 >= 0x400) {
                item->unk44.unk10 = 0x400;
            }
            if (item->unk44.unk10 <= -0x400) {
                item->unk44.unk10 = -0x400;
            }
            func_80036140(tilt, item->unk44.unkC * (360.0 / 4096), 0.0f, item->unk44.unk10 * (360.0 / 4096));
            func_80036140(turn, 0.0f, -item->unk44.unk18 * (360.0 / 4096), 0.0f);
            func_80038900(tilt, turn, tilt);
            func_80038B20(tilt, 0.0f, 0.0f, 126.0f, &top.x, &top.y, &top.z);
            func_8012EE14(&item->unk28.pos, &top, &item->unk44.pos);
            if (item->unk44.unkC >= 0 || item->unk44.unk10 <= -0x400 || item->unk44.unk10 >= 0x400) {
                item->unk20 = 0x18;
                item->unkA8 = item->unk44.pos;
                item->unkA8.y += 90.0;
                item->unk60.pos.y = -5.25f;
                item->unk7C.pos.y = -1.75f;
            }
        }
    }
}
