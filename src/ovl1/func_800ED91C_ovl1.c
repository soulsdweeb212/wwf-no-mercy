#include "common.h"

#ifdef TARGET_PC
/* PC: D_80097EF0 is +0x30, the third of the four wrestler ids at +0x2C of the run record D_80097EC0 (port_decls.h,
 * RunRecord), the only variable there. */
extern RunRecord D_80097EC0;
#define D_80097EF0 D_80097EC0.unk2C[2]
#else
extern u16 D_80097EF0;
#endif
extern s32 D_800A4038;

/* func_800ED91C_ovl1 - name: mapResultForPartner(result)
 *
 * When the wrestler of slot 0 (D_800A4038) is not the run's third code (run record +0x30), swaps the results 1 and
 * 2; otherwise returns result unchanged.
 */
s32 func_800ED91C_ovl1(s32 arg0) {
    if (D_800A4038 != D_80097EF0) {
        if (arg0 == 1) {
            return 2;
        }
        if (arg0 == 2) {
            return 1;
        }
    }
    return arg0;
}
