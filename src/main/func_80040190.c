/* @header
 * func_80040190
 * VRAM 0x80040190 | ROM 0x40D90 | size 0xEC
 * asm: asm/nonmatchings/main/func_80040190.s
 */
/* func_80040190: f32 -> s64, truncating toward zero: libgcc's __fixsfdi (name inferred; Revenge's twin has that name), one of the hand-written 64-bit
 * helpers. Float in f12, result in v0:v1 (high:low). The float is stored on the stack and loaded back as an integer (8 bytes of stack for that; the
 * nop between swc1 and lw is not a hazard rule of this CPU; KMC's `as` does not add it, so it stood in the source), all the work is integer.
 * Steps: exponent below 127 (|x| < 1, zero, denormals): 0. Exponent - 127 >= 64 (|x| >= 2^64, infinities, NaN): 0x8000000000000000, whatever the sign.
 * Otherwise the 24-bit significand (hidden 1 put in) is shifted into place: right by 23 - e for e < 23, not at all for e = 23, left by e - 23 above;
 * a set sign bit negates v0:v1 at the end (~, + 1 with carry).
 * A ROM bug, kept: for e = 55..63 (2^55 <= |x| < 2^64), where the shift is 32..40, the code clears the low word and then shifts v0 right by e - 55,
 * but v0 still holds whatever the CALLER left in it; it should be the significand (v1) shifted LEFT by that count into v0. Two things are wrong: srlv for
 * sllv, and v0 is never loaded from v1 (the shorter shifts do `addu v0, v1, zero` first). The result is that stale value, so even -2^63 comes out wrong.
 * (Values of 2^63 and more do not fit in a s64 anyway.)
 * Dead code: no jal, j or address word for it in the whole ROM, no lui/addiu pair in main or the overlays' code. So the bug never shows.
 * Registers: v0, v1, a0, t9 and, on some paths, a2 and a3; HI/LO and the FPU's control register stay.
 * Why not C: the stale v0, and the stack slot of 8 bytes with the result registers used as scratch; libgcc's C version (2.7.2) builds it from __fixunssfdi
 * with FP arithmetic. */
#ifdef NON_MATCHING
#include "common.h"

/* What the caller left in v0 ($2): the bug below reads it. Only right as long as the compiler does not use v0 before this (checked with KMC gcc). */
static inline u32 callersV0(void) {
    u32 v;
    __asm__ __volatile__("move %0, $2" : "=r"(v));
    return v;
}

/* __fixsfdi (inferred): (s64)x. */
s64 func_80040190(f32 x) {
    u32 stale = callersV0();
    union { f32 f; u32 u; } bits;
    u32 e, sig, hi, lo, shift;

    bits.f = x;
    e = (bits.u >> 23) & 0xFF;
    if (e < 127) {
        return 0;                                   /* |x| < 1 */
    }
    e -= 127;                                       /* x = +-1.fraction * 2^e */
    if (e >= 64) {
        return (s64)((u64)0x80000000 << 32);        /* too big, infinite or NaN */
    }
    sig = (bits.u & 0x7FFFFF) | 0x800000;           /* 24 bits with the hidden 1 */
    if (e < 23) {
        hi = 0;
        lo = sig >> (23 - e);                       /* drops the fraction */
    } else if (e == 23) {
        hi = 0;
        lo = sig;
    } else {
        shift = e - 23;                             /* 1..40 */
        if (shift < 32) {
            hi = sig >> (32 - shift);
            lo = sig << shift;
        } else {
            lo = 0;
            hi = stale >> (shift - 32);             /* BUG in the ROM: meant sig << (shift - 32) */
        }
    }
    if (bits.u & 0x80000000) {                      /* negate hi:lo */
        lo = ~lo + 1;
        hi = ~hi + (lo == 0);
    }
    return (s64)(((u64)hi << 32) | lo);
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl func_80040190\n"
    ".ent func_80040190\n"
    "func_80040190:\n"
    "addiu $sp, $sp, -0x8\n"
    "swc1 $f12, 0x0($sp)\n"
    "nop\n"
    "lw $a0, 0x0($sp)\n"
    "addiu $sp, $sp, 0x8\n"
    "addu $v1, $a0, $zero\n"
    "srl $a0, $a0, 23\n"
    "andi $a0, $a0, 0xFF\n"
    "sltiu $t9, $a0, 0x7F\n"
    "bnez $t9, .L80040270\n"
    "addiu $a0, $a0, -0x7F\n"
    "sltiu $t9, $a0, 0x40\n"
    "beqz $t9, .L80040264\n"
    "nop\n"
    "addu $a2, $v1, $zero\n"
    "lui $t9, (0x7FFFFF >> 16)\n"
    "ori $t9, $t9, (0x7FFFFF & 0xFFFF)\n"
    "and $v1, $v1, $t9\n"
    "lui $t9, (0x800000 >> 16)\n"
    "or $v1, $v1, $t9\n"
    "sltiu $t9, $a0, 0x17\n"
    "bnez $t9, .L80040228\n"
    "addiu $a0, $a0, -0x17\n"
    "beqz $a0, .L80040230\n"
    "nop\n"
    "addu $a3, $a0, $zero\n"
    "sltiu $t9, $a0, 0x20\n"
    "bnez $t9, .L80040210\n"
    "addiu $a0, $a0, -0x20\n"
    "xor $v1, $v1, $v1\n"
    "j .L80040234\n"
    "srlv $v0, $v0, $a0\n"
    ".L80040210:\n"
    "negu $a0, $a0\n"
    "addu $v0, $v1, $zero\n"
    "srlv $v0, $v0, $a0\n"
    "addu $a0, $a3, $zero\n"
    "j .L80040234\n"
    "sllv $v1, $v1, $a0\n"
    ".L80040228:\n"
    "negu $a0, $a0\n"
    "srlv $v1, $v1, $a0\n"
    ".L80040230:\n"
    "xor $v0, $v0, $v0\n"
    ".L80040234:\n"
    "lui $t9, (0x80000000 >> 16)\n"
    "and $t9, $t9, $a2\n"
    "beqz $t9, .L8004025C\n"
    "nop\n"
    "addiu $a2, $zero, -0x1\n"
    "xor $v1, $v1, $a2\n"
    "xor $v0, $v0, $a2\n"
    "addiu $v1, $v1, 0x1\n"
    "sltiu $t9, $v1, 0x1\n"
    "addu $v0, $v0, $t9\n"
    ".L8004025C:\n"
    "jr $ra\n"
    "nop\n"
    ".L80040264:\n"
    "addiu $v1, $zero, 0x0\n"
    "jr $ra\n"
    "lui $v0, (0x80000000 >> 16)\n"
    ".L80040270:\n"
    "xor $v0, $v0, $v0\n"
    "jr $ra\n"
    "xor $v1, $v1, $v1\n"
    "nop\n"
    ".end func_80040190\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
