/* @header
 * func_8003FDF8
 * VRAM 0x8003FDF8 | ROM 0x409F8 | size 0xFC
 * asm: asm/nonmatchings/main/func_8003FDF8.s
 */
/* func_8003FDF8: worker of the hand-written 64-bit division helpers (no name known; Revenge's twin is func_80028528): the path for divisors of 2^32
 * and more. In: dividend a0:a1, divisor a2:a3 (high:low, a2 != 0 in every caller). Out: quotient in v0:v1 (v0 always 0, such a quotient fits in 32
 * bits) and, outside the C convention, the remainder in a0:a1.
 * Steps: divisor > dividend: 0, a0:a1 untouched. Equal: quotient 1, a0:a1 = 0. Otherwise the divisor is shifted left, with a quotient bit (v0) shifted
 * along, while the shifted divisor stays strictly below the dividend and until its bit 63 is set; a shift that is not strictly below is undone. Then
 * restoring division: subtract the divisor and set the bit in v1 if it fits, shift both right, until the bit has fallen out of v0.
 * A ROM bug, kept: the comparison after the shift is "strictly below", so a shift that makes the divisor EQUAL to the dividend is undone as well. When
 * dividend == divisor << k for some k >= 1 the top quotient bit is therefore lost: quotient 2^k - 1 and remainder = divisor instead of 2^k and 0
 * (2^33 / 2^32 = 1 remainder 2^32; 0x30000000000 / 0x300000000 = 0xFF). All other tested pairs with a2 != 0 give the exact quotient and remainder
 * (test: 9000 random and edge pairs, the bug pairs exactly those of that form; the same algorithm with 2- to 6-bit words: every pair; 58 million random
 * pairs with 32-bit words). When the divisor has no bit set (0) the first loop never ends: bit 63 never gets set and 0 stays below the dividend
 * (a dividend of 0 is "equal": 1 remainder 0). With a2 == 0 the bit in v0 can overflow 32 bits (quotient
 * of 2^32 or more): the result is wrong. No caller does either, they all test a2 first.
 * Callers (j or jal, the whole ROM searched; all hand-written): __udivdi3 (tail jump), __umoddi3 (takes a0:a1), func_8003FFC0 twice (quotient for a
 * negative s64 division, a0:a1 for the modulo at 0x80040070). Every compiled call in this game has a divisor below 2^32 (_Litob and lldiv 8, 10 or
 * 16; __osInitialize_common 4; func_800DA494_ovl1 3000; func_800DA4DC_ovl1 0x411A), so by reading this path is never taken.
 * Registers: v0, v1, t9; a0:a1 unless divisor > dividend; t0, a2, a3 when divisor < dividend; t1..t5 stay (the callers keep their return address in
 * t5). No stack, no HI/LO.
 * Nops: all branch delay slots; nothing is a hazard here.
 * Why not C: the second result in a0:a1 and the empty delay slots. */
#ifdef NON_MATCHING
#include "common.h"

/* Hands the remainder back in a0:a1 ($4:$5), outside the C convention: __umoddi3 and the modulo in func_8003FFC0 read them straight after the call.
 * One statement, so that neither input can sit in the register the other move writes; it must be the last thing before the return. */
static inline void returnInA0A1(u32 hi, u32 lo) {
    __asm__ __volatile__("move $4, %0\n\tmove $5, %1" : : "r"(hi), "r"(lo) : "$4", "$5");
}

