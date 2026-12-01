/* @header
 * func_80038880
 * VRAM 0x80038880 | ROM 0x39480 | size 0x64
 * asm: asm/nonmatchings/main/func_80038880.s
 */
/* func_80038880: libultra guMtxF2L(float mf[4][4], Mtx *m) (name inferred from what it does and from its callers, the
 * fixed-point gu builders). Converts a float matrix to the RSP's fixed-point Mtx: each element becomes a signed 16.16
 * number, (s32)(element * 65536.0f) rounded toward zero; the first 32 bytes of the Mtx hold the sixteen integer halves,
 * the last 32 bytes the sixteen fraction halves, two elements per word. Revenge has the C version (guMtxF2L).
 * Step by step: f0 = 65536.0f (lui at 0x4780 / mtc1), t9 = 0xFFFF0000, t8 = out + 0x20 (the end of the integer halves).
 * Eight rounds, each takes two neighbouring elements e1, e2: integer word = (e1 & 0xFFFF0000) | (e2 >> 16, logical),
 * fraction word at +0x20 = (e1 << 16) | (e2 & 0xFFFF). The loop ends when the output pointer reaches t8 (bne); the
 * input pointer moves 8 bytes in its delay slot. Registers: a0, a1, at, t0..t9, f0, f4, f6, f8, f10, f16, f18; no
 * stack; v0 is not written (func_80002730 declares it as int and ignores the value). Both pointers must be word
 * aligned.
 * Hazards: none need a nop; the FPU's results are used at once (trunc.w.s after mul.s, the two mfc1 after both trunc),
 * the CPU interlocks on them. Behind the 0x64 bytes seven nops pad it to a multiple of 32 bytes (see func_80038820).
 * Edge cases: no clamping. An element outside -32768 .. 32767.99 does not fit 16.16; there, and for NaN and infinity,
 * the conversion cannot be done by the FPU and raises an exception on the console (inferred, not run: FCSR =
 * 0x01000800 has the invalid-operation trap on; from general knowledge the VR4300 reports these conversions, and
 * denormal operands, as the unimplemented operation, which FCSR cannot turn off). Converting in place (m == mf) does
 * not work: the first round already writes the fraction word at +0x20, over the element [2][0], before it is read.
 * Callers (9 jal in 8 functions, all in main; its address is never taken): func_800025B0 (twice) and func_80002730
 * (for an entry of D_80060BA0: the f32 matrix at +0x9C of the struct its +4 points to, into the entry's own Mtx
 * number arg0 at +0x38, 64 bytes each), and the gu builders func_80034D1C, func_800353C0, func_80035880,
 * func_80035B80, func_80035F28, func_800362C8.
 * Why it stays asm: the registers (KMC's compiler moves the arguments to other registers, uses v0, v1 and a counter;
 * tried with the model below, 29 instructions against 25 here) and the padding to 32 bytes (KMC's assembler pads to
 * 16 only).
 * One mul.s of the asm block (the second) is written as .word: KMC's assembler puts a nop of its own in front of it,
 * its "vr4300 mulmul fix" (see func_80038A60), which the ROM does not have.
 * Tested against the ROM's instructions: 168 cases: random elements of all sizes, the 16.16
 * limits and the elements around 0 and around 1/65536, values out of range, infinities, NaN, out == in, out
 * overlapping in from below and above: same memory. The interpreter stores 0x7FFFFFFF for what does not fit and has
 * no FPU exceptions. Review: 535 cases per run, also misaligned and unmapped pointers, values next to
 * multiples of 1/65536 and to the limits, the overlap distances -0x40..0x40: same memory; with the FPU exceptions
 * modelled (about 300 cases stop) the same memory at the stop, though in a few cases (3 to 11 per run) another of two
 * bad elements is the one that stops it (the compiler does both products before the first conversion). */
#ifdef NON_MATCHING
#include "common.h"

void func_80038880(f32 mf[4][4], void *m) {
    f32 *src = (f32 *)mf;
    u32 *out = m;               /* out[0..7]: integer halves, out[8..15]: fraction halves */
    s32 i;

    for (i = 0; i < 8; i++) {
        s32 e1 = (s32)(src[0] * 65536.0f);
        s32 e2 = (s32)(src[1] * 65536.0f);

        out[0] = (e1 & 0xFFFF0000) | ((u32)e2 >> 16);
        out[8] = (e1 << 16) | (e2 & 0xFFFF);
        src += 2;
        out += 1;
    }
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl func_80038880\n"
    ".ent func_80038880\n"
    "func_80038880:\n"
    "lui $at, (0x47800000 >> 16)\n"
    "mtc1 $at, $f0\n"
    "lui $t9, (0xFFFF0000 >> 16)\n"
    "addiu $t8, $a1, 0x20\n"
    ".L80038890:\n"
    "lwc1 $f4, 0x0($a0)\n"
    "mul.s $f6, $f4, $f0\n"
    "trunc.w.s $f8, $f6\n"
    "lwc1 $f10, 0x4($a0)\n"
    ".word 0x46005402 /* mul.s $f16, $f10, $f0 */\n"
    "trunc.w.s $f18, $f16\n"
    "mfc1 $t0, $f8\n"
    "mfc1 $t1, $f18\n"
    "and $t2, $t0, $t9\n"
    "srl $t3, $t1, 16\n"
    "or $t4, $t2, $t3\n"
    "sw $t4, 0x0($a1)\n"
    "sll $t5, $t0, 16\n"
    "andi $t6, $t1, 0xFFFF\n"
    "or $t7, $t5, $t6\n"
    "sw $t7, 0x20($a1)\n"
    "addiu $a1, $a1, 0x4\n"
    "bne $a1, $t8, .L80038890\n"
    "addiu $a0, $a0, 0x8\n"
    "jr $ra\n"
    "nop\n"
    "nop\n"
    "nop\n"
    "nop\n"
    "nop\n"
    "nop\n"
    "nop\n"
    "nop\n"
    ".end func_80038880\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
