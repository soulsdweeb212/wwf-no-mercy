#include "common.h"

s32 func_8000A388(u8 *, u16);

/* func_8013E500_ovl3 - name: forgetText(text)
 *
 * Lets the text cache free the drawn text of text with flags 0x34 (func_8000A388) after the edit changed it.
 *
 * Terms:
 *   text cache  the main program's 40 entries of 0x58 bytes (func_80008184): a text kept under a pair of numbers; a new
 *               entry starts with the byte 0xFF, so its caller fills it once.
 */
void func_8013E500_ovl3(u8 *arg0) {
    func_8000A388(arg0, 0x34);
}
