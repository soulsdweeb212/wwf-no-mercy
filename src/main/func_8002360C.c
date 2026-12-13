#include "common.h"

extern s16 D_800845F2[];
extern s16 D_800845F0[];
extern u8 D_80085D21[];
extern u8 D_80085D22[];
extern u8 D_80085D23[];
extern u8 D_8009FF78[];
extern u8 D_80052CC4[];
extern u8 D_80052CCC[];
extern u8 D_80052CD4[];

typedef struct {
    s16 f0;
    s16 f2;
    s32 f4;
    f32 f8;
    f32 fC;
    s32 pad10[1];
    f32 f14;
    f32 f18;
    s32 pad1C;
    f32 f20;
    f32 f24;
} S220D0;

void func_8002240C(s16 a, s16 b, s16 c, s16 d);

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800220D0 */
void func_800220D0(S220D0 *p, s16 a, s16 b, s32 c, f32 x, f32 y);
#endif

void func_8002360C(s16 a, u8 b) {
#ifdef TARGET_PC
    /* PC: D_80085D21 to D_80085D23 are state bytes of the first record of D_80085720 (port_decls.h), which is larger
     * than on the N64. */
    D_80085720[a].type = b;
    D_80085720[a].idx = 0;
    D_80085720[a].timer = 0;
#else
    D_80085D21[a * 0x608] = b;
    D_80085D22[a * 0x608] = 0;
    D_80085D23[a * 0x608] = 0;
#endif
    D_8009FF78[a] = b;
}

