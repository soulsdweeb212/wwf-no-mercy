#include "common.h"

typedef struct Man {
    char pad0[0x24];
    s32 unk24;
    char pad28[0x60 - 0x28];
    s32 unk60;
    char pad64[0x82 - 0x64];
    u16 unk82;
    char pad84[0x8A - 0x84];
    u16 unk8A;
    char pad8C[0x10C - 0x8C];
    s32 unk10C;
} Man;
typedef struct Task {
    char pad0[0x20];
    u16 unk20;
    char pad22[0x2C - 0x22];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;
extern u16 D_8014D218[];
extern u16 D_8014D220[];
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(Man *, s32);
#endif

void func_8013E6C0(Task *arg0) {
    if (arg0->unk20 & D_8014D220[SLOT_PTR(Man, arg0->unk2C)->unk60]) {
        func_800EB6D4(SLOT_PTR(void, arg0->unk2C), 0x1F);
        return;
    }
    if (arg0->unk20 & D_8014D218[SLOT_PTR(Man, arg0->unk2C)->unk60]) {
        func_800EB6D4(SLOT_PTR(void, arg0->unk2C), 0x20);
        return;
    }
    if (SLOT_PTR(Man, arg0->unk30)->unk82 & 1) {
        func_800EB6D4(SLOT_PTR(void, arg0->unk2C), 0x1F);
        return;
    }
    if (SLOT_PTR(Man, arg0->unk30)->unk82 & 0x3C4) {
        func_800EB6D4(SLOT_PTR(void, arg0->unk2C), 0x20);
        return;
    }
    if (SLOT_PTR(Man, arg0->unk30)->unk82 & 2) {
        SLOT_PTR(Man, arg0->unk2C)->unk8A &= ~4;
        if (func_8012E294(SLOT_PTR(Man, arg0->unk2C)->unk10C, SLOT_PTR(Man, arg0->unk2C)->unk24) <= 0) {
            SLOT_PTR(Man, arg0->unk2C)->unk8A |= 4;
        }
        func_800EB6D4(SLOT_PTR(void, arg0->unk2C), 0x21);
    }
}
