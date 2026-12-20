#include "common.h"

extern f32 D_80104540;
extern f32 D_80104544;
extern f32 D_80104548;
extern f32 D_8010454C;
extern f32 D_80104550;
extern f32 D_80104554;

/* func_800E201C_ovl1 - name: getCameraTrackValues(x0, y0, z0, x1, y1, z1)
 *
 * Copies the six floats of D_80104540 to the six places given: the camera path's six track values, which
 * func_800E18E4_ovl1 starts and cameraPathStep (func_800E1A54_ovl1) moves on and hands to cameraSetVectors
 * (func_800E2120_ovl1).
 */
void func_800E201C_ovl1(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4, f32 *arg5) {
    *arg0 = D_80104540;
    *arg1 = D_80104544;
    *arg2 = D_80104548;
    *arg3 = D_8010454C;
    *arg4 = D_80104550;
    *arg5 = D_80104554;
}
