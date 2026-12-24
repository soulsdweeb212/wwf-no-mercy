#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct Gfx {
    s32 w0;
    s32 w1;
} Gfx;
#endif

/* func_8011BD60_ovl3 - name: setPrimGrey(command, grey, alpha)
 *
 * Writes one G_SETPRIMCOLOR command at `command`: red, green and blue all the low byte of grey, alpha the low byte of
 * alpha.
 */
void func_8011BD60_ovl3(Gfx *gfx, s32 arg1, s32 arg2) {
    gfx->w0 = 0xFA000000;
#ifdef TARGET_PC
    /* PC: the colour is a 32-bit word, as on the N64 (port.h, Gfx): a u32, so that a grey of 0x80 or more is not
     * widened with the sign. */
    gfx->w1 = (u32)(((arg1 & 0xFF) << 0x18) | ((arg1 & 0xFF) << 0x10) | ((arg1 & 0xFF) << 8) | (arg2 & 0xFF));
#else
    gfx->w1 = ((arg1 & 0xFF) << 0x18) | ((arg1 & 0xFF) << 0x10) | ((arg1 & 0xFF) << 8) | (arg2 & 0xFF);
#endif
}
