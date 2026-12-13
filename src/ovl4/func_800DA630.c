#include "common.h"

extern u16 D_80143CE6[], D_80143D32[];
extern s32 D_80150CEC[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DB420 */
extern void func_800DB420(s32, s32, s32, f32, f32);
#endif

void func_800DA630(s32 arg0, s16 arg1, s16 arg2) {
    func_800DB420(arg0, D_80150CEC[arg1], D_80150CEC[arg2], (f32)D_80143CE6[arg1], (f32)D_80143D32[arg1]);
}
