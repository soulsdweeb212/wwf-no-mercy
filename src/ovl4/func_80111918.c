#include "common.h"

typedef struct { f32 x, y, z; } V;
typedef struct { char p0[0xCC]; s16 st; char pce[0x52]; f32 f120; char p124[4]; f32 f128; } T;
extern f64 D_801508C0, D_801508C8, D_801508D0, D_801508D8, D_801508E0, D_801508E8, D_801508F0;
extern f32 func_8012E0F0(f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131BD0 */
extern void func_80131BD0(T *, V *);
#endif

s32 func_80111918(T *t, s32 arg1) {
    f32 v = 0.0f;
    s32 ok = 0;
    f32 d;
    V vec;
    switch (t->st) {
    case 0:
        v = t->f128;
        if (D_801508C0 <= v && v < D_801508C8) ok = 1;
        break;
    case 2:
        v = t->f128;
        if (v <= D_801508E0 && D_801508E8 < v) ok = 1;
        break;
    case 1:
        v = t->f120;
        if (D_801508D0 <= v && v < D_801508D8) ok = 1;
        break;
    case 3:
        v = t->f120;
        if (v <= D_801508E0 && D_801508E8 < v) ok = 1;
        break;
    }
    if (arg1 == 0) {
        if (ok) return 1;
    } else {
        d = func_8012E0F0(v);
        if (D_801508F0 <= d) {
            vec.x = 0.0f;
            vec.y = 0.0f;
            vec.z = 0.0f;
            switch (t->st) {
            case 0:
                vec.z = D_801508F0 - d;
                break;
            case 1:
                vec.x = D_801508F0 - d;
                break;
            case 2:
                vec.z = d - D_801508F0;
                break;
            case 3:
                vec.x = d - D_801508F0;
                break;
            }
            func_80131BD0(t, &vec);
            return 1;
        }
    }
    return 0;
}
