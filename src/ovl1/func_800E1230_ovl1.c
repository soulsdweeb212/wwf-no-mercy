#include "common.h"

u8 *func_800DF3BC_ovl1(s32, s32);
void func_8000A3B8(u32 **);

/* func_800E1230_ovl1 - name: getTextWithPalette(gfx, text, unused, flags)
 *
 * For a text (a key that is negative on the N64), finds it in the cache and writes the commands of the texts' palette
 * (func_8000A3B8); returns its slot, or NULL (nothing written) for any other key or when it is not ready.
 */
u8 *func_800E1230_ovl1(u32 **dl, s32 a, s32 c, s32 b) {
    u32 *g = *dl;
    u8 *v;
    if (a >= 0) {
        return 0;
    }
    v = func_800DF3BC_ovl1(a, b);
    if (v == 0) {
        return 0;
    }
    func_8000A3B8(&g);
    *dl = g;
    return v;
}
