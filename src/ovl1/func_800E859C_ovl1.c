#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} Unk800F880C;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E75E0_ovl1 (it returns a u16) */
s32 func_800E75E0_ovl1(s32, s32);
#endif
extern u16 *D_800F8804;
extern Unk800F880C *D_800F880C;

Unk800F880C *func_800E859C_ovl1(s32 arg0, s32 arg1) {
    s32 v;

    if (arg0 >= 0) {
        v = func_800E75E0_ovl1(arg0, arg1);
        if (arg0 < 0x2C) {
            v += (arg0 >= 0x27);
        }
    } else {
        v = D_800F8804[arg1];
    }
    return &D_800F880C[v];
}
