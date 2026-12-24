#include "common.h"

void func_800DD5A4_ovl1(s32, s32, s32, s32, s32);
extern u16 D_8010663E;

/* func_801104A0_ovl3 - name: hintLine(code, unused, place)
 *
 * Shows the hint text of the character code (func_800DD5A4_ovl1, at 0x1B8, or 0x168 when place is above 0, and 0xD0;
 * inferred: x and y) unless code is negative, and reports the buttons pressed: -1 for Z, 1 for C-left, 0 for
 * neither.
 *
 * Worth knowing:
 *   - The second parameter is never read.
 *   - What Z and C-left do is up to the callers (func_80110504_ovl3 cancels with Z) (inferred).
 */
s32 func_801104A0_ovl3(s32 arg0, s32 arg1, s32 arg2) {
    s32 r;
    s32 y = arg2 <= 0 ? 0x1B8 : 0x168;

    if (arg0 >= 0) {
        func_800DD5A4_ovl1(arg0, y, 0xD0, 0x30, 0x100);
    }
    r = 0;
    if (D_8010663E & 0x2000) {
        r = -1;
    } else if (D_8010663E & 2) {
        r = 1;
    }
    return r;
}
