#include "common.h"

extern f32 D_80104478;
extern f32 D_8010447C;
extern s32 D_80104480;
extern s32 D_80104484;
extern f32 D_80104488;
extern f32 D_8010448C;

/* func_800E2120_ovl1 - name: cameraSetVectors(x0, y0, z0, x1, y1, z1)
 *
 * Sets the six floats at D_80104478.
 *
 * Worth knowing:
 *   - The C declares the third and fourth s32: the floats' bits arrive in a2 and a3.
 */
void func_800E2120_ovl1(f32 arg0, f32 arg1, s32 arg2, s32 arg3, f32 arg4, f32 arg5) {
    D_80104478 = arg0;
    D_8010447C = arg1;
    D_80104480 = arg2;
    D_80104484 = arg3;
    D_80104488 = arg4;
    D_8010448C = arg5;
}
