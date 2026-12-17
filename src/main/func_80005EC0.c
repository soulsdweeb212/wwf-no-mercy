#include "common.h"

void func_800067CC(s32, s32);
void func_80006B40(s32, s32);
f32 func_800054E0(f32);
extern u8 D_80043650[];
extern u8 D_8006330C[];
extern u16 D_8006331C;

/* func_80005EC0 - name: packCreated(slots, buf, params, out)
 *
 * Packs the moves (func_800067CC) and the settings (func_80006B40) of a created wrestler into bit strings
 * (inferred from the callers in overlay 5).
 *
 * Worth knowing:
 *   - In C it calls func_800067CC with two arguments; params stays in a2 and is read there as its third.
 */
void func_80005EC0(s32 a, s32 b, s32 c, s32 d) {
    func_800067CC(a, b);
    func_80006B40(c, d);
}



