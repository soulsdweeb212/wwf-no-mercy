/* @header
 * func_80038A00
 * VRAM 0x80038A00 | ROM 0x39600 | size 0x48
 * asm: asm/nonmatchings/main/func_80038A00.s
 */
/* func_80038A00: libultra guScaleF(float mf[4][4], float x, float y, float z) (name inferred from what it does). Writes
 * the matrix that scales by x, y, z: x at [0][0], y at [1][1], z at [2][2], 1.0f at [3][3], 0 in the other twelve
 * words. Revenge has the C version (guScaleF: identity, then three stores); this game has an assembly version.
 * Registers: a0 = matrix; x, y, z arrive in a1, a2, a3 as raw bits (the o32 ABI passes floats in the general registers
 * when the first argument is a pointer) and are stored with sw, so any bit pattern (NaN too) goes through unchanged; t0
 * = the bits of 1.0f, loaded only after the twelfth store (lui between the stores). The FPU is not used. Sixteen sw in
 * ascending order, the last in the delay slot of jr; no stack, nothing read, v0 not written. Behind the 0x48 bytes six
 * nops pad it to a multiple of 32 bytes (see func_80038820).
 * Callers (9 jal in 8 functions, all in main; its address is never taken): func_80010D58 (only zeros), func_800120DC,
 * func_80012BE0, func_800148F0 (twice: all three 0.025f, all three 1.0f), func_80015540, func_8001F2D8, func_80020B58,
 * func_80025F40. All declare it as (matrix, f32, f32, f32).
 * Why it stays asm: the constant in t0, loaded late between the stores, does not come out of KMC's compiler (tried
 * with sixteen stores: lui v0 before the first store), and its assembler pads a function to 16 bytes only (0x50), not
 * 32.
 * Tested against the ROM's instructions: 60 cases: random floats, 0, -0, infinities, a
 * signalling and a quiet NaN, denormals; guard bytes around the matrix: same memory. Review: 213 cases,
 * same memory; the model does not store in the asm's order, which only shows when the matrix is misaligned or partly
 * unmapped. */
#ifdef NON_MATCHING
#include "common.h"

void func_80038A00(f32 mf[4][4], f32 x, f32 y, f32 z) {
    s32 row;
    s32 col;

    for (row = 0; row < 4; row++) {
        for (col = 0; col < 4; col++) {
            mf[row][col] = 0.0f;
        }
    }
    mf[0][0] = x;
    mf[1][1] = y;
    mf[2][2] = z;
    mf[3][3] = 1.0f;
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl func_80038A00\n"
    ".ent func_80038A00\n"
    "func_80038A00:\n"
    "sw $a1, 0x0($a0)\n"
    "sw $zero, 0x4($a0)\n"
    "sw $zero, 0x8($a0)\n"
    "sw $zero, 0xC($a0)\n"
    "sw $zero, 0x10($a0)\n"
    "sw $a2, 0x14($a0)\n"
    "sw $zero, 0x18($a0)\n"
    "sw $zero, 0x1C($a0)\n"
    "sw $zero, 0x20($a0)\n"
    "sw $zero, 0x24($a0)\n"
    "sw $a3, 0x28($a0)\n"
    "sw $zero, 0x2C($a0)\n"
    "lui $t0, (0x3F800000 >> 16)\n"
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
    ".end func_80038A00\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
