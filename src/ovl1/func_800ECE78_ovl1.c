#include "common.h"

u16 *func_800E3934_ovl1(void);
u32 func_800ECDCC_ovl1(u16);

/* func_800ECE78_ovl1 - name: savedRunRow()
 *
 * The row (0 to 6) of the run kept in the save (from the first u16 of func_800E3934_ovl1's block, its current match,
 * through func_800ECDCC_ovl1), or -1 when none is kept (the match is 0) or the row is 7 or more.
 *
 * Worth knowing:
 *   - func_800E3934_ovl1 returns an address in an s32.
 */
s32 func_800ECE78_ovl1(void) {
    u16 v = *func_800E3934_ovl1();
    s32 r;

    if (v == 0) {
        return -1;
    }
    r = (func_800ECDCC_ovl1(v) >> 4) & 0xF;
    if (r >= 7) {
        return -1;
    }
    return r;
}
