#include "common.h"

extern u16 D_80143CE6[], D_80143D32[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80152000 */
extern s32 D_80152000, D_8015202C;
#else
extern s32 D_8015202C;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DB420 */
extern void func_800DB420(s32, s32, s32, f32, f32);
#endif

void func_800DA6B4(s32 arg0, s16 arg1) {
    s32 y, x;
    y = D_80143D32[arg1];
    do {
        x = D_80143CE6[arg1];
    } while (0);
    func_800DB420(arg0, D_8015202C, D_80152000, (f32)(x - 0x10), (f32)y);
}
