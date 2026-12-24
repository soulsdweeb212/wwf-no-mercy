#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000A388 (it takes the text as a uptr, an address or a number) */
s32 func_8000A388(u8 *, u16);
#endif

/* func_8013E500_ovl3 - name: forgetText(text)
 *
 * Lets the text cache free the drawn text of text with flags 0x34 (func_8000A388) after the edit changed it.
 *
 * Terms:
 *   text cache  the main program's 40 entries of 0x58 bytes (func_80008184): a text kept under a pair of numbers; a new
 *               entry starts with the byte 0xFF, so its caller fills it once.
 */
void func_8013E500_ovl3(u8 *arg0) {
#ifdef TARGET_PC
    /* PC: the buffer's address as the uptr that func_8000A388 takes. */
    func_8000A388((uptr)arg0, 0x34);
#else
    func_8000A388(arg0, 0x34);
#endif
}
