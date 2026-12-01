/* @header
 * func_8003FFC0
 * VRAM 0x8003FFC0 | ROM 0x40BC0 | size 0x164
 * asm: asm/nonmatchings/main/func_8003FFC0.s
 */
/* func_8003FFC0: TWO routines of the hand-written 64-bit helpers, which build.json keeps as one function (probably because nothing calls the second):
 *   0x8003FFC0 (0xA8 bytes, then two nops): libgcc's __divdi3 (name inferred), signed 64-bit division a / b;
 *   0x80040070 (0xB4 bytes, then three nops): libgcc's __moddi3 (name inferred), signed 64-bit remainder a % b.
 * Word by word they are Revenge's __divdi3 and __moddi3 (call targets aside). a in a0:a1, b in a2:a3 (high:low), result in v0:v1; the result is truncated
 * toward zero and the remainder has the sign of a, as in C99.
 * Division: v1 = sign of a.hi ^ b.hi; both operands are made positive (~x, + 1 with carry; INT64_MIN stays 0x8000000000000000 and is then taken as
 * 2^63). If the quotient is not negative it branches (beqz, not a call) to __udivdi3, which returns to our caller. Otherwise it picks the worker itself
 * as __udivdi3 does (b.hi == 0: func_8003FEF4, else func_8003FDF8) and negates the quotient.
 * Remainder: the same with the sign of a alone and __umoddi3; for a negative dividend the remainder is taken from t1 (func_8003FEF4) or a0:a1
 * (func_8003FDF8) and negated. The sign of b does not matter.
 * Both keep ra in t5 over the jal (no stack); the workers do not touch t5.
 * Edge cases: b == 0 -> `break 7` in func_8003FEF4. INT64_MIN / -1 = INT64_MIN, no trap (2^63 / 1 with a positive sign); INT64_MIN % -1 = 0. A 0 quotient or
 * remainder is negated to 0. The bug of func_8003FDF8 shows through: |b| >= 2^32 and |a| == |b| << k (k >= 1) gives +-(2^k - 1) and a remainder of +-|b|.
 * Callers (the whole ROM searched for jal, j, address words, and main and the overlays' code for lui/addiu pairs): lldiv (n / d) for the division,
 * none for the remainder (lldiv computes n - d * quot). The one other word that looks like a j (to 0x8003FFC0, at ROM 0x91E5F0) lies in the asset area
 * behind the overlays, in packed records (the records around it have A000 FFF0, E000 FFF0, 3000 FFF0 in that place). lldiv's only caller is _Litob, with
 * a positive value and base 8, 10 or 16: in this game it always takes the branch to __udivdi3.
 * Registers: v0, v1, a0..a3, t0, t1, t2, t5, t9, HI, LO. Nops: delay slots, and the padding between and after the two routines.
 * Why not C: the return address in t5, the branch into __udivdi3 / __umoddi3, the results in t1 / a0:a1. */
#ifdef NON_MATCHING
#include "common.h"

/* x made positive; INT64_MIN stays 0x8000000000000000 (2^63 as unsigned). */
static inline u64 magnitude(s64 x) {
    return (x < 0) ? -(u64)x : (u64)x;
}

/* __divdi3 (inferred): a / b. The u64 '/' is a call of __udivdi3. */
s64 func_8003FFC0(s64 a, s64 b) {
    s32 negative = (s32)((u32)((u64)a >> 32) ^ (u32)((u64)b >> 32)) < 0;
    u64 q = magnitude(a) / magnitude(b);

    return negative ? -(s64)q : (s64)q;
}

