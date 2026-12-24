#include "common.h"

typedef struct Gfx {
    s32 w0;
    s32 w1;
} Gfx;

/* func_8011BD60_ovl3 - name: setPrimGrey(command, grey, alpha)
 *
 * Writes one G_SETPRIMCOLOR command at `command`: red, green and blue all the low byte of grey, alpha the low byte of
 * alpha.
 */
void func_8011BD60_ovl3(Gfx *gfx, s32 arg1, s32 arg2) {
    gfx->w0 = 0xFA000000;
    gfx->w1 = ((arg1 & 0xFF) << 0x18) | ((arg1 & 0xFF) << 0x10) | ((arg1 & 0xFF) << 8) | (arg2 & 0xFF);
}
