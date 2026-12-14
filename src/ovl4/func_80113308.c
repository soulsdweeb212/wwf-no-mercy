#include "common.h"

typedef struct {
    char pad0[0x18];
    s32 state;
    char pad1C[0x64];
    u16 unk80;
    char pad82[0x1A];
    u16 unk9C;
    char pad9E[4];
    s16 unkA2;
    char padA4[2];
    s16 unkA6;
} Man;
typedef struct {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

void func_800EB77C(Man *, s32, Man *, s32);
void func_800EB948(Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EE1E4 */
void func_800EE1E4(Man *);
#endif
s32 func_8012C974(Man *, Man *, s32, f32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 and func_8012FFF0 */
void func_8012F848(Man *, s32, s32);
void func_8012FFF0(Man *);
#endif
s32 func_80130180(Man *);
void func_8013026C(Man *);

void func_80113308(Task *arg0) {
    s32 n;

    SLOT_PTR(Man, arg0->unk2C)->unk80 |= 9;
    switch (SLOT_PTR(Man, arg0->unk2C)->state) {
    case 0:
        func_8013026C(SLOT_PTR(Man, arg0->unk2C));
        SLOT_PTR(Man, arg0->unk2C)->state++;
    case 1:
        if (SLOT_PTR(Man, arg0->unk2C)->unk9C & 2) {
            func_800EB948(SLOT_PTR(Man, arg0->unk2C), 3);
        } else if (SLOT_PTR(Man, arg0->unk2C)->unk9C & 1) {
            func_8012F848(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30)->unkA6 + 1, 6);
            SLOT_PTR(Man, arg0->unk2C)->state++;
        }
        break;
    case 2:
        if (SLOT_PTR(Man, arg0->unk2C)->unkA2 <= 0) {
            func_80130180(SLOT_PTR(Man, arg0->unk2C));
            func_8012FFF0(SLOT_PTR(Man, arg0->unk2C));
            func_800EB948(SLOT_PTR(Man, arg0->unk2C), -1);
        }
        break;
    case 3:
        if (SLOT_PTR(Man, arg0->unk2C)->unk9C & 2) {
            n = 6;
            if (SLOT_PTR(Man, arg0->unk2C)->unk9C & 1) {
                n = 1;
            }
            func_8012F848(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30)->unkA6 + 1, n);
            SLOT_PTR(Man, arg0->unk2C)->state++;
        }
        break;
    case 4:
        func_8012C974(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), 0, 4.0f, 0xFFFFE);
        func_800EE1E4(SLOT_PTR(void, arg0->unk2C));
        if (SLOT_PTR(Man, arg0->unk2C)->unk9C & 4) {
            func_800EB77C(SLOT_PTR(Man, arg0->unk30), 0x44, SLOT_PTR(Man, arg0->unk2C), 0x45);
        }
        break;
    }
}
