#include "common.h"

typedef struct P {
    u8 pad[0x18];
    f32 x;
    f32 y;
    f32 z;
} P;
f32 func_8000567C(f32);
extern f64 D_80055828;

s32 func_800024F8(P *p) {
    f32 d = p->z + 150.0f;
    f64 lim;
    if (d <= 0.0f) {
        return 0;
    }
    lim = D_80055828;
    if (lim < func_8000567C(p->x / d)) {
        return 0;
    }
    if (lim < func_8000567C(p->y / d)) {
        return 0;
    }
    return 1;
}

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001918 */
void func_80001918(s32, s32, u8 *);
#endif

