/* @header
 * func_8003FEF4
 * VRAM 0x8003FEF4 | ROM 0x40AF4 | size 0xC8
 * asm: asm/nonmatchings/main/func_8003FEF4.s
 */
/* func_8003FEF4: worker of the hand-written 64-bit division helpers (no name known; Revenge's twin is func_80028624): the path for divisors below
 * 2^32. In: dividend a0:a1 (high:low), divisor a3; a2, the divisor's high word, is never read (all callers test that it is 0). Out: 64-bit quotient in
 * v0:v1 and, outside the C convention, the 32-bit remainder in t1 (a0 = 0, a1 = the dividend of the last divu).
 * Steps, with 32-bit divu / multu only: quotient high word t2 = a0 / a3, a0 = a0 % a3; now a0 < a3 and a0:a1 stays to be divided. While a0 != 0: copy
 * a0:a1 and the divisor, shift both right together until the copy's high word is 0, divide its low word by (shifted divisor + 1), which can only be too
 * small, add that to t2:t0 (with carry; the addu of v0, set to 0 just before, does nothing) and subtract estimate * a3 from a0:a1 (with borrow). At the
 * end a1 / a3 is added (with carry) and t1 = a1 % a3. Neither carry can ever be 1: after the first divu a0 < a3, so what is left of the quotient is
 * below 2^32 and t0 does not wrap (the model without the two carries passes the same tests).
 * The estimate is at least 1 each time (the copy's low word has its top bit set, the shifted divisor + 1 is at most 2^(32 - shift)), so the loop ends;
 * at most 7 passes were seen (0x7FFFFFFFFFFFFFFF / 0x80000000; 12000 pairs, and 72 million on a native transcription of the asm).
 * Divisor 0: `break 7` at 0x8003FF00, the MIPS code for a division by zero (the divu before it has no effect); the two later `break 7` (after the divu
 * by t1, after the last divu) are never reached: t1 was shifted at least once before the +1, and a3 was tested at the top.
 * Callers (j or jal, the whole ROM searched; all hand-written): __udivdi3 (tail jump), __umoddi3 (takes t1), func_8003FFC0 twice (quotient for a negative
 * s64 division, t1 for the modulo at 0x80040070). ldiv.c and func_8003FBE0.c only have unused declarations of it (and of func_8003FDF8). Two words of
 * overlay 3's data look like a j to it (ROM 0xF4ED8, 0xF4F5C): 0x0800 and 0xFFBD are two fields of a table of 22-byte records, not code.
 * Registers: v0, v1, a0, a1, t0, t1, t2, t9, HI, LO; a2, a3 and t3..t5 stay (the callers keep their return address in t5). No stack.
 * Nops: branch delay slots, one word of padding at the end (0x8003FFBC), and one before the multu at 0x8003FF6C: no HI/LO rule asks for it (the last
 * mflo is at 0x8003FF50). KMC's `as` puts such a nop before a multiply that comes first after a label, a branch or a call (its "vr4300 mulmul fix", off
 * with as -V; tested, also with compiled C), but not in straight-line code as here: probably it was written in the source, or the source had a label there.
 * With it (or with a label) in the source, all other nops and the divu / bnez / break groups come from `as` (the divu d, s, t macro): the source without
 * them assembles to all 50 words (tested).
 * Checked: exact quotient and remainder in all 12000 tested pairs, in the 72 million native ones, and (transcription) for every pair with 2- to 7-bit words.
 * Why not C: the second result in t1 and the free use of registers. (The divu / bnez / break 7 groups are what KMC gcc generates for a division too,
 * but the rest of its code for this model is different: tried.) */
#ifdef NON_MATCHING
#include "common.h"

/* Hands the remainder back in t1 ($9), outside the C convention: __umoddi3 and the modulo in func_8003FFC0 read it straight after the call. It must be
 * the last thing before the return. */
static inline void returnInT1(u32 rem) {
    __asm__ __volatile__("move $9, %0" : : "r"(rem) : "$9");
}

