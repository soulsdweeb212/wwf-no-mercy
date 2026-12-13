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
    char pad22[0x22];
    Place unk44;                        /* position */
    Place unk60;                        /* speed */
    Place unk7C;                        /* acceleration */
    f32 unk98;                          /* speed along unk44.unk18 */
    f32 unk9C;
    f32 unkA0;
    f32 unkA4;
    Vec3 unkA8;
} Item;                                 /* 0xB4 */
extern Item D_8016AE10[];
s32 func_80025674(s32, s32);
s32 func_8012E0DC(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
s32 func_8012E13C(s32, s32);
#endif
s32 func_8012E208(s32 *, s32, s32);
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EAC4 and func_8012ED0C */
void func_8012EAC4(s32, f32, Vec3 *);
f32 func_8012ED0C(f32, f32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EE14 */
Vec3 *func_8012EE14(Vec3 *, Vec3 *, Vec3 *);
#endif
void func_801400C4(s32);
void func_80140FD4(s32, Vec3 *);
s32 func_80141508(s32);
void func_80142190(s32);

/* moves the items */
void func_80140A84(void) {
    Vec3 v;
    Item *item;
    s32 i;
    s32 a;
    s32 b;
    s32 p;
    s32 q;
    s32 r;
    s32 s;
    f32 speed;

    for (i = 0; i < 7; i++) {
        item = &D_8016AE10[i];
        if (item->unk20 & 4) {
            item->unk60.pos.x = 0.0f;
            item->unk60.pos.z = 0.0f;
            item->unk7C.pos.x = 0.0f;
            item->unk7C.pos.z = 0.0f;
            if (item->unk4 != 0x19) {
                func_80140FD4(i, &v);
            }
        } else {
            if (item->unk20 & 8) {
                if (item->unk20 & 0x80) {
                    if (!(item->unk20 & 0x400) && func_80141508(i)) {
                        continue;
                    }
                }
                func_80140FD4(i, &v);
                func_8012EE14(&item->unk44.pos, &v, &item->unk44.pos);
                func_8012EE14(&item->unk60.pos, &item->unk7C.pos, &item->unk60.pos);
                item->unk44.unk18 = func_8012E13C(item->unk44.unk18, item->unk60.unk18);
                item->unk60.unk18 += item->unk7C.unk18;
                speed = func_8012ED0C(item->unk60.pos.x, item->unk60.pos.z);
                if (speed <= func_8012ED0C(item->unk7C.pos.x, item->unk7C.pos.z) || speed < 1.5) {
                    item->unk60.pos.x = 0.0f;
                    item->unk60.pos.z = 0.0f;
                    item->unk7C.pos.x = 0.0f;
                    item->unk7C.pos.z = 0.0f;
                }
                if (item->unk20 & 0x400) {
                    if (item->unk20 & 0x800) {
                        if (item->unk20 & 0x100) {
                            item->unk20 = 0x2104;
                            item->unk1C = 0;
                            if (item->unk44.pos.y >= 153.0) {
                                item->unk44.pos.y = 216.0f;
                            } else {
                                item->unk44.pos.y = 126.0f;
                            }
                        } else if (item->unk20 & 0x200) {
                            if (item->unk1C < 5) {
                                item->unk60.pos.x -= item->unk60.pos.x / (5 - item->unk1C);
                                item->unk60.unk18 -= (f32) item->unk60.unk18 / (5 - item->unk1C);
                                item->unk60.pos.z -= item->unk60.pos.z / (5 - item->unk1C);
                            } else {
                                item->unk20 = 4;
                                item->unk60.pos.x = 0.0f;
                                item->unk60.pos.z = 0.0f;
                                item->unk7C.pos.x = 0.0f;
                                item->unk7C.pos.z = 0.0f;
                                item->unk60.pos.y = -5.25f;
                                item->unk7C.pos.y = -1.75f;
                            }
                            item->unk1C++;
                        } else {
                            a = func_8012E0DC(func_8012E294(0, item->unk44.unkC));
                            b = func_8012E0DC(func_8012E294(0, item->unk44.unk14));
                            if (b >= a) {
                                if (a != 0 && a != 0x800) {
                                    if (a < 0x400) {
                                        func_8012E208(&item->unk44.unkC, 0, 0x71);
                                    } else {
                                        func_8012E208(&item->unk44.unkC, 0x800, 0x71);
                                    }
                                } else {
                                    if (b < 0x400) {
                                        func_8012E208(&item->unk44.unk14, 0, 0x71);
                                    } else {
                                        func_8012E208(&item->unk44.unk14, 0x800, 0x71);
                                    }
                                }
                            }
                            if (b < a) {
                                if (b != 0 && b != 0x800) {
                                    if (b < 0x400) {
                                        func_8012E208(&item->unk44.unk14, 0, 0x71);
                                    } else {
                                        func_8012E208(&item->unk44.unk14, 0x800, 0x71);
                                    }
                                } else {
                                    if (a < 0x400) {
                                        func_8012E208(&item->unk44.unkC, 0, 0x71);
                                    } else {
                                        func_8012E208(&item->unk44.unkC, 0x800, 0x71);
                                    }
                                }
                            }
                            p = func_8012E0DC(func_8012E294(item->unk44.unkC, 0));
                            q = func_8012E0DC(func_8012E294(item->unk44.unkC, 0x800));
                            r = func_8012E0DC(func_8012E294(item->unk44.unk14, 0));
                            s = func_8012E0DC(func_8012E294(item->unk44.unk14, 0x800));
                            if ((p < 0xB || q < 0xB) && (r < 0xB || s < 0xB)) {
                                item->unk20 |= 0x200;
                            }
                        }
                    }
                    item->unk14 = -1;
                    item->unk18 = -1;
                    if (item->unk4 == 0x19 && !(item->unk20 & 0x100)) {
                        func_80025674(1, 1);
                        item->unk20 &= 0x7FFF;
                    }
                }
                if (item->unk44.pos.y < -20.0) {
                    func_801400C4(i);
                }
            }
            if (item->unk20 & 3) {
                func_8012EAC4(item->unk44.unk18, item->unk98, &v);
                v.y = item->unkA0;
                func_8012EE14(&item->unk44.pos, &v, &item->unk44.pos);
                item->unk98 += item->unk9C;
                if (item->unk98 <= 1.0) {
                    item->unk98 = 1.0f;
                }
                item->unkA0 += item->unkA4;
                if (item->unkA0 <= 1.0) {
                    item->unkA0 = 1.0f;
                }
            }
        }
        func_80142190(i);
    }
}