/* Unsigned 64-bit / 64-bit division by shift and subtract, for divisors >= 2^32. */
u64 func_8003FDF8(u32 nHi, u32 nLo, u32 dHi, u32 dLo) {
    u64 n = ((u64)nHi << 32) | nLo;     /* a0:a1; what is left of it is the remainder */
    u64 d = ((u64)dHi << 32) | dLo;     /* a2:a3 */
    u32 q = 0;                          /* v1 */
    u32 bit;                            /* v0: the quotient bit the shifted d stands for */

    if (n > d) {
        /* Shift d up while it stays strictly below n. The undo also fires when d << k == n (the bug described above). */
        bit = 1;
        while (!(d >> 63)) {
            d <<= 1;
            if (d >= n) {
                d >>= 1;
                break;
            }
            bit <<= 1;
        }

        /* Restoring division from that bit down to bit 0. */
        do {
            if (d <= n) {
                n -= d;
                q |= bit;
            }
            d >>= 1;
            bit >>= 1;
        } while (bit != 0);
    } else if (n == d) {
        n = 0;
        q = 1;
    }                                   /* else n < d: quotient 0, remainder n */

    returnInA0A1((u32)(n >> 32), (u32)n);
    return q;                           /* v0 = 0, v1 = q */
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl func_8003FDF8\n"
    ".ent func_8003FDF8\n"
    "func_8003FDF8:\n"
    "xor $v1, $v1, $v1\n"
    "sltu $t9, $a2, $a0\n"
    "bnez $t9, .L8003FE40\n"
    "nop\n"
    "bne $a0, $a2, .L8003FE38\n"
    "nop\n"
    "sltu $t9, $a3, $a1\n"
    "bnez $t9, .L8003FE40\n"
    "nop\n"
    "bne $a1, $a3, .L8003FE38\n"
    "nop\n"
    "xor $a1, $a1, $a1\n"
    "xor $a0, $a0, $a0\n"
    "addiu $v1, $zero, 0x1\n"
    "jr $ra\n"
    "xor $v0, $v0, $v0\n"
    ".L8003FE38:\n"
    "jr $ra\n"
    "xor $v0, $v0, $v0\n"
    ".L8003FE40:\n"
    "addiu $v0, $zero, 0x1\n"
    "lui $t0, (0x80000000 >> 16)\n"
    ".L8003FE48:\n"
    "and $t9, $a2, $t0\n"
    "bnez $t9, .L8003FE9C\n"
    "nop\n"
    "srl $t9, $a3, 31\n"
    "sll $a2, $a2, 1\n"
    "or $a2, $a2, $t9\n"
    "sll $a3, $a3, 1\n"
    "sltu $t9, $a2, $a0\n"
    "bnez $t9, .L8003FE84\n"
    "nop\n"
    "bne $a0, $a2, .L8003FE8C\n"
    "nop\n"
    "sltu $t9, $a3, $a1\n"
    "beqz $t9, .L8003FE8C\n"
    "nop\n"
    ".L8003FE84:\n"
    "j .L8003FE48\n"
    "sll $v0, $v0, 1\n"
    ".L8003FE8C:\n"
    "sll $t9, $a2, 31\n"
    "srl $a3, $a3, 1\n"
    "or $a3, $a3, $t9\n"
    "srl $a2, $a2, 1\n"
    ".L8003FE9C:\n"
    "sltu $t9, $a2, $a0\n"
    "bnez $t9, .L8003FEBC\n"
    "nop\n"
    "bne $a0, $a2, .L8003FED0\n"
    "nop\n"
    "sltu $t9, $a1, $a3\n"
    "bnez $t9, .L8003FED0\n"
    "nop\n"
    ".L8003FEBC:\n"
    "sltu $t9, $a1, $a3\n"
    "subu $a1, $a1, $a3\n"
    "subu $a0, $a0, $a2\n"
    "subu $a0, $a0, $t9\n"
    "or $v1, $v1, $v0\n"
    ".L8003FED0:\n"
    "sll $t9, $a2, 31\n"
    "srl $a3, $a3, 1\n"
    "or $a3, $a3, $t9\n"
    "srl $a2, $a2, 1\n"
    "srl $v0, $v0, 1\n"
    "bnez $v0, .L8003FE9C\n"
    "nop\n"
    "jr $ra\n"
    "xor $v0, $v0, $v0\n"
    ".end func_8003FDF8\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
