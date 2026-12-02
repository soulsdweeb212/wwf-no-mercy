/* @header
 * __umoddi3
 * VRAM 0x80040150 | ROM 0x40D50 | size 0x40
 * asm: asm/nonmatchings/main/__umoddi3.s
 * Originally func_80040150 (its address name in decompdecomp's split assembly); the name __umoddi3 comes from decompdecomp's symbol list.
 */
/* __umoddi3: unsigned 64-bit remainder n % d, libgcc's entry for a u64 '%' (the name comes from the symbol list, and the compiler's call fits it). n in
 * a0:a1, d in a2:a3 (high:low), remainder in v0:v1. It calls the same two workers as __udivdi3 and takes their second result instead of the quotient:
 * d < 2^32: func_8003FEF4 leaves the 32-bit remainder in t1 (v0 = 0); otherwise func_8003FDF8 leaves it in a0:a1. No stack frame: ra is kept in t5
 * over the jal, which works because neither worker touches t5.
 * Edge cases are the workers': d == 0 -> `break 7`; n == d << k with d >= 2^32, k >= 1 -> the result is d instead of 0 (the bug in func_8003FDF8).
 * Callers (jal, the whole ROM searched): only _Litob (ullval % base, base 8, 10 or 16); and the modulo entry at 0x80040070 in func_8003FFC0 branches here
 * (beqz) for a dividend >= 0, but nothing calls that. Changed registers: v0, v1, t5 (the copy of ra; ra itself is put back) and the workers'.
 * The nops are branch and jump delay slots.
 * Why not C: the results in t1 / a0:a1 and the return address in t5. */
#ifdef NON_MATCHING
#include "common.h"

/* The two workers return the quotient in v0:v1 (not used here) and the remainder where C cannot see it. */
u64 func_8003FEF4(u32 nHi, u32 nLo, u32 dHi, u32 dLo);  /* divisor < 2^32: 32-bit remainder in t1 */
u64 func_8003FDF8(u32 nHi, u32 nLo, u32 dHi, u32 dLo);  /* divisor >= 2^32: 64-bit remainder in a0:a1 */

/* These must come straight after the call. */
static inline u32 remainderFromT1(void) {
    u32 rem;
    __asm__ __volatile__("move %0, $9" : "=r"(rem));
    return rem;
}

static inline u64 remainderFromA0A1(void) {
    u32 hi;
    u32 lo;
    __asm__ __volatile__("move %0, $4\n\tmove %1, $5" : "=&r"(hi), "=r"(lo));
    return ((u64)hi << 32) | lo;
}

u64 __umoddi3(u64 n, u64 d) {
    u32 dHi = (u32)(d >> 32);

    if (dHi == 0) {
        func_8003FEF4((u32)(n >> 32), (u32)n, dHi, (u32)d);
        return remainderFromT1();       /* v0 = 0 */
    }
    func_8003FDF8((u32)(n >> 32), (u32)n, dHi, (u32)d);
    return remainderFromA0A1();
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl __umoddi3\n"
    ".ent __umoddi3\n"
    "__umoddi3:\n"
    "bnez $a2, .L80040174\n"
    "nop\n"
    "addu $t5, $ra, $zero\n"
    "jal func_8003FEF4\n"
    "nop\n"
    "addu $ra, $t5, $zero\n"
    "addu $v1, $t1, $zero\n"
    "jr $ra\n"
    "xor $v0, $v0, $v0\n"
    ".L80040174:\n"
    "addu $t5, $ra, $zero\n"
    "jal func_8003FDF8\n"
    "nop\n"
    "addu $ra, $t5, $zero\n"
    "addu $v1, $a1, $zero\n"
    "jr $ra\n"
    "addu $v0, $a0, $zero\n"
    ".end __umoddi3\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
