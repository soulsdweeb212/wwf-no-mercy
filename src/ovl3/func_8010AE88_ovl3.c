#include "common.h"

s32 func_8010AE24_ovl3(s32);
void func_8000A888(s32, s32);
extern s32 D_800A8958[];

/* func_8010AE88_ovl3 - name: entrantText2(index)
 *
 * The same as func_8010AE4C_ovl3 with func_8000A888's text.
 *
 * Worth knowing:
 *   - Defined void; its callers read the text's address in v0, where func_8000A888 left it.
 */
void func_8010AE88_ovl3(s32 i) {
    func_8000A888(func_8010AE24_ovl3(i), D_800A8958[i]);
}
