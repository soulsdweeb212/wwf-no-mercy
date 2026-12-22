#include "common.h"

extern u8 D_80090B90[];
#ifdef TARGET_PC
/* PC: the byte that this function sets is D_800A9350 (sb at 0x800A9350), as func_800E4540_ovl1 names it; the N64 code
 * names it D_800A8BD5 + 0x77B, a place behind the end of D_800A8980. D_80090B94 is the s32 at +4 of D_80090B90, whose
 * whole 0x10F4 bytes overlay 4 uses (docs/port.md, "Names inside other objects"). */
extern u8 D_800A9350;
#define D_80090B94 (*(s32 *)(D_80090B90 + 4))
#else
extern u8 D_800A8BD5[];
#endif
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
#ifdef TARGET_PC
    /* PC: the save image keeps the N64's byte order (its bit stream has none of its own, and the run's 16-bit numbers
     * at +0x6D5C are big-endian too: func_800ECFFC_ovl1), so the word is read big-endian, as func_800E4540_ovl1
     * writes it. The two stores use the names of func_800E4540_ovl1 (see above). */
    s32 b = (s32)READ_BE32(p + 0x6B84);

    D_800A9350 = a;
    D_80090B94 = b;
#else
    s32 b = *(s32 *)(p + 0x6B84);

    D_800A8BD5[0x77B] = a;
    *(s32 *)(D_80090B90 + 4) = b;
#endif
}
