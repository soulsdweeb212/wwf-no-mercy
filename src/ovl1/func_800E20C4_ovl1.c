#include "common.h"

#ifdef TARGET_PC
/* PC: the three floats are the second vector of port_decls.h's CameraPair D_80104490, which the PC reaches through the
 * object (pc_rules.md 3.8). */
#define D_8010449C D_80104490.b.x
#define D_801044A0 D_80104490.b.y
#define D_801044A4 D_80104490.b.z
#else
extern f32 D_8010449C, D_801044A0, D_801044A4;
#endif
void func_80035D50(void *, f32, f32, f32, f32, f32, f32, f32);

void func_800E20C4_ovl1(void *m) {
    func_80035D50(m, 0.0f, 0.0f, 0.0f, 1.0f, D_8010449C, D_801044A0, D_801044A4);
}
