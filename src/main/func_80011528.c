#include "common.h"

extern u8 D_80047FE8[];
extern u8 D_8006A268[];
extern f64 D_80055BA0, D_80055BA8, D_80055BB0, D_80055BB8;
extern u8 *D_8006A224;
extern s32 D_80047EB8;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000093C and D_80069EF0 */
extern s32 D_80069EF0[2][4];
extern void func_8000093C(s32);
#endif

void func_80011528(s16 a, s8 b) {
    D_8006A268[a] = D_80047FE8[b];
}



