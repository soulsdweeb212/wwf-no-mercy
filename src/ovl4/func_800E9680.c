#include "common.h"

typedef struct Move {
    char pad0[0x20];
    s32 unk20;
} Move;
typedef struct Man {
    char pad0[0x8C];
    u16 unk8C;
    char pad8E[0x14];
    s16 unkA2;
    char padA4[0x26C];
    SLOT_OF(Move) unk310;
} Man;
typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800ED5AC, func_800EE1E4 and func_8012CA7C */
s32 func_800ED5AC();
void func_800EE1E4(void *);
u16 func_8012CA7C(void *, void *, s32 *, u16);
#endif
s32 func_8012F660(void *, u16);
s32 func_8014291C(void *, void *, s32);
void func_80142AE4(void *, void *);

void func_800E9680(Task *task) {
#ifdef TARGET_PC
    /* PC: the N64 call passes no argument: task is still in a0, where the callee reads it. The PC passes it. */
    if (func_800ED5AC((struct C *)task) == 0) {
#else
    if (func_800ED5AC() == 0) {
#endif
        func_8012CA7C(SLOT_PTR(Man, task->unk2C), SLOT_PTR(Man, task->unk30), 0, 0);
        if (SLOT_PTR(Man, task->unk2C)->unkA2 == 1 && (SLOT_PTR(Move, SLOT_PTR(Man, task->unk2C)->unk310)->unk20 & 0x80000)) {
            SLOT_PTR(Man, task->unk30)->unk8C |= 0x400;
        }
        func_8014291C(SLOT_PTR(Man, task->unk2C), SLOT_PTR(Man, task->unk30), 0);
        func_80142AE4(SLOT_PTR(Man, task->unk2C), SLOT_PTR(Man, task->unk30));
        func_800EE1E4(SLOT_PTR(void, task->unk2C));
        func_8012F660(task, 0x2480);
    }
}
