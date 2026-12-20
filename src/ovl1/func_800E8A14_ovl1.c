#include "common.h"

#ifdef TARGET_PC
/* PC: the parameter of func_800E883C_ovl1's definition, which the call below passes. */
void func_800E883C_ovl1(u32);
#else
void func_800E883C_ovl1();
#endif
extern s32 D_80104C04;
#ifdef TARGET_PC
/* PC: D_8010663E is a field of overlay 1's controller record D_80106638 (port_decls.h's PadRecord; docs/port.md,
 * "Names inside other objects"). */
#define D_8010663E D_80106638.pressed
#else
extern u16 D_8010663E;
#endif

/* func_800E8A14_ovl1 - name: showMessage(screen)
 *
 * Draws the texts of screen screen (drawScreenTexts) unless it is 0, sets D_80104C04, and returns 1 when A or B was
 * pressed, -1 for Start, 0 otherwise.
 *
 * Worth knowing:
 *   - The N64 C calls func_800E883C_ovl1 with no argument: it gets screen, still in a0.
 */
s32 func_800E8A14_ovl1(s32 arg0) {
    D_80104C04 = 1;
    if (arg0 != 0) {
#ifdef TARGET_PC
        /* PC: the N64 calls func_800E883C_ovl1 with no argument, and it gets arg0, which is still in a0 (no
         * instruction before the jal writes a0). The PC passes it. */
        func_800E883C_ovl1(arg0);
#else
        func_800E883C_ovl1();
#endif
    }
    if (D_8010663E & 0xC000) {
        return 1;
    }
    return -((D_8010663E & 0x1000) != 0);
}
