/* @header
 * func_80038900
 * VRAM 0x80038900 | ROM 0x39500 | size 0xF0
 * asm: asm/nonmatchings/main/func_80038900.s
 */
/* func_80038900: libultra guMtxCatF(float m[4][4], float n[4][4], float r[4][4]) (name inferred from what it does): the
 * matrix product r = m * n, each r[row][col] = m[row][0]*n[0][col] + m[row][1]*n[1][col] + m[row][2]*n[2][col] +
 * m[row][3]*n[3][col], added from left to right. gu matrices act on row vectors, so r is "first m, then n". Revenge has
 * the C version (guMtxCatF).
 * Step by step: the sixteen products go to a 0x40-byte temporary on the stack (sp - 0x40; t2 walks through it), so r
 * may be m, n or both, or overlap them; the callers do that (func_80038900(m, model->mtx, model->mtx)). a0 = row of m
 * (moves 0x10 per row until v0 = m + 0x40), a3 = column of n (from a1 to v1 = a1 + 0x10, 4 per column; its elements at
 * +0, +0x10, +0x20, +0x30), sum in f8. After the loops the last sum, still in f8, is stored straight to r[3][3] (swc1),
 * and the other fifteen words are copied from the stack with lw / sw, bit for bit: first all the loads, into t0..t9,
 * v0, v1, a0, a1, a3, then all the stores. So a0, a1, a3, v0, v1 hold matrix words afterwards (no return value). No
 * saved register is used. Behind the 0xF0 bytes four nops pad it to a multiple of 32 bytes (see func_80038820).
 * Hazards: no nops needed in the loop; every mul.s has an add.s or lwc1 between it and the next (see func_80038A60).
 * Callers (27 jal in 10 functions; its address is never taken): main func_80010D58, func_8001B548, func_8001F2D8 (9),
 * func_80020B58 (7), func_80022B98, func_800256D8 (2), func_8002585C (2); ovl3 func_80146180_ovl3 (2); ovl4
 * func_8012A400, func_80142190.
 * Why it stays asm: the fifteen-word copy that loads everything first, through a0, a1, a3, v0 and v1 as well, the
 * store of the last element straight from f8, and the padding to 32 bytes (KMC's assembler pads to 16 only).
 * Two mul.s of the asm block (the first and the second) are written as .word: KMC's assembler puts a nop of its own in
 * front of them, its "vr4300 mulmul fix" (see func_80038A60), which the ROM does not have.
 * Tested against the ROM's instructions: 150 cases: random matrices of small and large
 * numbers, 0, -0, infinities, NaN, r == m, r == n, m == n == r, partial overlaps: same memory. The interpreter makes
 * every NaN result 0x7FBFFFFF, so the bits of a NaN are not compared with the console's. Review: 401
 * cases per run, also cancelling sums, signed zeros, misaligned and unmapped pointers, FPU exceptions modelled: same
 * memory, except that the model stores r[0][0] first and the asm r[3][3], which only shows when r is misaligned or
 * partly unmapped, and that in up to 2 cases per run another of several bad products or sums is the one that stops
 * it. */
#ifdef NON_MATCHING
#include "common.h"

void func_80038900(f32 m[4][4], f32 n[4][4], f32 r[4][4]) {
    f32 temp[4][4];
    s32 row;
    s32 col;

    for (row = 0; row < 4; row++) {
        for (col = 0; col < 4; col++) {
            temp[row][col] = m[row][0] * n[0][col] + m[row][1] * n[1][col] + m[row][2] * n[2][col] + m[row][3] * n[3][col];
        }
    }
    for (row = 0; row < 4; row++) {     /* only now: r may be m or n */
        for (col = 0; col < 4; col++) {
            r[row][col] = temp[row][col];
        }
    }
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl func_80038900\n"
    ".ent func_80038900\n"
    "func_80038900:\n"
    "addiu $sp, $sp, -0x40\n"
    "addiu $v0, $a0, 0x40\n"
    "addiu $v1, $a1, 0x10\n"
    "addu $t2, $sp, $zero\n"
    ".L80038910:\n"
    "addu $a3, $a1, $zero\n"
    ".L80038914:\n"
    "lwc1 $f4, 0x0($a0)\n"
    "lwc1 $f6, 0x0($a3)\n"
    ".word 0x46062202 /* mul.s $f8, $f4, $f6 */\n"
    "lwc1 $f10, 0x4($a0)\n"
    "lwc1 $f16, 0x10($a3)\n"
    ".word 0x46105482 /* mul.s $f18, $f10, $f16 */\n"
    "add.s $f8, $f8, $f18\n"
    "lwc1 $f4, 0x8($a0)\n"
    "lwc1 $f6, 0x20($a3)\n"
    "mul.s $f18, $f4, $f6\n"
    "add.s $f8, $f8, $f18\n"
    "lwc1 $f10, 0xC($a0)\n"
    "lwc1 $f16, 0x30($a3)\n"
    "mul.s $f18, $f10, $f16\n"
    "add.s $f8, $f8, $f18\n"
    "swc1 $f8, 0x0($t2)\n"
    "addiu $a3, $a3, 0x4\n"
    "bne $a3, $v1, .L80038914\n"
    "addiu $t2, $t2, 0x4\n"
    "addiu $a0, $a0, 0x10\n"
    "bne $a0, $v0, .L80038910\n"
    "nop\n"
    "swc1 $f8, 0x3C($a2)\n"
    "lw $t0, 0x0($sp)\n"
    "lw $t1, 0x4($sp)\n"
    "lw $t2, 0x8($sp)\n"
    "lw $t3, 0xC($sp)\n"
    "lw $t4, 0x10($sp)\n"
    "lw $t5, 0x14($sp)\n"
    "lw $t6, 0x18($sp)\n"
    "lw $t7, 0x1C($sp)\n"
    "lw $t8, 0x20($sp)\n"
    "lw $t9, 0x24($sp)\n"
    "lw $v0, 0x28($sp)\n"
    "lw $v1, 0x2C($sp)\n"
    "lw $a0, 0x30($sp)\n"
    "lw $a1, 0x34($sp)\n"
    "lw $a3, 0x38($sp)\n"
    "sw $t0, 0x0($a2)\n"
    "sw $t1, 0x4($a2)\n"
    "sw $t2, 0x8($a2)\n"
    "sw $t3, 0xC($a2)\n"
    "sw $t4, 0x10($a2)\n"
    "sw $t5, 0x14($a2)\n"
    "sw $t6, 0x18($a2)\n"
    "sw $t7, 0x1C($a2)\n"
    "sw $t8, 0x20($a2)\n"
    "sw $t9, 0x24($a2)\n"
    "sw $v0, 0x28($a2)\n"
    "sw $v1, 0x2C($a2)\n"
    "sw $a0, 0x30($a2)\n"
    "sw $a1, 0x34($a2)\n"
    "sw $a3, 0x38($a2)\n"
    "jr $ra\n"
    "addiu $sp, $sp, 0x40\n"
    "nop\n"
    "nop\n"
    "nop\n"
    "nop\n"
    ".end func_80038900\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
