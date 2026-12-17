#include "common.h"

#ifdef TARGET_PC
/* PC: D_801044B4 to D_801044BC are the second vector of port_decls.h's CameraPair D_801044A8, which the PC reaches
 * through the object (pc_rules.md 3.8). */
#define D_801044B4 D_801044A8.b.x
#define D_801044B8 D_801044A8.b.y
#define D_801044BC D_801044A8.b.z
#else
extern f32 D_801044B4;
extern f32 D_801044B8;
extern s32 D_801044BC;
#endif
extern s32 D_801044D8;

/* func_800E215C_ovl1 - name: cameraSetTarget(x, y, z, reset)
 *
 * Sets the second vector of D_801044A8; with reset set also clears D_801044D8.
 *
 * Worth knowing:
 *   - The C declares z an s32: the float's bits arrive in a2.
 */
#ifdef TARGET_PC
/* PC: the third parameter is a float, the vector's z: the N64 callers pass its bits in a2 (two floats go first, in
 * f12 and f14), which the C's s32 receives and stores unchanged into the float D_801044BC. */
void func_800E215C_ovl1(f32 arg0, f32 arg1, f32 arg2, s32 arg3) {
    D_801044B4 = arg0;
    D_801044B8 = arg1;
    D_801044BC = arg2;
    if (arg3 != 0) {
        D_801044D8 = 0;
    }
}
#else
void func_800E215C_ovl1(f32 arg0, f32 arg1, s32 arg2, s32 arg3) {
    D_801044B4 = arg0;
    D_801044B8 = arg1;
    D_801044BC = arg2;
    if (arg3 != 0) {
        D_801044D8 = 0;
    }
}
#endif
