#include "common.h"

typedef struct Src {
    char pad0[4];
    u16 unk4;
} Src;

Src *func_8010EF5C_ovl2();

/* func_8010EFA0_ovl2 - name: pathPointMode(path, point)
 *
 * Bits 4 to 7 of the point's flags (+0x04) (func_8010EF5C_ovl2).
 *
 * Worth knowing:
 *   - Declared without parameters, as func_8010EF7C_ovl2: its two arguments reach func_8010EF5C_ovl2 unchanged.
 */
s32 func_8010EFA0_ovl2(void) {
    return func_8010EF5C_ovl2()->unk4 & 0xF0;
}
