#include "common.h"

#ifdef TARGET_PC
/* PC: the six floats are port_decls.h's CameraPair D_80104478, two vectors, whose later floats the N64 code also names
 * D_8010447C to D_8010448C. On the PC those names reach it through the object (pc_rules.md 3.8). */
#define D_8010447C D_80104478.a.y
#define D_80104480 D_80104478.a.z
#define D_80104484 D_80104478.b.x
#define D_80104488 D_80104478.b.y
#define D_8010448C D_80104478.b.z
#else
extern f32 D_80104478;
extern f32 D_8010447C;
extern s32 D_80104480;
extern s32 D_80104484;
extern f32 D_80104488;
extern f32 D_8010448C;
#endif

/* func_800E2120_ovl1 - name: cameraSetVectors(x0, y0, z0, x1, y1, z1)
 *
 * Sets the six floats at D_80104478.
 *
 * Worth knowing:
 *   - The C declares the third and fourth s32: the floats' bits arrive in a2 and a3.
 */
#ifdef TARGET_PC
/* PC: all six parameters are floats. The N64 passes the first two in f12 and f14 and the next two as their bits in a2
 * and a3, which the C's s32 parameters receive and store unchanged into floats. */
void func_800E2120_ovl1(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    D_80104478.a.x = arg0;
    D_8010447C = arg1;
    D_80104480 = arg2;
    D_80104484 = arg3;
    D_80104488 = arg4;
    D_8010448C = arg5;
}
#else
void func_800E2120_ovl1(f32 arg0, f32 arg1, s32 arg2, s32 arg3, f32 arg4, f32 arg5) {
    D_80104478 = arg0;
    D_8010447C = arg1;
    D_80104480 = arg2;
    D_80104484 = arg3;
    D_80104488 = arg4;
    D_8010448C = arg5;
}
#endif
