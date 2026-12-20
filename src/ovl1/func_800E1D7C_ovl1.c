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

void func_800E1D7C_ovl1(void) {
    s32 i;
    for (i = 5; i >= 0; i--) {
        D_8010453C[i - 5] = 0;
    }
    D_800F5594 = -1;
}
