#include "common.h"

typedef struct { f32 x, y, z; s32 w; } V4;
s32 func_800147DC(f32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80010FD4 */
void func_80010FD4(void *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80010FC4 */
void func_80010FC4(void *, s32, s32, s32);
#endif

void func_800E21B8(u8 *a, V4 *v);

extern f64 D_8014E268;
extern f64 D_8014E270;

f32 func_800E284C(f32 x) {
    while (x > D_8014E268) {
        x = x - D_8014E268;
    }
    while (x < 0.0f) {
        x = x + D_8014E270;
    }
    return x;
}
