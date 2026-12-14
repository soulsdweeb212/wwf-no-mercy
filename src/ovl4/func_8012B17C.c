#include "common.h"

typedef struct Man {
    char pad0[0x82];
    u16 unk82;
} Man;
typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
} Task;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 */
s32 func_8012C928(void *, f32, u16, s32);
#endif
s32 func_8012F660(void *, u16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif

void func_8012B17C(Task *task) {
    s32 anim;
    s32 kind;
    Man *man;

    man = SLOT_PTR(Man, task->unk2C);
    kind = 2;
    if (man->unk82 & 2) {
        anim = 0x32B7;
    } else {
        anim = 0x32B6;
        kind = 3;
    }
    func_8012F848(man, anim, kind);
    func_8012C928(SLOT_PTR(void, task->unk2C), 4.0f, 0, 0xFFFFE);
    func_8012F660(task, 0);
}
