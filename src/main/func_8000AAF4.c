/* func_8000AAF4: returns a 16-bit value for an id and a costume, which the C does not show as parameters: the caller's
 * a0 and a1 reach func_8000B530 and func_8000A690 unchanged. What the value stands for is not known.
 * - While the records are loaded (D_80047E90 is not 0): byte 0x4B of the costume's record is k, and the value is the
 *   s16 at 0x800F50D0 + k * 12. That is a table in overlay 1's data (58 entries of 12 bytes from 0x800F50CC), written
 *   here as an offset from an overlay 4 name at a lower address. Its s16 is 0x16 + k for every k of 0 to 57.
 * - Else: the first byte of the 0x114-byte record at D_80097FE0 that func_8000A690 finds. */
#include "common.h"

extern u8 *func_8000B530(void);
extern s32 func_8000A690(void);
extern s32 D_80047E90;
extern u8 D_80097FE0[];
extern u8 func_800F4BAC[];

s32 func_8000AAF4(void) {
    if (D_80047E90 != 0) {
        return *(s16 *)(func_800F4BAC + 0x524 + func_8000B530()[0x4B] * 12);
    }
    return *(s8 *)(D_80097FE0 + func_8000A690() * 0x114);
}
