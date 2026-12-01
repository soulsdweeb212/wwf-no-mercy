/* @header
 * func_8003FDC4
 * VRAM 0x8003FDC4 | ROM 0x409C4 | size 0x34
 * asm: asm/nonmatchings/main/func_8003FDC4.s
 */
/* func_8003FDC4: a 64x64 -> 64 multiply in the shape of libgcc's __muldi3 (name inferred; Revenge's twin is unusedMuldi3), first of the run of
 * hand-written 64-bit helpers 0x8003FDC4..0x80040373. It returns in v0:v1 (high word in v0)
 *     a0 * a2  (all 64 bits)  +  (a1 * a2 + a0 * a3) << 32        (mod 2^64),
 * which is the product of a1:a0 and a3:a2 (written high:low), i.e. it takes a0 and a2 as the LOW words. The o32 big-endian convention used everywhere
 * else in this game (and by the division helpers next to it, which test the sign in a0 and the high word in a2) passes the HIGH word in a0 / a2, so
 * for an ordinary u64 argument pair the result is not the product: the 64-bit partial product is taken of the two high words, and a1 * a3, the product
 * of the two low words, is missing. The arguments are read low word first, the result is returned high word first; why is unknown.
 * Nothing calls it: no jal, j or address word for it anywhere in the ROM and no lui/addiu pair in main or the overlays' code. KMC gcc multiplies 64-bit
 * values inline (lldiv: multu, mult, mult). Dead code.
 * Registers: only v0, v1, t0, HI and LO change; no stack.
 * Nops: the R4000 family needs two instructions between a mflo / mfhi and the next multiply or divide. After the first mflo these are two nops, after
 * the second the addu and one nop; after the last pair (mflo, mfhi) it is the jr and its delay slot. No overflow or trap is possible.
 * The routine probably starts one word earlier (inferred): the nop at 0x8003FDC0, which the split leaves in lldiv's padding, is on a 16-byte boundary
 * (lldiv ends at 0x8003FDB8, so two nops of padding would do), and KMC's `as` puts a nop before a multiply that comes first after a label (its
 * "vr4300 mulmul fix", off with as -V). The ten instructions written without any nop assemble with the project's `as` to exactly the 14 words from
 * 0x8003FDC0 to 0x8003FDF7, for any label; with func_8003FDF8 and func_8003FEF4 behind it (not 16-byte aligned, so one object) to all 128 words up to
 * 0x8003FFBF (tested, jump targets aside; see func_8003FEF4 for its one nop). Nothing refers to 0x8003FDC0 either.
 * The asm() block below starts at 0x8003FDC4 and gets no such nop under this name; in an asm() block whose label starts with an underscore (__muldi3)
 * `as` puts one before every multu even under .set noreorder (tested), so after a rename compare the bytes again.
 * Why not C: KMC gcc, compiling this model or a plain u64 x * y (tried), uses mult for the two cross products and reads mfhi before mflo. */
#ifdef NON_MATCHING
#include "common.h"

/* Low 32 bits of a 32x32 product (the asm uses multu + mflo; signedness does not change them). */
static inline u32 mulLo(u32 a, u32 b) {
    return a * b;
}

/* x = a1:a0 and y = a3:a2 (high:low), so the two LOW words come first: not the o32 big-endian order. */
u64 func_8003FDC4(u32 xLo, u32 xHi, u32 yLo, u32 yHi) {
    u32 cross = mulLo(xHi, yLo) + mulLo(xLo, yHi);  /* only the low halves reach the result's high word */
    u64 full = (u64)xLo * yLo;                      /* multu: lo -> v1, hi -> v0 */

    return full + ((u64)cross << 32);               /* added to the high word only, no carry */
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl func_8003FDC4\n"
    ".ent func_8003FDC4\n"
    "func_8003FDC4:\n"
    "multu $a1, $a2\n"
    "mflo $t0\n"
    "nop\n"
    "nop\n"
    "multu $a0, $a3\n"
    "mflo $v1\n"
    "addu $t0, $t0, $v1\n"
    "nop\n"
    "multu $a0, $a2\n"
    "mflo $v1\n"
    "mfhi $v0\n"
    "jr $ra\n"
    "addu $v0, $v0, $t0\n"
    ".end func_8003FDC4\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
