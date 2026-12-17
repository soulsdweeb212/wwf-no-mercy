#include "common.h"

s32 func_800DA26C_ovl1();
s32 func_800DA568_ovl1();
s32 func_800DA90C_ovl1();
s32 func_800DD668_ovl1(s32, s32, s32);
s32 func_800DEC64_ovl1(s32);
s32 func_800E1A54_ovl1(s32);
s32 func_80106798_ovl2();
extern u8 D_80097FD8;
extern s32 D_800F2950;
extern s32 D_80106428;
extern s32 D_801064C0;

/* func_800DAAE8_ovl1 - name: frontEndFrame()
 *
 * One frame of the front end: calls the third entry of the overlay in slot 2 (0x80106798), whose result says whether
 * the front end is done; if so ends it (func_800DA26C_ovl1), otherwise draws the frame (func_800DA568_ovl1). Counts
 * the frame in D_800F2950 and returns that result.
 *
 * Worth knowing:
 *   - The slot-2 entries are declared to return nothing; they return their callee's result in v0 (overlay 2's
 *     func_80106AB0_ovl2 returns -1 or 0).
 */
s32 func_800DAAE8_ovl1(void) {
    s32 ret;

    D_80106428 = (s32) (D_801064C0 + 1) / 2;
    func_800DD668_ovl1(D_801064C0, 0x190, 8);
    func_800DA90C_ovl1();
    ret = func_80106798_ovl2();
    if (ret != 0) {
        func_800DA26C_ovl1();
    } else {
        if (D_80097FD8 != 2) {
            func_800DEC64_ovl1(D_800F2950);
            if (D_80097FD8 != 2) {
                func_800E1A54_ovl1(0);
            }
        }
        func_800DA568_ovl1();
    }
    D_800F2950 += 1;
    return ret;
}
