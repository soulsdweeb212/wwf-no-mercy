#include "common.h"

extern void func_80010E50(void *, f32, f32, f32);
extern void func_80010FC4(void *, f32, f32, f32);
extern u8 D_80051C7C[], D_80051C80[], D_80051C84[];
extern u8 D_80082D40[];
extern s32 D_80083FD8;
extern s16 D_80083FDC;

void func_8001EFB0(void) {
    u8 *p = D_80082D40;
    u32 i = 0;
    u8 *f = p + 0x18;
    s32 j = 0;
    do {
        u8 *q = p + 0x1C;
        func_80010E50(q, 0.0f, 0.0f, 0.0f);
        i++;
        func_80010FC4(q, *(f32 *)(D_80051C7C + j), *(f32 *)(D_80051C80 + j), *(f32 *)(D_80051C84 + j));
        p += 0xDC;
        j += 12;
        *f &= 0x7F;
        f += 0xDC;
    } while (i < 9);
    D_80083FDC = 0;
    D_80083FD8 = 0;
}
