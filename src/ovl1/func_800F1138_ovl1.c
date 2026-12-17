#include "common.h"

#ifdef TARGET_PC
/* PC: port_decls.h declares func_80007F94. func_800096D0 takes and returns the address in the text where the digits
 * go, as its definition does. */
char *func_800096D0(char *, s32, s16);
#else
s32 func_80007F94(s32, u8 *);
u8 *func_800096D0(s32, s32, s32);
#endif
extern u8 D_80103804[];

/* func_800F1138_ovl1 - name: writeNumberedText(dst, n)
 *
 * Writes D_80103804, then n in digits (func_800096D0), then a zero byte, at dst.
 */
#ifdef TARGET_PC
/* PC: arg0 is the address of the text that is written (an s32 on the N64): D_80103804, then the number arg1 in
 * digits, then a zero byte. The steps are in named locals; the text's bytes are chars to func_800096D0. */
void func_800F1138_ovl1(u8 *arg0, s32 arg1) {
    u8 *afterCopy = func_80007F94(arg0, D_80103804);
    char *afterDigits = func_800096D0((char *)afterCopy, arg1, 0);

    *afterDigits = 0;
}
#else
void func_800F1138_ovl1(s32 arg0, s32 arg1) {
    *func_800096D0(func_80007F94(arg0, D_80103804), arg1, 0) = 0;
}
#endif
