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

typedef struct S220D0_800220D0 {
#ifdef TARGET_PC
    /* PC: f4 holds a float (func_80021B10 reads it as one). */
    s16 f0;
    s16 f2;
    f32 f4;
#else
    s16 f0;
    s16 f2;
    s32 f4;
#endif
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

#ifdef TARGET_PC
/* PC: c is a float, whose bits the N64 version's s32 parameter receives in a3. port_decls.h declares the record void
 * *, because the callers have views of their own. */
void func_800220D0(void *spring, s16 a, s16 b, f32 c, f32 x, f32 y) {
    S220D0 *p = spring;
#else
void func_800220D0(S220D0 *p, s16 a, s16 b, s32 c, f32 x, f32 y) {
#endif
    f32 t;
    p->f4 = c;
    p->f14 = y;
    p->f18 = x;
    p->f8 = y * 0.5;
    p->fC = x * 0.5;
    if (b != 0) {
        t = 1.0 / b;
        p->f20 = (p->f14 - p->f8) * t;
        p->f24 = (p->f18 - p->fC) * t;
    } else {
        p->f20 = 0.0f;
        p->f24 = 0.0f;
    }
    p->f0 = a;
    p->f2 = b;
}


