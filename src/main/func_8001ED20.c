#include "common.h"

#ifdef TARGET_PC
/* PC: the record is port.h's SceneNode, whose fields have other names than here. */
typedef SceneNode A;
#define f18 unk18
#define f1C local
#else
typedef struct { char p0[0x18]; u8 f18; char p19[3]; char f1C[0xC0]; } A;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800771D0 */
extern A D_800771D0[];
#endif
extern f32 D_80077E90[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80050878 as three commands */
extern s32 D_80050878;
extern s32 D_8005087C;
#endif
extern f64 D_80055D58;
extern f64 D_80055D60;
extern f64 D_80055D68;
extern f64 D_80055D70;
extern void func_80002268(void *);
extern f32 func_800055D8(f32, f32);
extern f32 func_8000567C(f32);
extern void func_8000E670(f32 *, f32 *, f32 *);
extern void func_8000E698(f32 *, f32 *, f32 *);
extern void func_80010FC4(void *, f32, f32, f32);
extern void func_80034B50(void *, f32, f32, f32, f32);
void func_8001ED20(void) {
    f32 sp18, sp1C, sp20, sp24, sp28, sp2C;
    u32 val;
    A *base;
    A *a;
    u32 i;
    f32 t;
    f32 f;
    f64 d;
    func_8000E670(&sp18, &sp1C, &sp20);
    func_8000E698(&sp24, &sp28, &sp2C);
    base = D_800771D0;
    val = 0;
    if (sp28 > sp1C) {
        f = func_800055D8(sp18 - sp24, sp20 - sp2C);
        t = D_80055D58 - func_8000567C(f - func_800055D8(sp18, sp20));
        if (t < 0.0f) {
            t = 0.0f;
        } else {
            t = t * D_80055D60;
            t = t * t;
            d = t * D_80055D68;
            if (!(d >= D_80055D70)) {
                val = (s32)d;
            } else {
                val = (s32)(d - D_80055D70);
                val |= 0x80000000;
            }
        }
    } else {
        t = 0.0f;
    }
    i = 0;
    if (t > 0.0f) {
#ifdef TARGET_PC
        D_80050878[0].w0 = 0xFA000000;
        D_80050878[0].w1 = val & 0xFF;
#else
        D_80050878 = 0xFA000000;
        D_8005087C = val & 0xFF;
#endif
        for (; i < 12; i++) {
            a = &base[i];
            a->f18 = 5;
            func_80034B50(a->f1C, 0.0f, -sp18, D_80077E90[i] - sp1C, -sp20);
            func_80010FC4(a->f1C, 0.0f, D_80077E90[i], 0.0f);
            func_80002268(a);
        }
    } else {
        for (; i < 12; i++) {
            base[i].f18 = 0x80;
        }
    }
}
