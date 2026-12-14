#include "common.h"

typedef struct Man {
    char pad0[0x18];
    s32 unk18;
    char pad1C[8];
    s32 unk24;
    char pad28[0xE4];
    s32 unk10C;
} Man;
typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
} Task;

void func_800EC880(void *, s32);
s32 func_8012069C(Man *, s32, s32);
void func_80121330(void *, s32, u32);
s32 func_8012A400(Man *);
s32 func_8012E0DC(s32);
s32 func_8012E294(s32, s32);
s32 func_8012F660(void *, u16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif

void func_8012B4B0(Task *task) {
    s32 angle;
    s32 hit;
    s32 side;

    if (func_8012A400(SLOT_PTR(Man, task->unk2C)) == 0) {
        switch (SLOT_PTR(Man, task->unk2C)->unk18) {
        case 0:
            angle = func_8012E294(SLOT_PTR(Man, task->unk2C)->unk10C, SLOT_PTR(Man, task->unk2C)->unk24);
            if (func_8012E0DC(angle) >= 0x756 || func_8012E0DC(angle) < 0xAA) {
                side = 2;
            } else {
                side = (u32) ~angle >> 0x1F;
            }
            func_800EC880(SLOT_PTR(void, task->unk2C), side | 0x54);
            func_8012F848(SLOT_PTR(void, task->unk2C), side + 0x32AF, 6);
            SLOT_PTR(Man, task->unk2C)->unk18++;
            return;
        case 1:
            hit = func_8012069C(SLOT_PTR(Man, task->unk2C), 0, 0x19);
            if (hit != -1) {
                SLOT_PTR(Man, task->unk2C)->unk18++;
                func_80121330(SLOT_PTR(void, task->unk2C), hit, 1);
            }
        case 2:
            func_8012F660(task, 0);
            break;
        }
    }
}
