#include "common.h"

s32 func_800DE954_ovl1(u16 *arg0, s32 arg1, f32 arg2) {
    s16 maxR = 0;
    s16 maxG = 0;
    s16 maxB = 0;
    s32 i;
    s16 r;
    s16 g;
    s16 b;
    s16 c;
    s16 n;

    for (i = 0; i < 0x10; i++, arg0++) {
#ifdef TARGET_PC
        /* PC: the 16 entries are a picture's palette, which stays in the N64's byte order on the PC (LibUltraShip reads
         * palettes big-endian), so each entry is read big-endian (the N64 loads it with lhu). */
        c = READ_BE16(arg0);
#else
        c = *arg0;
#endif
        r = (c >> 11) & 0x1F;
        g = (c >> 6) & 0x1F;
        b = (c >> 1) & 0x1F;
        if (maxR < r) {
            maxR = r;
        }
        if (maxG < g) {
            maxG = g;
        }
        if (maxB < b) {
            maxB = b;
        }
        n = (s32)((r + g * 0.7f + b * 0.4f) * arg2 * 8.0f) | 0xFF00;
        if (arg1 != 0) {
#ifdef TARGET_PC
            /* PC: big-endian, as above (the N64 stores the entry with sh). */
            WRITE_BE16(arg0, n);
#else
            *arg0 = n;
#endif
        }
    }
    return 0xFF000000 | (maxR << 19) | (maxG << 11) | (maxB << 3);
}
