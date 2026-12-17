#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80007F94 and func_800DD740_ovl1 */
s32 func_80007F94(s32, s32);
s32 func_800DD740_ovl1(s32);
#endif

/* func_800DD7E8_ovl1 - name: appendCharText(dst, code)
 *
 * Copies the character code's text to dst; in C it returns nothing, but func_80007F94's result, the end of the copy,
 * stays in v0, where its callers (func_800DD81C_ovl1, func_800DDB74_ovl1) read it.
 */
#ifdef TARGET_PC
/* PC: arg0 is where a string is written, an s32 on the N64. The N64 function returns nothing, but func_80007F94's
 * result, the end of the copied string, stays in v0 (nothing writes it after that jal), where its callers read it:
 * the PC returns it. */
u8 *func_800DD7E8_ovl1(u8 *arg0, s32 arg1) {
    return func_80007F94(arg0, func_800DD740_ovl1(arg1));
}
#else
void func_800DD7E8_ovl1(s32 arg0, s32 arg1) {
    func_80007F94(arg0, func_800DD740_ovl1(arg1));
}
#endif
