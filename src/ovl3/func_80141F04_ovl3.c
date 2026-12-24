#include "common.h"

s32 func_80141AA0_ovl3();
s32 func_80141D0C_ovl3(s32, s32);

/* func_80141F04_ovl3 - name: refreshPartColour(part)
 *
 * Copies the first colour of part from the looks (func_80141AA0_ovl3) to overlay 1's figure (func_80141D0C_ovl3).
 *
 * Worth knowing:
 *   - The N64 C calls func_80141AA0_ovl3 with no argument; a0 still holds part there (the jal's delay slot copies it
 *     to s0 only).
 */
void func_80141F04_ovl3(s32 arg0) {
    func_80141D0C_ovl3(arg0, func_80141AA0_ovl3());
}
