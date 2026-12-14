#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { s16 x, y, z; } Vec3s;
typedef struct Wall {
    Vec3s v[4];
    Vec3 unk18;                          /* normal */
    s16 unk24;
    u16 unk26;
    u16 unk28;
    s16 pad2A;
    SLOT_OF(struct Wall) unk2C;
} Wall;                                  /* 0x30 */
typedef struct Item {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14[2];                        /* men on it, by side */
    s32 unk1C;
    u16 unk20;
    char pad22[0x22];
    Vec3 unk44;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    char pad60[0x54];
} Item;                                  /* 0xB4 */
typedef struct Man {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x10];
    s32 unk2C;
    char pad30[0xC];
    s32 unk3C;
    s32 unk40;
    char pad44[4];
    s32 unk48;
    char pad4C[0x34];
    u16 unk80;
    u16 unk82;
    char pad84[0x1A];
    s16 unk9E;
    char padA0[0x5C];
    Vec3 unkFC;
    char pad108[0x250];
} Man;                                   /* 0x358 */
typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
} Task;

extern Item D_8016AE10[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_800EBA84 */
void func_800EB6D4(Man *, s32);
s32 func_800EBA84(Man *, s32, s32, s32);
#endif
s32 func_8012A400(Man *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928, func_8012E13C, func_8012ECA0 and func_8012ED34 */
void func_8012C928(Man *, f32, s32, s32);
s32 func_8012E13C(s32, s32);
void func_8012ECA0(Vec3 *, Vec3 *, Vec3 *);
s32 func_8012ED34(f32, f32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EE14 */
Vec3 *func_8012EE14(Vec3 *, Vec3 *, Vec3 *);
#endif
void func_8012EE4C(Vec3 *, f32, Vec3 *);
s32 func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
s32 func_80130364(Task *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80132374 */
s32 func_80132374(Task *, Vec3 *, s32);
#endif
void func_80143B94(s32, Wall *);

void func_8012A888(Task *arg0) {
    Man *man = SLOT_PTR(Man, arg0->unk2C);
    Vec3 v;
    Vec3 target;
    Vec3 old;
    Wall walls[2];
    Wall *wall;
    s32 done;

    switch (man->unk18) {
    case 0:
        func_8012F848(man, func_80130364(arg0, 0, 0), 3);
        D_8016AE10[man->unk3C].unk14[man->unk40] = man->unk9E;
        man->unk48 = 0;
        func_80143B94(man->unk3C, walls);
        wall = &walls[man->unk40];
        func_8012EE4C(&wall->unk18, 80.0f, &v);
        func_8012EE14(&D_8016AE10[man->unk3C].unk44, &v, &target);
        target.y = man->unkFC.y;
        func_80132374(arg0, &target, 0);
        man->unk2C = func_8012E13C(func_8012ED34(wall->unk18.x, wall->unk18.z), 0x800);
        man->unk18++;
        /* fallthrough */
    case 1:
        man->unk80 |= 1;
        done = func_80132374(arg0, NULL, 1);
        done += func_800EBA84(man, man->unk2C, 0xE3, 0);
        if (done == 2) {
            if (D_8016AE10[man->unk3C].unk20 & 0x4000) {
                D_8016AE10[man->unk3C].unk14[man->unk40] = -1;
                func_800EB6D4(man, 1);
                break;
            }
            func_8012F848(man, 0x32A7, 2);
            man->unk18++;
        }
        old = man->unkFC;
        func_8012C928(SLOT_PTR(void, arg0->unk2C), 8.0f, 0, 2);
        func_8012ECA0(&old, &man->unkFC, &v);
        func_8012EE14(&D_8016AE10[man->unk3C].unk44, &v, &D_8016AE10[man->unk3C].unk44);
        break;
    case 2:
        man->unk82 |= 8;
        old = man->unkFC;
        func_8012C928(SLOT_PTR(void, arg0->unk2C), 8.0f, 0, 2);
        func_8012ECA0(&old, &man->unkFC, &v);
        func_8012EE14(&D_8016AE10[man->unk3C].unk44, &v, &D_8016AE10[man->unk3C].unk44);
        if (!func_8012A400(SLOT_PTR(Man, arg0->unk2C)) && func_8012F660(arg0, 0)) {
            man->unk48++;
        }
        break;
    }
}
