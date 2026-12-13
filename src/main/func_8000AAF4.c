/* func_8000AAF4: returns a 16-bit value for an id and a costume, which the C does not show as parameters: the caller's
 * a0 and a1 reach func_8000B530 and func_8000A690 unchanged. What the value stands for is not known.
 * - While the records are loaded (D_80047E90 is not 0): byte 0x4B of the costume's record is k, and the value is the
 *   s16 at 0x800F50D0 + k * 12. That is a table in overlay 1's data (58 entries of 12 bytes from 0x800F50CC), written
 *   here as an offset from an overlay 4 name at a lower address. Its s16 is 0x16 + k for every k of 0 to 57.
 * - Else: the first byte of the 0x114-byte record at D_80097FE0 that func_8000A690 finds. */
#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares them, with the types of their PC definitions */
extern u8 *func_8000B530(void);
extern s32 func_8000A690(void);
extern s32 D_80047E90;
#endif
extern u8 D_80097FE0[];
#ifndef TARGET_PC /* in the PC program this name is a function of overlay 4: see below */
extern u8 func_800F4BAC[];
#endif

#ifdef TARGET_PC
/* PC: three differences from the N64 function.
 * - The N64 function takes no parameters: its caller's a0 and a1 reach func_8000B530 and func_8000A690 unchanged, as
 *   their two arguments (no instruction before either jal writes a0 or a1). The PC takes them and passes them on.
 * - func_8000B530 returns nothing on the N64 and leaves an address in v0; its PC version returns it.
 * - The N64 reads an s16 of overlay 1's data at func_800F4BAC + 0x524 + k * 12 (0x800F50D0 + k * 12), k being the
 *   byte at offset 0x4B from the address that func_8000B530 leaves in v0. In the PC program the table's address
 *   holds compiled code of overlay 4. The s16
 *   of each of the table's 58 entries is 0x16 + k (ROM 0x72A80 + k * 12, k = 0 to 57), so the PC computes it. For a
 *   larger k the N64 would read other data of overlay 1 (at k = 58 the s16 is 0x0405), and the PC stops with a
 *   message there. */
s32 func_8000AAF4(s32 a, s32 b) {
    u8 k;

    if (D_80047E90 != NULL) {
        k = func_8000B530(a, b)[0x4B];
        if (k >= 58) {
            port_fatal("func_8000AAF4: index %d is past the 58 entries of overlay 1's table", k);
        }
        return 0x16 + k;
    }
    return *(s8 *)(D_80097FE0 + func_8000A690(a, b) * 0x114);
}
#else
s32 func_8000AAF4(void) {
    if (D_80047E90 != 0) {
        return *(s16 *)(func_800F4BAC + 0x524 + func_8000B530()[0x4B] * 12);
    }
    return *(s8 *)(D_80097FE0 + func_8000A690() * 0x114);
}
#endif
