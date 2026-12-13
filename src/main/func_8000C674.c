#include "common.h"

/* identical to convertRgba16ToGrayscale in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
/*
 * func_8000C674: turns pixelCount RGBA16 texels (or palette entries) grey, in place. Suggested name:
 * paletteToGrey(pixels, pixelCount).
 *
 *     g = (u32)(g * 0.7);  b = (u32)(b * 0.4);  grey = (u32)((r + g + b) * (1 / 3.0));
 *     pixel = grey << 11 | grey << 6 | grey << 1 | alpha;
 *
 * It keeps the 1-bit alpha and puts the weighted value into R, G and B. D_80055B30, D_80055B40 and D_80055B48 are the
 * f64 factors 0.7 (G), 0.4 (B) and 1/3 (the sum); each step is truncated. The weights add up to 0.7, not 1, so the
 * result is darker than the colour (a white entry becomes grey 21 of 31). func_8000C8CC calls it on each palette it
 * loads while the grey mode D_80047EB0 is 1; func_8000BC10, func_8000CAF8, func_8000CEEC and func_8000D688 call it too.
 */
#ifndef TARGET_PC /* on PC, port_decls.h declares them */
extern const f64 D_80055B30, D_80055B40, D_80055B48;
#endif
void func_8000C674(u16 *pixels, u16 pixelCount) {
    u32 i;
    u16 pixel, r, g, b, a, gray;
    for (i = 0; i < pixelCount; i++, pixels++) {
#ifdef TARGET_PC
        /* PC: palettes stay in the N64's byte order (LibUltraShip's renderer reads them big-endian), so each entry is
         * read and written big-endian. Adapted from the Revenge decompilation's convertRgba16ToGrayscale. */
        pixel = READ_BE16(pixels);
#else
        pixel = *pixels;
#endif
        r = pixel >> 11;
        g = (pixel >> 6) & 31;
        b = (pixel >> 1) & 31;
        a = pixel & 1;
        g = (u32)(g * D_80055B30);
        b = (u32)(b * D_80055B40);
        gray = (u32)((r + g + b) * D_80055B48);
#ifdef TARGET_PC
        WRITE_BE16(pixels, a | ((gray << 11) | (gray << 6) | (gray << 1)));
#else
        *pixels = a | ((gray << 11) | (gray << 6) | (gray << 1));
#endif
    }
}
