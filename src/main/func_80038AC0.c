/* @header
 * func_80038AC0
 * VRAM 0x80038AC0 | ROM 0x396C0 | size 0x48
 * asm: asm/nonmatchings/main/func_80038AC0.s
 */
/* func_80038AC0: libultra guTranslateF(float mf[4][4], float x, float y, float z) (name inferred from what it does).
 * Writes the matrix that moves by (x, y, z): the identity with x, y, z in the last row, [3][0], [3][1], [3][2] (+0x30,
 * +0x34, +0x38). gu matrices act on row vectors (v * M), so the translation is the fourth row. Revenge has the C
 * version.
 * Registers: a0 = matrix; x, y, z in a1, a2, a3 as raw bits (o32 ABI, floats after a pointer argument), stored with sw,
 * so every bit pattern (NaN too) goes through unchanged; t0 = the bits of 1.0f. The FPU is not used. Sixteen sw in
 * ascending order, the last in the delay slot of jr; no stack, nothing read, v0 not written. Behind the 0x48 bytes six
 * nops pad it to a multiple of 32 bytes (see func_80038820).
 * Callers (16 jal in 6 functions, all in main; its address is never taken): func_800015B4 (matrix at +0x1C of a new
 * node), func_80012BE0, func_8001B0B8 (the matrices at +0x1C of four 0xDC-byte records), func_8001F2D8 (3 times),
 * func_80020B58 (8 times), func_800256D8 (twice: (0, 0, 126.0f)). func_800015B4 and func_8001B0B8 declare it with s32
 * x, y, z and pass the float bits as integers (same registers), the others with f32.
 * Why it stays asm: the constant in t0 does not come out of KMC's compiler, and its assembler pads a function to 16
 * bytes only, not 32.
 * Tested against the ROM's instructions: 60 cases: random floats, 0, -0, infinities, a
 * signalling and a quiet NaN, denormals; guard bytes around the matrix: same memory. Review: 213 cases,
 * same memory; the model does not store in the asm's order, which only shows when the matrix is partly unmapped. */
#ifdef NON_MATCHING
#include "common.h"

#ifdef TARGET_PC
/* PC: port_decls.h declares the matrix void *, because the callers have several types for it. */
void func_80038AC0(void *mtx, f32 x, f32 y, f32 z) {
    f32 (*mf)[4] = mtx;
#else
void func_80038AC0(f32 mf[4][4], f32 x, f32 y, f32 z) {
#endif
    s32 row;
    s32 col;

    for (row = 0; row < 4; row++) {
        for (col = 0; col < 4; col++) {
            mf[row][col] = (row == col) ? 1.0f : 0.0f;
        }
    }
    mf[3][0] = x;
    mf[3][1] = y;
    mf[3][2] = z;
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl func_80038AC0\n"
    ".ent func_80038AC0\n"
    "func_80038AC0:\n"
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
    "sw $a1, 0x30($a0)\n"
    "sw $a2, 0x34($a0)\n"
    "sw $a3, 0x38($a0)\n"
    "jr $ra\n"
    "sw $t0, 0x3C($a0)\n"
    "nop\n"
    "nop\n"
    "nop\n"
    "nop\n"
    "nop\n"
    "nop\n"
    ".end func_80038AC0\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
