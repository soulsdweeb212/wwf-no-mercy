#include "common.h"

typedef struct {
    u8 pad0[0x18];
    s32 state;
    u8 pad1C[0x86 - 0x1C];
    u16 unk86;
    u8 pad88[0xA2 - 0x88];
    s16 unkA2;
    u8 padA4[0xB6 - 0xA4];
    s16 unkB6;
    s16 unkB8;
    u8 padBA[0xF0 - 0xBA];
    u8 unkF0;
} Man;

typedef struct {
    u8 pad0[0x2C];
    SLOT_OF(Man) man;
    SLOT_OF(Man) other;
} Task;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(Man *, s32);
#endif
void func_800EC880(Man *, s32);
void func_800EC8EC(Man *, Man *);
void func_80110D7C(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80112074 and func_8012F848 */
void func_80112074(Man *, Man *);
void func_8012F848(Man *, s32, s32);
#endif
void func_80141880(Man *, s32);

void func_800E7658(Task *arg0) {
    switch (SLOT_PTR(Man, arg0->man)->state) {
    case 0:
        func_80141880(SLOT_PTR(Man, arg0->man), 0);
        func_8012F848(SLOT_PTR(Man, arg0->man), 0x2ECA, 2);
        SLOT_PTR(Man, arg0->man)->unk86 |= 0x1A0;
        func_800EC880(SLOT_PTR(Man, arg0->man), 0x1F);
        func_800EC8EC(SLOT_PTR(Man, arg0->man), SLOT_PTR(Man, arg0->man));
        func_80112074(SLOT_PTR(Man, arg0->other), SLOT_PTR(Man, arg0->man));
        SLOT_PTR(Man, arg0->man)->state++;
        /* fallthrough */
    case 1:
        func_80110D7C(arg0, 1);
        if (SLOT_PTR(Man, arg0->man)->unkA2 <= 0) {
            SLOT_PTR(Man, arg0->man)->unk86 &= ~0x100;
            if (SLOT_PTR(Man, arg0->man)->unkB8 <= 0) {
                SLOT_PTR(Man, arg0->man)->unkB6 = 0;
            } else {
                SLOT_PTR(Man, arg0->man)->unk86 &= ~0x80;
            }
            SLOT_PTR(Man, arg0->man)->unkB8++;
            func_800EB6D4(SLOT_PTR(Man, arg0->man), 3);
            SLOT_PTR(Man, arg0->man)->state = 2;
            SLOT_PTR(Man, arg0->man)->unkF0 &= ~2;
        }
        break;
    }
}
