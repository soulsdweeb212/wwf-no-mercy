#include "common.h"

typedef struct Looks {
    char pad0[0x34];
    s32 unk34;
} Looks;
typedef struct Man {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x96];
    u16 unkB2;
    char padB4[0x230];
    Looks *unk2E4;
} Man;
typedef struct Task {
    char pad0[0x2C];
    Man *unk2C;
} Task;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 */
s32 func_8012C928(void *, f32, u16, s32);
#endif
s32 func_8012F660(void *, s32, void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif

void func_800EA3CC(Task *task) {
    s32 anim;
    Man *man;

    func_8012C928(task->unk2C, 2.0f, 0, 2);
    man = task->unk2C;
    switch (man->unk18) {
    case 0:
        anim = 0x2E66;
        if (man->unk2E4->unk34 & 1) {
            anim = 0x2E65;
        }
        func_8012F848(man, anim, 3);
        task->unk2C->unkB2 = 0;
        task->unk2C->unk18++;
        break;
    case 1:
        man->unkB2++;
        func_8012F660(task, 0, man);
        break;
    }
}
