#include "common.h"

extern s16 D_8016B5A0[];
extern s16 D_8014521C[];
extern u8 *D_8016B8E8;
extern u8 *D_8015A6F0;
extern double D_8014EE38;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E040 */
s32 func_8012E040();
#endif

s32 func_800F28E0(void) {
    s32 v = *(s16 *)(D_8015A6F0 + 0x4C);
    if (v >= 0xFB) v = 0xFA;
    if (v < 0x64) v = 0x64;
    return func_8012E040((s32)((f32)((f64)((f32)v * 0.004f) * D_8014EE38) * 10.0f)) != 0;
}


