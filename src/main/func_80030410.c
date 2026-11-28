#include "common.h"

extern s32 D_80090B90;
extern s32 D_800A8448;
extern s32 D_800A8454;
s32 func_8003D530(void *, s32, s32);
s32 func_8003D590(void *, s32, s32 *);
s32 func_8003D700();
s32 func_80036B60(void *, void *, s32);
s32 func_80036CD0(void *, void *, s32);
s32 func_80037920(void *, u64, u64, void *, void *);
s32 func_80030410(s32 arg0) {
    u8 sp20[0x20];
    u8 sp40[0x18];
    s32 sp5C;
    s32 sp58;
    s32 *p;
    s32 *new_var;
    if (D_80090B90 == 1) {
        func_8003D530(&D_800A8448, D_800A8454 | 0x10000, 0xB4000000);
    }
    p = &D_800A8448;
    func_8003D530(p, D_800A8454 | 0x10000, arg0 | 0xA5000000);
    func_80036B60(sp40, &sp58, 1);
    do {
        func_80037920(sp20, 0x249F, 0, sp40, &sp58);
        func_80036CD0(sp40, &sp58, 1);
        func_8003D590(new_var = p, D_800A8454, &sp5C);
    } while (sp5C & 1);
    func_8003D590(new_var, D_800A8454, &sp5C);
    func_8003D700();
    if ((((sp5C & 0xFF) == 4) | ((sp5C & 0xFF) == 0x44)) || (sp5C & 4)) {
        return 0;
    }
    return -1;
}
