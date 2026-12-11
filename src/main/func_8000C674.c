#include "common.h"

/* identical to convertRgba16ToGrayscale in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
/*
 * Convert `pixelCount` RGBA16 texels in place to grayscale, keeping the
 * 1-bit alpha and replicating the weighted luminance into R, G and B.
 * D_80055B30 / D_80055B40 / D_80055B48 are the per-channel (G, B, sum)
 * f64 weighting factors. func_8000C8CC calls it on each palette it loads
 * while the grey mode D_80047EB0 is 1.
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
