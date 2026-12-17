#include "common.h"

#ifdef TARGET_PC
/* PC: D_8012E038's entries are the addresses of overlay 2's paths, PathPoint * on the PC; the function returns the
 * address of a point, which the N64 returns in an s32. */
extern PathPoint *D_8012E038[];

PathPoint *func_8010EF5C_ovl2(s32 path, s32 point) {
    PathPoint *firstPoint = D_8012E038[path & 0xFF];
    return firstPoint + point;
}
#else
extern s32 D_8012E038[];

/* func_8010EF5C_ovl2 - name: pathPoint(path, point)
 *
 * Returns the address of point number point of path number path & 0xFF: D_8012E038 holds the paths' addresses, and a
 * path is a row of 8-byte points.
 */
s32 func_8010EF5C_ovl2(s32 arg0, s32 arg1) {
    return D_8012E038[(arg0 & 0xFF)] + (arg1 * 8);
}
#endif
