#include "common.h"

typedef struct Man {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x5C];
    s32 unk78;
    char pad7C[0x26];
    s16 unkA2;
    char padA4[2];
    s16 unkA6;
    char padA8[0xC];
    s16 unkB4;
    char padB6[0x2E];
    s8 unkE4;
    char padE5[0xB];
    u8 unkF0;
} Man;
typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(void *, s32);
#endif
void func_800EB77C(void *, s32, void *, s32);
s32 func_8011241C(void *, s32, s32);
s32 func_8012F660(void *, u16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012FFF0 */
void func_8012FFF0(Man *);
#endif

void func_8010E7F4(Task *task) {
    Man *man;

    man = SLOT_PTR(Man, task->unk2C);
    switch (man->unk18) {
    case 0:
        if (man->unkF0 & 6) {
            func_8012F848(man, 0x2F32, 3);
            func_800EB77C(SLOT_PTR(Man, task->unk2C), 0x3E, SLOT_PTR(Man, task->unk30), 0x3F);
            SLOT_PTR(Man, task->unk2C)->unk18 = 1;
            SLOT_PTR(Man, task->unk30)->unk18 = 2;
            return;
        }
        func_8012F848(man, SLOT_PTR(Man, task->unk30)->unkA6 + 1, 3);
        SLOT_PTR(Man, task->unk2C)->unk78 = SLOT_PTR(Man, task->unk30)->unk78;
        SLOT_PTR(Man, task->unk2C)->unk18++;
        break;
    case 1:
        if (man->unkA2 == man->unk18) {
            func_8012FFF0(man);
            func_800EB6D4(SLOT_PTR(Man, task->unk2C), 0x34);
            return;
        }
        break;
    case 2:
        if (func_8012F660(task, 0x25D) != 0) {
            SLOT_PTR(Man, task->unk2C)->unkB4 = func_8011241C(SLOT_PTR(Man, task->unk2C), 0, 2);
            SLOT_PTR(Man, task->unk2C)->unkE4 = 0;
        }
        break;
    }
}