/* 0x80040070, __moddi3 (inferred): a % b, with the sign of a. The u64 '%' is a call of __umoddi3. */
s64 func_80040070(s64 a, s64 b) {
    u64 rem = magnitude(a) % magnitude(b);

    return (a < 0) ? -(s64)rem : (s64)rem;
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl func_8003FFC0\n"
    ".ent func_8003FFC0\n"
    "func_8003FFC0:\n"
    "lui $t0, (0x80000000 >> 16)\n"
    "addu $v1, $a0, $zero\n"
    "xor $v1, $v1, $a2\n"
    "and $t9, $t0, $a0\n"
    "beqz $t9, .L8003FFF0\n"
    "nop\n"
    "addiu $t1, $zero, -0x1\n"
    "xor $a1, $a1, $t1\n"
    "xor $a0, $a0, $t1\n"
    "addiu $a1, $a1, 0x1\n"
    "sltiu $t9, $a1, 0x1\n"
    "addu $a0, $a0, $t9\n"
    ".L8003FFF0:\n"
    "and $t9, $t0, $a2\n"
    "beqz $t9, .L80040014\n"
    "nop\n"
    "addiu $t1, $zero, -0x1\n"
    "xor $a3, $a3, $t1\n"
    "xor $a2, $a2, $t1\n"
    "addiu $a3, $a3, 0x1\n"
    "sltiu $t9, $a3, 0x1\n"
    "addu $a2, $a2, $t9\n"
    ".L80040014:\n"
    "and $v1, $v1, $t0\n"
    ".word 0x10600045 /* beqz __udivdi3: target outside this function */\n"
    "nop\n"
    "bnez $a2, .L8004003C\n"
    "nop\n"
    "addu $t5, $ra, $zero\n"
    "jal func_8003FEF4\n"
    "nop\n"
    "j .L8004004C\n"
    "addu $ra, $t5, $zero\n"
    ".L8004003C:\n"
    "addu $t5, $ra, $zero\n"
    "jal func_8003FDF8\n"
    "nop\n"
    "addu $ra, $t5, $zero\n"
    ".L8004004C:\n"
    "addiu $a3, $zero, -0x1\n"
    "xor $v1, $v1, $a3\n"
    "xor $v0, $v0, $a3\n"
    "addiu $v1, $v1, 0x1\n"
    "sltiu $t9, $v1, 0x1\n"
    "jr $ra\n"
    "addu $v0, $v0, $t9\n"
    "nop\n"
    "nop\n"
    "lui $t0, (0x80000000 >> 16)\n"
    "addu $v1, $a0, $zero\n"
    "and $t9, $t0, $a0\n"
    "beqz $t9, .L8004009C\n"
    "nop\n"
    "addiu $t1, $zero, -0x1\n"
    "xor $a1, $a1, $t1\n"
    "xor $a0, $a0, $t1\n"
    "addiu $a1, $a1, 0x1\n"
    "sltiu $t9, $a1, 0x1\n"
    "addu $a0, $a0, $t9\n"
    ".L8004009C:\n"
    "and $t9, $t0, $a2\n"
    "beqz $t9, .L800400C0\n"
    "nop\n"
    "addiu $t1, $zero, -0x1\n"
    "xor $a3, $a3, $t1\n"
    "xor $a2, $a2, $t1\n"
    "addiu $a3, $a3, 0x1\n"
    "sltiu $t9, $a3, 0x1\n"
    "addu $a2, $a2, $t9\n"
    ".L800400C0:\n"
    "and $v1, $v1, $t0\n"
    ".word 0x10600022 /* beqz __umoddi3: target outside this function */\n"
    "nop\n"
    "bnez $a2, .L800400F0\n"
    "nop\n"
    "addu $t5, $ra, $zero\n"
    "jal func_8003FEF4\n"
    "nop\n"
    "addu $ra, $t5, $zero\n"
    "addu $v1, $t1, $zero\n"
    "j .L80040108\n"
    "xor $v0, $v0, $v0\n"
    ".L800400F0:\n"
    "addu $t5, $ra, $zero\n"
    "jal func_8003FDF8\n"
    "nop\n"
    "addu $ra, $t5, $zero\n"
    "addu $v1, $a1, $zero\n"
    "addu $v0, $a0, $zero\n"
    ".L80040108:\n"
    "addiu $a3, $zero, -0x1\n"
    "xor $v1, $v1, $a3\n"
    "xor $v0, $v0, $a3\n"
    "addiu $v1, $v1, 0x1\n"
    "sltiu $t9, $v1, 0x1\n"
    "jr $ra\n"
    "addu $v0, $v0, $t9\n"
    "nop\n"
    "nop\n"
    "nop\n"
    ".end func_8003FFC0\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
