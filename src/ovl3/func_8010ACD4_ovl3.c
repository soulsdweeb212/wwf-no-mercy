#include "common.h"

s32 func_8000A888(s32, s32);
s32 func_8010ADC4_ovl3();
s32 func_8010ADF4_ovl3(s32);

/* func_8010ACD4_ovl3 - name: slotWrestlerText2(index)
 *
 * The same as func_8010AC98_ovl3 with func_8000A888's text (+0xF1 of the wrestler's record where func_8000A830's is
 * +0xDC; inferred: another of his names).
 *
 * Worth knowing:
 *   - Defined void, as func_8010AC98_ovl3: index reaches its callee unchanged in a0, and the callers read the text's
 *     address in v0.
 */
void func_8010ACD4_ovl3(s32 arg0) {
    s32 id;

    id = func_8010ADC4_ovl3();
    func_8000A888(id, func_8010ADF4_ovl3(arg0) & 3);
}
