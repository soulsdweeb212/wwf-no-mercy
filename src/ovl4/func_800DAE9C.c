#include "common.h"

typedef struct { u32 w0, w1; } Gfx_;
extern void func_80143B94(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DB420 */
extern void func_800DB420(s32, s32, s32, f32, f32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000093C, D_80151FDC and D_80152000 */
extern void func_8000093C(s32);
extern s32 D_80152000[], D_80151FDC[], D_80151F10, D_8015202C, D_80150CEC[];
#else
extern s32 D_8015202C, D_80150CEC[];
#endif
#define XT(i) (((u16 *)((u8 *)func_80143B94 + 0x152))[i])
#define YT(i) (((u16 *)((u8 *)func_80143B94 + 0x19E))[i])

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DA6B4 and func_800DA630 */
void func_800DA6B4(s32 arg0, s16 arg1);

void func_800DA630(s32 arg0, s16 arg1, s16 arg2);
#endif

void func_800DAE9C(void) {
    u32 i;
#ifdef TARGET_PC
    D_80151F00.dl = NULL;
#else
    D_80151F10 = 0;
#endif
    for (i = 0; i < 3; i++) {
        func_8000093C(D_80151FDC[i]);
        D_80151FDC[i] = 0;
    }
    for (i = 0; i < 0x29; i++) {
        func_8000093C(D_80152000[i]);
        D_80152000[i] = 0;
    }
}

