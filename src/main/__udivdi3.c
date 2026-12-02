/* @header
 * __udivdi3
 * VRAM 0x80040130 | ROM 0x40D30 | size 0x18
 * asm: asm/nonmatchings/main/__udivdi3.s
 * Originally func_80040130 (its address name in decompdecomp's split assembly); the name __udivdi3 comes from decompdecomp's symbol list.
 */
/* __udivdi3: unsigned 64-bit division n / d, libgcc's entry for a u64 '/' (the name comes from the symbol list, and the compiler's calls fit it). n in
 * a0:a1, d in a2:a3 (high:low), quotient in v0:v1. It only picks the worker by the divisor's high word: 0 -> func_8003FEF4 (64 by 32 bits), otherwise
 * func_8003FDF8 (shift and subtract). Both are tail jumps (j), so the worker returns straight to our caller; no stack, no register of its own.
 * Edge cases are the workers': d == 0 -> `break 7`; n == d << k with d >= 2^32, k >= 1 -> 2^k - 1 (the bug in func_8003FDF8).
 * Callers (jal, the whole ROM searched): __osInitialize_common (D_80054AF0 * 3 / 4, 62500000 -> 46875000), _Litob (ullval / base), overlay 1's
 * func_800DA494_ovl1 (func_80037890() * 64 / 3000) and func_800DA4DC_ovl1 (/ 0x411A); and func_8003FFC0 branches here (beqz, so the target must stay
 * within a branch's reach of it) when the quotient is not negative. The compiled callers are all u64 '/' in the C of this project, and all their
 * divisors are below 2^32. Two nops of padding follow.
 * Why not C: KMC gcc makes a frame and two jal's of it (it has no tail calls). */
#ifdef NON_MATCHING
#include "common.h"

/* The two workers: dividend in a0:a1, divisor in a2:a3 (high:low), quotient in v0:v1, like any u64 function. */
u64 func_8003FEF4(u32 nHi, u32 nLo, u32 dHi, u32 dLo);  /* divisor < 2^32 */
u64 func_8003FDF8(u32 nHi, u32 nLo, u32 dHi, u32 dLo);  /* divisor >= 2^32 */

u64 __udivdi3(u64 n, u64 d) {
    u32 dHi = (u32)(d >> 32);

    if (dHi == 0) {
        return func_8003FEF4((u32)(n >> 32), (u32)n, dHi, (u32)d);
    }
    return func_8003FDF8((u32)(n >> 32), (u32)n, dHi, (u32)d);
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl __udivdi3\n"
    ".ent __udivdi3\n"
    "__udivdi3:\n"
    "bnez $a2, .L80040140\n"
    "nop\n"
    "j func_8003FEF4\n"
    "nop\n"
    ".L80040140:\n"
    "j func_8003FDF8\n"
    "nop\n"
    "nop\n"
    "nop\n"
    ".end __udivdi3\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
