#include "common.h"

f32 func_8012E0F0(f32);

void func_800EE3B0(char *arg0) {
    register f32 min;
    s32 i;
    f32 *p;
    u16 flags = *(u16 *)(arg0 + 0x8A);
    if (flags & 0x8000) {
        if (*(u8 *)(arg0 + 0x2EE) == 7) {
            min = 10000.0f;
            i = 1;
            p = (f32 *)(arg0 + 0xC);
            do {
                f32 t = *(f32 *)((char *)p + 0x118);
                if (min > t) min = t;
                i++;
                p += 3;
            } while (i < 0x14);
            if (min < func_8012E0F0(*(f32 *)(arg0 + 0x2DC))) {
                *(f32 *)(arg0 + 0x100) = *(f32 *)(arg0 + 0x100) - min;
            } else {
                *(f32 *)(arg0 + 0x100) = *(f32 *)(arg0 + 0x100) + *(f32 *)(arg0 + 0x2DC);
            }
            *(f32 *)(arg0 + 0x2DC) = *(f32 *)(arg0 + 0x2DC) + *(f32 *)(arg0 + 0x2E0);
        } else if (!(flags & 0x40)) {
            *(f32 *)(arg0 + 0x100) = *(f32 *)(arg0 + 0x100) + *(f32 *)(arg0 + 0x2DC);
            *(f32 *)(arg0 + 0x2DC) = *(f32 *)(arg0 + 0x2DC) + *(f32 *)(arg0 + 0x2E0);
            if ((f64)*(f32 *)(arg0 + 0x100) <= 0.0) {
                *(f32 *)(arg0 + 0x100) = 0.0f;
                *(u16 *)(arg0 + 0x8A) = *(u16 *)(arg0 + 0x8A) & 0x7FFF;
            }
        }
    }
}
