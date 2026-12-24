#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses 0x8014FC48 for a variable of its own; overlay 3's is D_8014FC48_ovl3. */
#define D_8014FC48 D_8014FC48_ovl3
#endif

extern s32 D_8014FC48[];

/* func_80124914_ovl3 - name: moveBoxEdges(frame, x, y)
 *
 * As func_800DAC40_ovl1, with overlay 3's steps D_8014FC48: moves the left edge in and the right edge out by the
 * steps of frame and frame - 3, the top and bottom by those of frame - 4 and frame - 7 (each & 0xF).
 *
 * Worth knowing:
 *   - Overlay 4 has a variable of its own at 0x8014FC48 (inferred: the two overlays are never loaded together).
 */
void func_80124914_ovl3(s32 arg0, s32 *arg1, s32 *arg2) {
    s32 pad[1];

    arg1[0] -= D_8014FC48[arg0 & 0xF];
    arg0 -= 3;
    arg1[1] += D_8014FC48[arg0 & 0xF];
    arg0 -= 1;
    arg2[0] -= D_8014FC48[arg0 & 0xF];
    arg0 -= 3;
    arg2[1] += D_8014FC48[arg0 & 0xF];
}
