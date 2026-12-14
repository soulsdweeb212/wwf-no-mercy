#include "common.h"

typedef struct O {
    u8 pad0[0x18];
    s32 state;
    u8 pad1c[0x10];
    SLOT_OF(struct O) p2C;
    u8 pad30[0x52];
    u16 f82;
    s16 f84;
    u8 pad86[0x18];
    s16 f9E;
    u8 padA0[0x49];
    u8 fE9;
    u8 padEA[9];
    u8 fF3;
} O;
void func_8001A6AC(s16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB5E0 */
void func_800EB5E0(O *, s32);
#endif
void func_80120560(O *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F83C and func_8012F848 */
void func_8012F83C(O *);
void func_8012F848(O *, s32, s32);
#endif
s32 func_80130364(O *, s32, s32);
extern u8 D_8016B598;

void func_800E5DA0(O *arg0) {
    s32 s = SLOT_PTR(struct O, arg0->p2C)->state;
    switch (s) {
    case 0:
        func_8012F83C(SLOT_PTR(void, arg0->p2C));
        func_8012F848(SLOT_PTR(struct O, arg0->p2C), (SLOT_PTR(struct O, arg0->p2C)->f82 & 2) ? 0x2DE1 : func_80130364(arg0, 7, 0), 0);
        if (SLOT_PTR(struct O, arg0->p2C)->fF3 & 2) {
            func_8001A6AC(SLOT_PTR(struct O, arg0->p2C)->f9E);
        }
        SLOT_PTR(struct O, arg0->p2C)->state++;
        break;
    case 1:
        if (D_8016B598 & 1) {
            func_80120560(SLOT_PTR(struct O, arg0->p2C));
            if (SLOT_PTR(struct O, arg0->p2C)->fE9 & 4) {
                func_8012F848(SLOT_PTR(struct O, arg0->p2C), 0x329F, 2);
                func_800EB5E0(SLOT_PTR(struct O, arg0->p2C), 0x1B);
                SLOT_PTR(struct O, arg0->p2C)->f84 = 4;
                SLOT_PTR(struct O, arg0->p2C)->state = s;
            } else {
                func_800EB5E0(SLOT_PTR(struct O, arg0->p2C), 1);
            }
        }
        break;
    }
}
