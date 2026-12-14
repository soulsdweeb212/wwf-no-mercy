#include "common.h"

typedef struct Man {
    char pad0[0x18];
    s32 unk18;
    char pad1C[8];
    s32 unk24;
} Man;
typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
} Task;
extern u8 D_8016B599;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_800EBA84 */
s32 func_800EBA84(Man *, s32, s32, s32);
void func_800EB6D4(Man *, s32);
#endif
void func_801166B8(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C00C and func_8012C928 */
void func_8012C00C(Man *, f32);
void func_8012C928(Man *, f32, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
s32 func_8012F660(Task *, s32);

void func_80136094(Task *arg0) {
    Man *man = SLOT_PTR(Man, arg0->unk2C);
    f32 speed = 4.0f;

    func_8012C00C(man, speed);
    func_8012C928(man, speed, 0, 0xFFFFE);
    switch (man->unk18) {
    case 0:
        func_8012F848(man, 0x329B, 3);
        func_801166B8(3);
        man->unk18++;
        break;
    case 1:
        func_800EBA84(man, man->unk24, 0x155, 0);
        if (func_8012F660(arg0, 0) && (D_8016B599 & 0x40)) {
            func_800EB6D4(man, 0xA8);
            man->unk18 = 2;
        }
        break;
    case 2:
        func_8012F848(man, 0x329D, 3);
        func_8012F660(arg0, 0);
        break;
    }
}
