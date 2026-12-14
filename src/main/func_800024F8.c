#include "common.h"

#ifdef TARGET_PC
typedef WorkBlock P; /* PC: port.h's record, whose addresses take 8 bytes each */
#else
typedef struct P {
    u8 pad[0x18];
    f32 x;
    f32 y;
    f32 z;
} P;
#endif
f32 func_8000567C(f32);
extern f64 D_80055828;

s32 func_800024F8(P *p) {
#ifdef TARGET_PC
    f32 d = p->unkC[5] + 150.0f;
#else
    f32 d = p->z + 150.0f;
#endif
    f64 lim;
    if (d <= 0.0f) {
        return 0;
    }
    lim = D_80055828;
#ifdef TARGET_PC
    if (lim < func_8000567C(p->unkC[3] / d)) {
#else
    if (lim < func_8000567C(p->x / d)) {
#endif
        return 0;
    }
#ifdef TARGET_PC
    if (lim < func_8000567C(p->unkC[4] / d)) {
#else
    if (lim < func_8000567C(p->y / d)) {
#endif
        return 0;
    }
    return 1;
}

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001918 */
void func_80001918(s32, s32, u8 *);
#endif

