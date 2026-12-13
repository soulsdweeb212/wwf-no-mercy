#include "common.h"

typedef struct Man {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x64];
    u16 unk80;
    char pad82[6];
    u16 unk88;
    char pad8A[0x5F];
    u8 unkE9;
} Man;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB5E0 */
void func_800EB5E0(void *, s32);
#endif

void func_801384E4(Man *man, Man *other, s32 arg2) {
    s32 state;
    s32 state2;

    state = 0x93;
    if (man->unkE9 & 0x10) {
        state = 0x94;
    }
    func_800EB5E0(man, state);
    state2 = 0x94;
    man->unk80 |= 1;
    if (man->unkE9 & 0x10) {
        state2 = 0x93;
    }
    func_800EB5E0(other, state2);
    other->unk80 |= 1;
    other->unk88 |= 2;
    if (arg2 != 0) {
        man->unk18 = 2;
        other->unk18 = 2;
    }
}
