#include "common.h"

void func_800E883C_ovl1();
extern s32 D_80104C04;
extern u16 D_8010663E;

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
        func_800E883C_ovl1();
    }
    if (D_8010663E & 0xC000) {
        return 1;
    }
    return -((D_8010663E & 0x1000) != 0);
}
