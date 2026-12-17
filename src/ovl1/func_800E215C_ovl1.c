#include "common.h"

extern f32 D_801044B4;
extern f32 D_801044B8;
extern s32 D_801044BC;
extern s32 D_801044D8;

/* func_800E215C_ovl1 - name: cameraSetTarget(x, y, z, reset)
 *
 * Sets the second vector of D_801044A8; with reset set also clears D_801044D8.
 *
 * Worth knowing:
 *   - The C declares z an s32: the float's bits arrive in a2.
 */
void func_800E215C_ovl1(f32 arg0, f32 arg1, s32 arg2, s32 arg3) {
    D_801044B4 = arg0;
    D_801044B8 = arg1;
    D_801044BC = arg2;
    if (arg3 != 0) {
        D_801044D8 = 0;
    }
}
