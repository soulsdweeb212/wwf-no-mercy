/* @header
 * func_80040280
 * VRAM 0x80040280 | ROM 0x40E80 | size 0xF4
 * asm: asm/nonmatchings/main/func_80040280.s
 */
/* func_80040280: s64 -> f32: libgcc's __floatdisf (name inferred; Revenge's twin has that name), the last of the hand-written 64-bit helpers. Value in
 * a0:a1 (high:low), result in f0. The float is built as an integer, stored on the stack (8 bytes, only around the store) and loaded into f0.
 * Steps: 0 -> +0.0f at once. A negative value is negated (~, + 1 with carry) and a2 = 0x80000000; INT64_MIN stays 0x8000000000000000, which is then
 * right as a magnitude. The leading 1 is brought to bit 55 (bit 23 of the high word v1), one shift at a time: right while any of bits 24..31 of v1 is
 * set, else left until bit 23 is set; a0 is the biased exponent, 0xB6 = 127 + 55 to start with. Then the 23 bits below the leading 1 | exponent << 23 |
 * sign; the low word is dropped (so in the right-shift loop the low word's part has no effect).
 * So it TRUNCATES toward zero where a float conversion normally rounds to nearest: for |v| >= 2^24 the result can be one step too small in magnitude
 * (test: all 3000 values are the value cut to 24 bits, 800 of them not what rounding to nearest gives).
 * Every s64 is in range: no overflow, no denormal, no NaN, no FP exception (no FP arithmetic at all).
 * Callers (jal, the whole ROM searched): func_80011554 only, 9 calls (sums and smallest / largest of the s16 x, y, z of a list of 16-byte
 * entries, vertices inferred). Its counter is a s8 taken as a u32 (0: no call; up to 127; a negative one would mean about 2^32 entries), so |v| < 2^22
 * there and the conversion is exact: truncation does not matter.
 * Registers: v0, v1, a0, f0 and, for other values than 0, t9 and a2 (and a3 for negative ones). The nop after each sw is not a
 * hazard rule of this CPU; KMC's `as` does not add it, so it stood in the source.
 * Why not C: the caller-saved scratch and the stack slots; libgcc's C version (2.7.2) does it with FP arithmetic and rounds. KMC gcc calls
 * __floatdisf for (f32) of a s64 (tried); func_80011554.c calls func_80040280 by name. */
#ifdef NON_MATCHING
#include "common.h"

/* __floatdisf (inferred): (f32)v, truncated. */
f32 func_80040280(s64 v) {
    union { f32 f; u32 u; } out;
    u32 hi = (u32)((u64)v >> 32);
    u32 lo = (u32)v;
    u32 sign = 0;
    s32 exponent;

    if ((hi | lo) == 0) {
        out.u = 0;                                  /* +0.0f */
        return out.f;
    }
    if (hi & 0x80000000) {                          /* work on the magnitude */
        lo = ~lo + 1;
        hi = ~hi + (lo == 0);
        sign = 0x80000000;
    }
    exponent = 127 + 55;                            /* for a leading 1 at bit 55 = bit 23 of hi */
    if (hi & 0xFF000000) {
        do {
            lo = (lo >> 1) | (hi << 31);
            hi >>= 1;
            exponent++;
        } while (hi & 0xFF000000);
    } else {
        while (!(hi & 0x800000)) {
            hi = (hi << 1) | (lo >> 31);
            lo <<= 1;
            exponent--;
        }
    }
    out.u = (hi & 0x7FFFFF) | ((u32)exponent << 23) | sign;     /* lo is dropped: truncation */
    return out.f;
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl func_80040280\n"
    ".ent func_80040280\n"
    "func_80040280:\n"
    "addu $v0, $a1, $zero\n"
    "addu $v1, $a0, $zero\n"
    "or $a0, $a0, $a1\n"
    "bnez $a0, .L800402AC\n"
    "nop\n"
    "addiu $sp, $sp, -0x8\n"
    "sw $v0, 0x0($sp)\n"
    "nop\n"
    "lwc1 $f0, 0x0($sp)\n"
    "jr $ra\n"
    "addiu $sp, $sp, 0x8\n"
    ".L800402AC:\n"
    "xor $a2, $a2, $a2\n"
    "lui $a0, (0x80000000 >> 16)\n"
    "and $t9, $a0, $v1\n"
    "beqz $t9, .L800402DC\n"
    "nop\n"
    "addiu $a3, $zero, -0x1\n"
    "xor $v0, $v0, $a3\n"
    "xor $v1, $v1, $a3\n"
    "addiu $v0, $v0, 0x1\n"
    "sltiu $t9, $v0, 0x1\n"
    "addu $v1, $v1, $t9\n"
    "addu $a2, $a0, $zero\n"
    ".L800402DC:\n"
    "addiu $a0, $zero, 0xB6\n"
    "lui $t9, (0xFF000000 >> 16)\n"
    "and $t9, $t9, $v1\n"
    "beqz $t9, .L8004031C\n"
    "nop\n"
    ".L800402F0:\n"
    "sll $t9, $v1, 31\n"
    "srl $v0, $v0, 1\n"
    "or $v0, $v0, $t9\n"
    "srl $v1, $v1, 1\n"
    "addiu $a0, $a0, 0x1\n"
    "lui $t9, (0xFF000000 >> 16)\n"
    "and $t9, $t9, $v1\n"
    "bnez $t9, .L800402F0\n"
    "nop\n"
    "j .L80040344\n"
    "nop\n"
    ".L8004031C:\n"
    "lui $t9, (0x800000 >> 16)\n"
    "and $t9, $t9, $v1\n"
    "bnez $t9, .L80040344\n"
    "nop\n"
    "srl $t9, $v0, 31\n"
    "sll $v1, $v1, 1\n"
    "or $v1, $v1, $t9\n"
    "sll $v0, $v0, 1\n"
    "j .L8004031C\n"
    "addiu $a0, $a0, -0x1\n"
    ".L80040344:\n"
    "lui $v0, (0x7FFFFF >> 16)\n"
    "ori $v0, $v0, (0x7FFFFF & 0xFFFF)\n"
    "and $v0, $v0, $v1\n"
    "sll $a0, $a0, 23\n"
    "or $v0, $v0, $a0\n"
    "or $v0, $v0, $a2\n"
    "addiu $sp, $sp, -0x8\n"
    "sw $v0, 0x0($sp)\n"
    "nop\n"
    "lwc1 $f0, 0x0($sp)\n"
    "jr $ra\n"
    "addiu $sp, $sp, 0x8\n"
    "nop\n"
    "nop\n"
    "nop\n"
    ".end func_80040280\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
