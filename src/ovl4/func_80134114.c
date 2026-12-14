#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Man {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x5C];
    s32 unk78;
    char pad7C[0x4];
    u16 unk80;
    u16 unk82;
    u16 unk84;
    u16 unk86;
    u16 unk88;
    u16 unk8A;
    char pad8C[0x10];
    u16 unk9C;
    char pad9E[0x4];
    s16 unkA2;
    char padA4[0x2];
    s16 unkA6;
    char padA8[0x41];
    u8 unkE9;
    char padEA[0x4];
    u8 unkEE;
    char padEF[0x1D];
    s32 unk10C;
    char pad110[0x1F8];
    s16 unk308;
} Man;

typedef struct Task {
    s32 unk0;
    char pad4[0x1C];
    u16 unk20;
    char pad22[0xA];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(Man *, s32);
#endif
void func_800EB77C(Man *, s32, Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC698 */
void func_800EC698(Man *, s32, s32);
#endif
s32 func_800ED6E8(Man *);
s32 func_801128C8(Man *, Man *, s32);
s32 func_8011CD3C(Man *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012CA7C */
void func_8012CA7C(Man *, Man *, s32, s32);
#endif
s32 func_8012E040(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012FFF0 */
void func_8012FFF0(Man *);
#endif
void func_8013026C(Man *);
s32 func_80130878(Man *, s32);

void func_80134114(Task *task) {
    Man *man;
    Man *other;

    man = SLOT_PTR(Man, task->unk2C);
    other = SLOT_PTR(Man, task->unk30);
    switch (man->unk18) {
    case 0:
        func_8013026C(man);
        man->unk18++;
    case 1:
        man->unk80 |= 1;
        if (other->unk9C & 1) {
            func_8012F848(man, other->unkA6 + 1, 6);
            if (((man->unkEE & 4) || !(other->unkEE & 4)) && !(man->unkE9 & 1) && func_8011CD3C(man) < 0x81 && func_801128C8(man, NULL, 0xB)) {
                other->unk9C |= 2;
            }
            if (other->unk9C & 8) {
                man->unk18 = 3;
            } else {
                man->unk18++;
            }
        }
        break;
    case 2:
        func_8012CA7C(man, other, 0, 0);
        if (man->unkA2 <= 0) {
            func_8012F848(man, other->unkA6 + 1, 0);
            if (other->unk9C & 4) {
                man->unk18 = 6;
            } else {
                man->unk18++;
            }
        }
        break;
    case 3:
        func_8012CA7C(man, other, 0, 0);
        if (man->unkA2 <= 0) {
            func_8012F848(man, other->unkA6 + 1, 0);
            if (other->unk9C & 0x10) {
                func_800EC698(man, task->unk0, func_8012E040(0x2EE) ? 0x54 : 0x55);
            }
            man->unk18++;
        }
        break;
    case 4:
        func_8012CA7C(man, other, 0, 0);
        if (man->unkA2 <= 0) {
            func_8012FFF0(man);
            if (other->unk9C & 0x10) {
                func_8012F848(man, 0x2E86, 1);
                man->unk10C = other->unk10C;
                man->unk18++;
            } else if (other->unk9C & 2) {
                func_800EB6D4(man, 0x30);
            } else {
                func_800ED6E8(man);
            }
        }
        break;
    case 5:
        func_8012F848(man, func_80130878(man, 0), 1);
        func_800EB77C(man, 0x5F, other, 0x60);
        man->unk78 = 0x880;
        if (man->unk308 == 0x55) {
            man->unk78 = 0x884;
        }
        other->unk78 = man->unk78;
        break;
    case 6:
        func_8012CA7C(man, other, 0, 0);
        if (man->unkA2 <= 0) {
            func_8012FFF0(man);
            func_800EB6D4(man, 0x31);
            man->unk18 = 1;
        }
        break;
    }
}
