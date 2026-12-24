#include "common.h"

s32 func_8010AE24_ovl3(s32);
void func_8000A830(s32, s32);
extern s32 D_800A8958[];

/* func_8010AE4C_ovl3 - name: entrantText(index)
 *
 * The text that func_8000A830 finds for entrant index: D_800A4038[index] (func_8010AE24_ovl3) and D_800A8958[index].
 *
 * Worth knowing:
 *   - Defined void; its callers read the text's address in v0, where func_8000A830 left it.
 */
void func_8010AE4C_ovl3(s32 i) {
    func_8000A830(func_8010AE24_ovl3(i), D_800A8958[i]);
}
