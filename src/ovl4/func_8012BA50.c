#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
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
    s32 unk0;
    char pad4[0x10];
    s32 unk14;
    s32 unk18;
    char pad1C[0x20];
    s32 unk3C;
    s32 unk40;
    char pad44[0x3E];
    u16 unk82;
    char pad84[0x10];
    u16 unk94;
    char pad96[8];
    s16 unk9E;
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
    char padA6[8];
    s16 unkAE;
    char padB0[0x20];
    s16 unkD0;
    s16 unkD2;
    char padD4[0x28];
    Vec3 unkFC;
    char pad108[0x1E4];
    u8 unk2EC;
    char pad2ED[0x6B];
} Man;                                   /* 0x358 */
typedef struct Task {
    s32 unk0;
    char pad4[0x1C];
    u16 unk20;
    u16 unk22;
    char pad24[8];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

extern Item D_8016AE10[];
extern Man D_80159990[4];
void func_800E1520(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB5E0 */
void func_800EB5E0(Man *, s32);
#endif
void func_800EB948(Man *, s32);
s32 func_8012A400(Man *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ED0C */
f32 func_8012ED0C(f32, f32);
#endif
s32 func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
s32 func_80140694(Man *, s32);
void func_80141880(Man *, s32);
void func_80141D70(s32, s32, Vec3 *);

void func_8012BA50(Task *arg0) {
    Man *man = SLOT_PTR(Man, arg0->unk2C);
    s32 i;

    if (func_8012A400(man)) {
        return;
    }
    switch (man->unk18) {
    case 0:
        for (i = 0; i < 4; i++) {
            if (D_80159990[i].unkA0 != -1 && i != arg0->unk0 && D_80159990[i].unk14 == 0xB8) {
                func_800EB5E0(man, 0xB1);
                return;
            }
        }
        man->unk18++;
        /* fallthrough */
    case 1:
        func_8012F848(man, 0x32C5, 6);
        if (man->unkA2 < 2) {
            man->unkD0 = 0;
            man->unkD2 = 40 - man->unkAE / 5;
            func_800EB948(man, func_8012ED0C(D_8016AE10[man->unk3C].unk44.x, D_8016AE10[man->unk3C].unk44.z) < 30.0 ? 3 : 2);
        }
        break;
    case 2:
        func_8012F848(man, 0x32C9, 6);
        func_8012F660(arg0, 0);
        break;
    case 3:
        func_8012F848(man, 0x32C6, 0);
        if (D_8016AE10[man->unk3C].unk20 & 0x4000) {
            break;
        }
        if (man->unk94 & 0x801) {
            func_800EB948(man, 2);
            break;
        }
        if (man->unkD2 < 0) {
            func_800EB948(man, 4);
            break;
        }
        if (arg0->unk22 & 0xC030) {
            man->unkD2--;
        }
        if (arg0->unk20 & 0x400) {
            if (++man->unkD0 >= 16) {
                func_800EB948(man, 2);
            }
        } else {
            man->unkD0 = 0;
        }
        break;
    case 4:
        func_8012F848(man, 0x32C7, 6);
        if (D_8016AE10[man->unk3C].unk20 & 0x4000) {
            break;
        }
        for (i = 0; i < 4; i++) {
            if (D_80159990[i].unkA0 != -1 && (D_80159990[i].unk94 & 0x801)) {
                func_800EB948(man, 2);
                return;
            }
        }
        if (man->unkA2 < 2) {
            SLOT_PTR(Man, arg0->unk30)->unk94 |= 0x800;
            SLOT_PTR(Man, arg0->unk30)->unk0 = man->unk9E;
            man->unk82 &= 0xFFE7;
            D_8016AE10[man->unk3C].unk14[man->unk40] = -1;
            func_80141D70(man->unk3C, 1, NULL);
            man->unk3C = 3;
            func_80140694(man, 8);
            func_800EB948(man, 5);
        }
        break;
    case 5:
        func_8012F848(man, 0x32C8, 0);
        if (man->unkA4 == man->unk2EC - 2) {
            func_800E1520();
        }
        if (func_8012F660(arg0, 0)) {
            func_80141880(man, 1);
            if (man->unk82 & 1) {
                man->unkFC.y = 90.0f;
            } else {
                man->unkFC.y = 0.0f;
            }
        }
        break;
    }
}
