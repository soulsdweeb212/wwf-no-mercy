#include "common.h"

/* identical to func_80007920 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
/* func_8001072C - name: setFlatVertex(v, x, y, s, t, r, g, b, a)
 *
 * Fills one 16-byte vertex for the graphics chip, on a flat square: the position x, y with z 0, the texture
 * coordinates s, t, and the colour r, g, b, a. The only caller, func_80023E9C (setUpEffects), makes the corners of the
 * effect squares with it.
 *
 * Terms:
 *   vertex  a corner point of a triangle. +0x00 x, +0x02 y, +0x04 z (s16 each); +0x06 a flag the chip does not use
 *           (0); +0x08 s and +0x0A t, where in the texture the corner lies, in 1/32 texel; +0x0C r, g, b, a.
 *   texel   one pixel of a texture.
 */
void func_8001072C(void *arg0, s16 arg1, s16 arg2, s16 arg3, u16 arg4, u8 arg5, u8 arg6, u8 arg7, u8 arg8) {
    *(s16 *)((u8 *)arg0 + 0) = arg1;
    *(s16 *)((u8 *)arg0 + 2) = arg2;
    *(s16 *)((u8 *)arg0 + 4) = 0;
    *(s16 *)((u8 *)arg0 + 6) = 0;
    *(s16 *)((u8 *)arg0 + 8) = arg3;
    *(u16 *)((u8 *)arg0 + 0xA) = arg4;
    *(u8 *)((u8 *)arg0 + 0xC) = arg5;
    *(u8 *)((u8 *)arg0 + 0xD) = arg6;
    *(u8 *)((u8 *)arg0 + 0xE) = arg7;
    *(u8 *)((u8 *)arg0 + 0xF) = arg8;
}
