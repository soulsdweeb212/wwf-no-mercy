#include "common.h"

extern s32 D_8012E038[];

/* func_8010EF5C_ovl2 - name: pathPoint(path, point)
 *
 * Returns the address of point number point of path number path & 0xFF: D_8012E038 holds the paths' addresses, and a
 * path is a row of 8-byte points.
 */
s32 func_8010EF5C_ovl2(s32 arg0, s32 arg1) {
    return D_8012E038[(arg0 & 0xFF)] + (arg1 * 8);
}
