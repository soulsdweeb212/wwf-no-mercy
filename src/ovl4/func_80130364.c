#include "common.h"

typedef struct Looks {
    char pad0[0x34];
    s32 unk34;
} Looks;
typedef struct Man {
    char pad0[0x82];
    u16 unk82;
    u16 unk84;
    u16 unk86;
    u16 unk88;
    u16 unk8A;
    char pad8C[0x5B];
    s8 unkE7;
    char padE8[0x7];
    u8 unkEF;
    char padF0[0x1F4];
    SLOT_OF(Looks) unk2E4;
} Man;

typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

extern s16 D_8014DB30[8];
extern s16 D_8014DB40[8];
extern s16 D_8014DB50[8];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013061C */
s32 func_8013061C(Man *);
#endif
f32 func_8011CC80(Man *, s32);
s32 func_80130690(Man *, Man *, s32);
s32 func_801307B8(Man *, Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80142E24 */
s32 func_80142E24(Man *);
#endif

s32 func_80130364(Task *task, s32 kind, s32 angle) {
    s32 n;

#ifdef TARGET_PC /* on PC, 0 for the a1 that the N64 leaves unset: no result of func_8013061C depends on it */
    n = func_8013061C((u8 *)SLOT_PTR(Man, task->unk2C), 0);
#else
    n = func_8013061C(task->unk2C);
#endif
    switch (kind) {
    case 0:
        return func_80130690(SLOT_PTR(Man, task->unk2C), SLOT_PTR(Man, task->unk30), angle);
    case 1:
    case 7:
        return func_801307B8(SLOT_PTR(Man, task->unk2C), SLOT_PTR(Man, task->unk30), kind);
    case 2:
        if (func_8011CC80(SLOT_PTR(Man, task->unk2C), SLOT_PTR(Man, task->unk2C)->unkE7) < 15.0) {
            return SLOT_PTR(Man, task->unk2C)->unkE7 + 0x2E59;
        }
        return D_8014DB40[n];
    case 3:
        if (func_8011CC80(SLOT_PTR(Man, task->unk2C), SLOT_PTR(Man, task->unk2C)->unkE7) < 15.0) {
            return SLOT_PTR(Man, task->unk2C)->unkE7 + 0x2E60;
        }
        return D_8014DB50[n];
    case 4:
        if (SLOT_PTR(Man, task->unk2C)->unk82 & 2) {
            if (SLOT_PTR(Man, task->unk2C)->unk8A & 4) {
                return 0x2E3D;
            }
            return 0x2E3E;
        }
        if (SLOT_PTR(Man, task->unk2C)->unkEF & 1) {
            return func_80142E24(SLOT_PTR(void, task->unk2C)) * 3 + 0x30BE;
        }
        if (SLOT_PTR(Looks, SLOT_PTR(Man, task->unk2C)->unk2E4)->unk34 & 0x200) {
            return 0x2E3C;
        }
        return 0x2E3B;
    case 5:
        if (SLOT_PTR(Man, task->unk2C)->unk82 & 2) {
            if (SLOT_PTR(Man, task->unk2C)->unk8A & 4) {
                return 0x2E43;
            }
            return 0x2E44;
        }
        if (SLOT_PTR(Man, task->unk2C)->unkEF & 1) {
            return func_80142E24(SLOT_PTR(void, task->unk2C)) * 3 + 0x30BF;
        }
        if ((SLOT_PTR(Looks, SLOT_PTR(Man, task->unk2C)->unk2E4)->unk34 & 0x200) && (SLOT_PTR(Man, task->unk2C)->unk86 & 0x20)) {
            return 0x2E3F;
        }
        return D_8014DB30[n];
    case 6:
        if (SLOT_PTR(Man, task->unk2C)->unk82 & 2) {
            return (SLOT_PTR(Man, task->unk2C)->unk8A & 4) ? 0x2E48 : 0x2E49;
        }
        if (SLOT_PTR(Man, task->unk2C)->unkEF & 1) {
            return func_80142E24(SLOT_PTR(void, task->unk2C)) * 3 + 0x30C0;
        }
        if (SLOT_PTR(Looks, SLOT_PTR(Man, task->unk2C)->unk2E4)->unk34 & 0x200) {
            return 0x2E47;
        }
        if (SLOT_PTR(Looks, SLOT_PTR(Man, task->unk2C)->unk2E4)->unk34 & 0x400) {
            return 0x2E45;
        }
        return 0x2E46;
    }
    return 0;
}
