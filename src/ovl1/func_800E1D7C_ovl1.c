#include "common.h"

#ifdef TARGET_PC
/* PC: D_8010453C is the last of the six entries of D_80104528, which the loop clears from the last back to the first
 * (docs/port.md, "Names inside other objects"). */
extern s32 D_80104528[6];
#define D_8010453C (&D_80104528[5])
#else
extern s32 D_8010453C[];
#endif
extern s32 D_800F5594;

/* func_800E1D7C_ovl1 - name: stopCameraTracks()
 *
 * Stops the six tracks of the camera path: clears their directions D_80104528 (0 stopped, above 0 forwards, below 0
 * backwards, as cameraPathStep, func_800E1A54_ovl1, reads them), from the last back, and sets D_800F5594 to -1.
 *
 * Worth knowing:
 *   - The code names the last word D_8010453C and indexes back from it.
 *   - func_800E1FE0_ovl1 calls it before it starts a camera move (func_800E1DA8_ovl1), which refuses to start while
 *     a track still runs.
 */
void func_800E1D7C_ovl1(void) {
    s32 i;
    for (i = 5; i >= 0; i--) {
        D_8010453C[i - 5] = 0;
    }
    D_800F5594 = -1;
}
