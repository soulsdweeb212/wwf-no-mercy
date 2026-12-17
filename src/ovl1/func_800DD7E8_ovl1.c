#include "common.h"

s32 func_80007F94(s32, s32);
s32 func_800DD740_ovl1(s32);

/* func_800DD7E8_ovl1 - name: appendCharText(dst, code)
 *
 * Copies the character code's text to dst; in C it returns nothing, but func_80007F94's result, the end of the copy,
 * stays in v0, where its callers (func_800DD81C_ovl1, func_800DDB74_ovl1) read it.
 */
void func_800DD7E8_ovl1(s32 arg0, s32 arg1) {
    func_80007F94(arg0, func_800DD740_ovl1(arg1));
}
