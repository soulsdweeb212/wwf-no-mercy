#include "common.h"

extern u8 D_80090B90[];
extern u8 D_800A8BD5[];
extern u8 *D_800F6134;

/* func_800E451C_ovl1 - name: loadBlock6B83()
 *
 * Unpacks the byte at +0x6B83 of the save image into D_800A9350 and the word at +0x6B84 into D_80090B94 (a number of
 * up to 99999990, inferred: the total of points); saveBlock6B83 (func_800E4540_ovl1) is the other way.
 *
 * Terms:
 *   save image   the 0x7170 bytes at D_800F6134 that go to the flash in chunks (func_80004EE8). Most of it is a bit
 *                stream (readBits, func_80008350; writeBits, func_800082A8) or single bytes; this word is its one
 *                32-bit number (inferred from the image's other writers). saveRun (func_800ECFFC_ovl1) also keeps
 *                16-bit numbers in its block at +0x6D5C.
 *
 * Worth knowing:
 *   - The code names D_800A9350 as D_800A8BD5 + 0x77B and D_80090B94 as D_80090B90 + 4.
 */
void func_800E451C_ovl1(void) {
    u8 *p = D_800F6134;
    u8 a = p[0x6B83];
    s32 b = *(s32 *)(p + 0x6B84);

    D_800A8BD5[0x77B] = a;
    *(s32 *)(D_80090B90 + 4) = b;
}
