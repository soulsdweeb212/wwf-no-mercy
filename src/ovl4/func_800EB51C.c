#include "common.h"

typedef struct Man {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x86];
    s16 unkA2;
    char padA4[0x58];
    s32 unkFC;
    f32 unk100;
    s32 unk104;
    char pad108[4];
    s32 unk10C;
} Man;
typedef struct Task {
    char pad0[0x20];
    u16 unk20;
    char pad22[0xA];
    SLOT_OF(Man) unk2C;
} Task;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(void *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif

void func_800EB51C(Task *task) {
    s32 anim;
    Man *man;

    man = SLOT_PTR(Man, task->unk2C);
    switch (man->unk18) {
    case 0:
        man->unk10C = 0;
        man->unkFC = 0;
        man->unk104 = 0;
        man->unk100 = 90.0f;
        anim = 0x30CB;
        if (task->unk20 & 0x800) {
            anim = 0x30D0;
        }
        if (task->unk20 & 0x100) {
            anim = 0x30D5;
        }
        if (task->unk20 & 0x400) {
            anim = 0x30DA;
        }
        if (task->unk20 & 0x200) {
            anim = 0x30DA;
        }
        func_8012F848(man, anim, 0);
        man->unk18++;
        break;
    case 1:
        if (man->unkA2 <= 0) {
            func_800EB6D4(man, 1);
        }
        break;
    }
}
