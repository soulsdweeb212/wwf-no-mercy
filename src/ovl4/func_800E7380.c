#include "common.h"

typedef struct O {
    u8 pad0[0x18];
    s32 state;
    u8 pad1c[0x10];
    SLOT_OF(struct O) p2C;
    SLOT_OF(struct O) p30;
    u8 pad34[0x4C];
    u16 f80;
    u8 pad82[8];
    u16 f8A;
    u16 f8C;
    u8 pad8E[0x10];
    s16 f9E;
} O;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC698 and func_80130878 */
s32 func_80130878(O *, s32);
void func_800EC698(O *, s16, s32);
#endif
void func_800EC8EC(O *, O *);
void func_800EDA98(O *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011CF9C */
void func_8011CF9C(O *, O *, O *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011D100 */
void func_8011D100(O *, s32);
#endif
s32 func_8012F660(O *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 and func_80134420 */
void func_8012F848(O *, s32, s32);
void func_80134420(O *, s32, s32);
#endif
void func_801356A4(O *, s32);

void func_800E7380(O *arg0) {
    SLOT_PTR(struct O, arg0->p2C)->f80 |= 1;
    switch (SLOT_PTR(struct O, arg0->p2C)->state) {
    case 0:
        SLOT_PTR(struct O, arg0->p2C)->f8C &= 0xFF7F;
        func_800EC698(SLOT_PTR(struct O, arg0->p2C), SLOT_PTR(struct O, arg0->p2C)->f9E, 0xE8);
        SLOT_PTR(struct O, arg0->p2C)->f8A &= 0xFFFE;
        func_8012F848(SLOT_PTR(struct O, arg0->p2C), func_80130878(SLOT_PTR(void, arg0->p2C), 0), 2);
        func_80134420(SLOT_PTR(struct O, arg0->p2C), 0, 0);
        func_8011D100(SLOT_PTR(struct O, arg0->p2C), 5);
        func_800EDA98(arg0);
        SLOT_PTR(struct O, arg0->p2C)->state++;
    case 1:
        func_801356A4(SLOT_PTR(struct O, arg0->p2C), 0);
        if (func_8012F660(arg0, 0)) {
            func_800EC8EC(SLOT_PTR(struct O, arg0->p2C), SLOT_PTR(struct O, arg0->p2C));
            func_8011CF9C(SLOT_PTR(void, arg0->p2C), SLOT_PTR(void, arg0->p30), SLOT_PTR(void, arg0->p2C));
            SLOT_PTR(struct O, arg0->p2C)->f8C |= 0x80;
        }
        break;
    }
}
