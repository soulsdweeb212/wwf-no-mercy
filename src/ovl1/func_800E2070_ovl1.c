#include "common.h"

#ifdef TARGET_PC
/* PC: the six floats are the first vector of port_decls.h's CameraPair D_80104478 and its CameraVector D_801044C0,
 * which the N64 names float by float (D_80104478 to D_80104480, D_801044C0 to D_801044C8). */
void func_800E2070_ovl1(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4, f32 *arg5) {
    *arg0 = D_80104478.a.x;
    *arg1 = D_80104478.a.y;
    *arg2 = D_80104478.a.z;
    *arg3 = D_801044C0.x;
    *arg4 = D_801044C0.y;
    *arg5 = D_801044C0.z;
}
#else
extern f32 D_80104478;
extern f32 D_8010447C;
extern f32 D_80104480;
extern f32 D_801044C0;
extern f32 D_801044C4;
extern f32 D_801044C8;

/* func_800E2070_ovl1 - name: getCameraVectors(x, y, z, x2, y2, z2)
 *
 * Gives the first three floats of D_80104478 (the first vector that cameraSetVectors, func_800E2120_ovl1, sets) and
 * the three of D_801044C0, one float to each out-parameter.
 *
 * Worth knowing:
 *   - D_801044C0 is where cameraApply (func_800E2388_ovl1) last put its eased point: on the way from the second
 *     vector of D_80104478 to the first of D_801044A8, or that second vector itself.
 *   - aimCamera (func_801089E8_ovl2) calls it.
 */
void func_800E2070_ovl1(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4, f32 *arg5) {
    *arg0 = D_80104478;
    *arg1 = D_8010447C;
    *arg2 = D_80104480;
    *arg3 = D_801044C0;
    *arg4 = D_801044C4;
    *arg5 = D_801044C8;
}
#endif
