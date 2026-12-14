#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct Looks {
    char pad0[0x38];
    s32 unk38;
} Looks;
typedef struct Wall {
    char pad0[0x18];
    Vec3 unk18;
} Wall;
typedef struct Man {
    s32 unk0;
    char pad4[0x10];
    s32 unk14;
    s32 unk18;
    char pad1C[0x10];
    s32 unk2C;
    char pad30[0x6A];
    u16 unk9A;
    char pad9C[0x6];
    s16 unkA2;
    char padA4[0x46];
    u8 unkEA;
    char padEB[0x1F9];
    SLOT_OF(Looks) unk2E4;
    char pad2E8[0x60];
    SLOT_OF(Wall) unk348;
    char pad34C[0x4];
    SLOT_OF(void) unk350;
    char pad354[0x4];
} Man;                                  /* 0x358 */
typedef struct Task {
    s32 unk0;
    char pad4[0x28];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
    char pad34[0x4];
    SLOT_OF(Man) unk38;
} Task;
extern s32 D_80146C28[];
extern s32 D_80146C30[];
extern s32 D_8014DB60[];
extern s32 D_80162A7C;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_800EC698 */
void func_800EB6D4(Man *, s32);
void func_800EC698(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC990 */
void func_800EC990(Man *, Man *, s32);
#endif
void func_801211F8(Man *, s32);
void func_8012C070(Man *, s32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 and func_8012ED58 */
void func_8012C928(Man *, f32, s32, s32);
s32 func_8012ED58(Vec3 *);
#endif
s32 func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012FFF0 */
void func_8012FFF0(Man *);
#endif
s32 func_80130364(Task *, s32, s32);
s32 func_80130878(Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80134420 */
void func_80134420(Man *, Man *, s32);
#endif
s32 func_801356A4(Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801399B0 */
void func_801399B0(Man *, Man *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80139E74 */
void func_80139E74(Man *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80139F10 */
s32 func_80139F10(Man *, Man *);
#endif
void func_8013A63C(Man *, s32);

/* state 72 */
void func_8013B0B4(Task *arg0) {
    Man *man = SLOT_PTR(Man, arg0->unk2C);
    s32 anim;

    switch (man->unk18) {
    case 0:
        man->unkEA = 0;
        if (SLOT_PTR(Looks, man->unk2E4)->unk38 & 0x1000) {
            anim = 0x2F47;
        } else {
            anim = func_80130364(arg0, 0, 0);
        }
        func_8012F848(man, anim, 2);
        func_80134420(man, NULL, 0);
        man->unk18++;
    case 1:
        if (func_801356A4(man, 0)) {
            if (SLOT_PTR(Looks, man->unk2E4)->unk38 & 0x1000) {
                man->unk18++;
            } else {
                func_8012F848(man, 0x2F48, 2);
                man->unk9A = func_8012ED58(&SLOT_PTR(Wall, man->unk348)->unk18);
                if (man->unk9A & 0x300) {
                    man->unk350 = PTR_SLOT(D_80146C28);
                }
                if (man->unk9A & 0xC00) {
                    man->unk350 = PTR_SLOT(D_80146C30);
                }
                man->unk18 = 5;
            }
        }
        break;
    case 2:
        if (man->unkA2 <= 0) {
            func_800EC698(man, arg0->unk0, 0x10C);
            func_8012F848(man, func_80130878(man, 0), 1);
            man->unk18++;
        }
        break;
    case 3:
        if (func_80139F10(man, SLOT_PTR(void, arg0->unk30))) {
            if (man->unkEA & 8) {
                func_800EC990(man, SLOT_PTR(void, arg0->unk30), 0);
            }
            man->unk18++;
        }
    case 4:
        if (!(man->unkEA & 8)) {
            D_80162A7C &= ~D_8014DB60[arg0->unk0];
        }
        func_8013A63C(man, 0);
        func_801399B0(man, SLOT_PTR(void, arg0->unk30), 1);
        func_801211F8(man, 0x400);
        if (man->unkA2 <= 0) {
            func_8012FFF0(man);
            if (man->unkEA & 8) {
                func_800EB6D4(man, 0x30);
            } else {
                func_80139E74(man);
            }
        }
        break;
    case 5:
        func_8012C070(man, man->unk9A, 4.0f);
        func_8012C928(man, 4.0f, 0, 0xFFFFE);
        func_8012F660(arg0, 0x4B);
        break;
    }
}
