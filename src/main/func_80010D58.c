#include "common.h"

extern void func_80034B50(void *, f32, f32, f32, f32);
extern void func_80035750(void *, f32, f32, f32, f32, f32, f32, f32);
extern void func_80035D50(void *, f32, f32, f32, f32, f32, f32, f32);
extern void func_80036140(void *, f32, f32, f32);
extern void func_80036AD0(void *, void *);
extern void func_80038900(void *, void *, void *);
extern void func_80038A00(void *, f32, f32, f32);
extern char D_80055B88[];

void func_80010D58(void) {
    char sp20[0x40];
    char sp60[0x40];
    char spA0[8];

    func_80034B50(sp20, 0.0f, 0.0f, 0.0f, 0.0f);
    func_80036140(sp20, 0.0f, 0.0f, 0.0f);
    func_80035D50(sp20, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    func_80038A00(sp20, 0.0f, 0.0f, 0.0f);
    func_80035750(sp20, -160.0f, 160.0f, -120.0f, 120.0f, 100.0f, 4000.0f, 1.0f);
    func_80038900(sp20, sp60, sp60);
    func_80036AD0(spA0, D_80055B88);
}
