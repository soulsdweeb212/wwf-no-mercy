#include "common.h"

typedef struct Src {
    char pad0[4];
    u16 unk4;
} Src;

Src *func_8010EF5C_ovl2();

/* func_8010EF7C_ovl2 - name: pathPointLowBits(path, point)
 *
 * The low four bits of the point's flags (+0x04) (func_8010EF5C_ovl2); inferred: a count.
 *
 * Worth knowing:
 *   - Declared without parameters: its two arguments reach func_8010EF5C_ovl2 in a0 and a1 unchanged.
 */
s32 func_8010EF7C_ovl2(void) {
    return func_8010EF5C_ovl2()->unk4 & 0xF;
}
