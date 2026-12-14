#include "common.h"

typedef struct Man {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x64];
    u16 unk80;
    char pad82[0x1A];
    u16 unk9C;
    char pad9E[4];
    s16 unkA2;
    char padA4[2];
    s16 unkA6;
} Man;
typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_8012CA7C */
void func_800EB6D4(void *, s32);
u16 func_8012CA7C(void *, void *, s32 *, u16);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012FFF0 */
void func_8012FFF0(Man *);
#endif
void func_8013026C(void *);

void func_80111DA8(Task *task) {
    switch (SLOT_PTR(Man, task->unk2C)->unk18) {
    case 0:
        func_8013026C(SLOT_PTR(Man, task->unk2C));
        SLOT_PTR(Man, task->unk2C)->unk18++;
    case 1:
        SLOT_PTR(Man, task->unk2C)->unk80 |= 9;
        if (SLOT_PTR(Man, task->unk30)->unk9C & 1) {
            func_8012F848(SLOT_PTR(Man, task->unk2C), SLOT_PTR(Man, task->unk30)->unkA6 + 1, 6);
            SLOT_PTR(Man, task->unk2C)->unk18++;
            return;
        }
        break;
    case 2:
        SLOT_PTR(Man, task->unk2C)->unk80 |= 1;
        func_8012CA7C(SLOT_PTR(Man, task->unk2C), SLOT_PTR(Man, task->unk30), 0, 0);
        if (SLOT_PTR(Man, task->unk2C)->unkA2 < 3) {
            func_8012FFF0(SLOT_PTR(Man, task->unk2C));
            func_800EB6D4(SLOT_PTR(Man, task->unk2C), 0x31);
            SLOT_PTR(Man, task->unk2C)->unk18 = 1;
        }
        break;
    }
}
