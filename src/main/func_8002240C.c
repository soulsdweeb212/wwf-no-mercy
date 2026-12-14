#include "common.h"

#ifdef TARGET_PC
/* PC: D_800845F2 is inside the object at D_800845F0. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
#define D_800845F2 (D_800845F0 + 1)
#else
extern s16 D_800845F2[];
#endif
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

void func_8002240C(s16 a, s16 b, s16 c, s16 d) {
    s32 off = d * 4 + c * 12;
    *(s16 *)((u8 *)D_800845F0 + off) = a;
    *(s16 *)((u8 *)D_800845F2 + off) = b;
}



