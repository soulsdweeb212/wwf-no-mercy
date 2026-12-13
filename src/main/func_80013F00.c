#include "common.h"

extern f64 D_80055C30;
extern f64 D_80055C38;
extern s16 D_80070D02[];
extern s8 D_8006A228[2][4][8];
extern u8 D_80069F22;
extern s32 D_80069F28;
extern u8 D_800A11AC[];
void func_8002240C(s16, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800135D0 */
s32 func_800135D0(s32, void *, void *);
#endif
void func_80013E40(s16 a, s16 b);

f32 func_80013F00(s16 i) {
    f32 t = D_80070D02[i] * D_80055C30;
    return t + D_80055C38;
}



