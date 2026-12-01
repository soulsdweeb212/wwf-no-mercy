/* @header
 * func_80038820
 * VRAM 0x80038820 | ROM 0x39420 | size 0x48
 * asm: asm/nonmatchings/main/func_80038820.s
 */
/* func_80038820: libultra guMtxIdentF(float mf[4][4]) (name inferred: from what it does, and because its callers here
 * are the gu builders whose Revenge twins call guMtxIdentF at the same place). Writes the float identity matrix: 1.0f
 * (0x3F800000) in the four diagonal words, 0 in the other twelve. Revenge has the C version (guMtxIdentF, two loops);
 * this game has an assembly version.
 * Registers: a0 = matrix, t0 = the bits of 1.0f (lui 0x3F80; the low half of 1.0f is 0). The FPU is not used: the
 * floats are stored as integer words. Sixteen sw at offsets 0, 4, .. 0x3C in ascending order, the last in the delay
 * slot of jr. No stack, no loop, nothing read, v0 not written. The matrix must be word aligned. Behind the 0x48 bytes
 * six nops pad it to a multiple of 32 bytes (kept in the asm block). All six hand-written gu routines (0x80038820,
 * ..8880, ..8900, ..8A00, ..8A60, ..8AC0, one after the other) begin at a multiple of 32, an I-cache line (the reason
 * is inferred).
 * Callers (13 jal in 12 functions, all in main; its address is never taken): func_800015B4 (twice: the matrices at
 * +0x5C and +0x9C of a new node), func_8001106C (the inverse of guPerspectiveF's matrix for scale 1: the product of
 * the two is the identity, checked by running it), and the gu builders func_80034B50, func_80034D1C, func_80035040,
 * func_800353C0, func_80035750, func_80035880, func_800359D0, func_80035B80, func_80036140, func_800362C8.
 * Why it stays asm: KMC's compiler keeps the constant in v0, its first choice (tried: the same sixteen stores come
 * out, with v0), not in t0. KMC's assembler pads a function to a multiple of 16 bytes only (0x50 here, tried), not
 * 32.
 * Tested against the ROM's instructions: 40 cases, random old contents, all four alignments of
 * the matrix inside a 16-byte line, and guard bytes around it: same memory. Review: 213 cases, also
 * misaligned pointers (first sw stops, nothing written), page ends, wraparound: same. */
#ifdef NON_MATCHING
#include "common.h"

void func_80038820(f32 mf[4][4]) {
    s32 row;
    s32 col;

    for (row = 0; row < 4; row++) {
        for (col = 0; col < 4; col++) {
            mf[row][col] = (row == col) ? 1.0f : 0.0f;
        }
    }
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl func_80038820\n"
    ".ent func_80038820\n"
    "func_80038820:\n"
    "lui $t0, (0x3F800000 >> 16)\n"
    "sw $t0, 0x0($a0)\n"
    "sw $zero, 0x4($a0)\n"
    "sw $zero, 0x8($a0)\n"
    "sw $zero, 0xC($a0)\n"
    "sw $zero, 0x10($a0)\n"
    "sw $t0, 0x14($a0)\n"
    "sw $zero, 0x18($a0)\n"
    "sw $zero, 0x1C($a0)\n"
    "sw $zero, 0x20($a0)\n"
    "sw $zero, 0x24($a0)\n"
    "sw $t0, 0x28($a0)\n"
    "sw $zero, 0x2C($a0)\n"
    "sw $zero, 0x30($a0)\n"
    "sw $zero, 0x34($a0)\n"
    "sw $zero, 0x38($a0)\n"
    "jr $ra\n"
    "sw $t0, 0x3C($a0)\n"
    "nop\n"
    "nop\n"
    "nop\n"
    "nop\n"
    "nop\n"
    "nop\n"
    ".end func_80038820\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
