#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} Unk800F880C;

s32 func_800E845C_ovl1(s32, s32);
Unk800F880C *func_800E859C_ovl1(s32, s32);
extern u16 *D_800F8804;
extern Unk800F880C *D_800F880C;

s32 func_800E8608_ovl1(s32 arg0, s32 arg1) {
    Unk800F880C *p;

    if (arg0 >= 0) {
        p = func_800E859C_ovl1(arg0, arg1);
        return p->unk4;
    }
    if (func_800E845C_ovl1(-1, arg1) == 0) {
        return 0;
    }
    return D_800F880C[D_800F8804[arg1]].unk4;
}