/* Unsigned 64-bit / 32-bit division with 32-bit divu and multu only; dHi is not read. */
u64 func_8003FEF4(u32 nHi, u32 nLo, u32 dHi, u32 d) {
    u32 qHi = nHi / d;                  /* t2; d == 0 traps here (break 7) */
    u32 qLo = 0;                        /* t0 */
    u32 rHi = nHi % d;                  /* rHi:nLo is what is left to divide, rHi < d */
    u32 q;
    u32 rem;

    while (rHi != 0) {
        u32 hi = rHi;
        u32 lo = nLo;
        u32 dd = d;
        u32 est;
        u64 prod;
        u32 borrow;

        do {                            /* the top 32 significant bits of rHi:nLo, and d shifted by the same count */
            lo = (lo >> 1) | (hi << 31);
            hi >>= 1;
            dd >>= 1;
        } while (hi != 0);
        est = lo / (dd + 1);            /* never too large, never 0 */

        qLo += est;                     /* qHi:qLo += est */
        qHi += (qLo < est);

        prod = (u64)est * d;            /* rHi:nLo -= est * d */
        borrow = nLo < (u32)prod;
        nLo -= (u32)prod;
        rHi = rHi - (u32)(prod >> 32) - borrow;
    }

    q = nLo / d;                        /* the rest fits in 32 bits */
    rem = nLo % d;
    q += qLo;
    qHi += (q < qLo);
    returnInT1(rem);
    return ((u64)qHi << 32) | q;
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl func_8003FEF4\n"
    ".ent func_8003FEF4\n"
    "func_8003FEF4:\n"
    "divu $zero, $a0, $a3\n"
    "bnez $a3, .L8003FF04\n"
    "nop\n"
    "break 7\n"
    ".L8003FF04:\n"
    "mflo $t2\n"
    "mfhi $a0\n"
    "xor $t0, $t0, $t0\n"
    ".L8003FF10:\n"
    "beqz $a0, .L8003FF8C\n"
    "nop\n"
    "addu $v1, $a1, $zero\n"
    "addu $v0, $a0, $zero\n"
    "addu $t1, $a3, $zero\n"
    ".L8003FF24:\n"
    "sll $t9, $v0, 31\n"
    "srl $v1, $v1, 1\n"
    "or $v1, $v1, $t9\n"
    "srl $v0, $v0, 1\n"
    "bnez $v0, .L8003FF24\n"
    "srl $t1, $t1, 1\n"
    "addiu $t1, $t1, 0x1\n"
    "divu $zero, $v1, $t1\n"
    "bnez $t1, .L8003FF50\n"
    "nop\n"
    "break 7\n"
    ".L8003FF50:\n"
    "mflo $v1\n"
    "xor $v0, $v0, $v0\n"
    "addu $t0, $t0, $v1\n"
    "sltu $t9, $t0, $v1\n"
    "addu $t2, $t2, $v0\n"
    "addu $t2, $t2, $t9\n"
    "nop\n"
    "multu $v1, $a3\n"
    "mflo $v1\n"
    "mfhi $v0\n"
    "sltu $t9, $a1, $v1\n"
    "subu $a1, $a1, $v1\n"
    "subu $a0, $a0, $v0\n"
    "j .L8003FF10\n"
    "subu $a0, $a0, $t9\n"
    ".L8003FF8C:\n"
    "divu $zero, $a1, $a3\n"
    "bnez $a3, .L8003FF9C\n"
    "nop\n"
    "break 7\n"
    ".L8003FF9C:\n"
    "mflo $v1\n"
    "mfhi $t1\n"
    "xor $v0, $v0, $v0\n"
    "addu $v1, $v1, $t0\n"
    "sltu $t9, $v1, $t0\n"
    "addu $v0, $v0, $t2\n"
    "jr $ra\n"
    "addu $v0, $v0, $t9\n"
    "nop\n"
    ".end func_8003FEF4\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
