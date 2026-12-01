/* @header
 * func_80038A60
 * VRAM 0x80038A60 | ROM 0x39660 | size 0x54
 * asm: asm/nonmatchings/main/func_80038A60.s
 */
/* func_80038A60: libultra guNormalize(float *x, float *y, float *z) (name inferred from what it does). Scales the
 * vector (*x, *y, *z) to length 1 in place: inv = 1 / sqrt(x*x + y*y + z*z), then each component times inv. Revenge has
 * the C version (guNormalize, calling sqrtf); this one uses the FPU's sqrt.s directly.
 * Step by step: all three components are read first (f4 = x, f6 = y, f8 = z); the sum is z*z + (x*x + y*y); t0 = the
 * bits of 1.0f, moved to the FPU; sqrt.s, div.s; three products; the three stores come last, x then y then z (the last
 * in the delay slot of jr). So the pointers may be equal: the component whose store comes later stays. Registers: a0,
 * a1, a2, t0, f4, f6, f8, f10, f16, f18; no stack; v0 and f0 are not written. Behind the 0x54 bytes three nops pad it
 * to a multiple of 32 bytes (see func_80038820).
 * Nops that matter: the two nops between the last three mul.s; the lui and the add.s do the same for the first three.
 * The game never has two multiplications back to back: of the 1,383 mul.s / mul.d in the code of main and the five
 * overlays none is followed at once by another, and 162 pairs are kept apart by a single nop, in compiled functions too
 * (counted in the ROM with a script). KMC's assembler has an option for it, "turn off vr4300 mulmul fix" (-V). The
 * reason, a multiply bug of the first VR4300 chips, is from general knowledge.
 * Edge cases (the zero vector is not checked for): x = y = z = 0 gives 1 / 0 = infinity and then 0 * infinity. The
 * game runs with FCSR = 0x01000800 (__osInitialize_common; func_80037520 puts the same value at +0x12C of every
 * thread it makes, which func_8003CF44 loads when the thread's +0x18 is set: flush denormal results to zero,
 * invalid-operation exceptions on), so on the console that product raises a floating-point exception instead of
 * storing a NaN (inferred from the FCSR value; not run). Very large components overflow the sum to infinity (inv = 0:
 * the result is the zero vector), very small ones underflow to a sum of 0 (inv = infinity).
 * Callers (4 jal in 3 functions, all in main; its address is never taken): func_80001B10 (the light direction, and each
 * vertex normal after its rotation; the result of lx*nx + ly*ny + lz*nz is the brightness), func_80034B50 and
 * func_80034D1C (the axis of guAlignF / guAlign: names inferred from Revenge's guAlign).
 * Why it stays asm: KMC's compiler (with the project's flags) makes __builtin_sqrtf a sqrt.s, a NaN test and a call
 * of sqrtf (tried), so it needs a stack frame and saved registers here. With -ffast-math (sqrtf's flag in this
 * project) there is no call and no frame, and the same 21 operations come out except for one more nop (22
 * instructions), but in other registers (f0, f2, at) and another order (tried; not pursued). The three nops behind
 * the return are no argument: 0x54 pads to 0x60 with KMC's 16-byte alignment too.
 * Two mul.s of the asm block (the first, and the one after div.s) are written as .word: KMC's assembler, even under
 * .set noreorder, puts a nop of its own in front of them for that fix, which the ROM does not have (-V removes it).
 * Tested against the ROM's instructions: 219 cases: random vectors of many sizes, the zero
 * vector, +-0, infinities, NaN, overflow and underflow of the sum, all equal-pointer combinations, the three
 * components next to each other: same memory. The interpreter has no FPU exceptions, does not flush denormals and
 * makes every NaN 0x7FBFFFFF. Review: 537 cases per run, two runs, the second with the FPU exceptions
 * of FCSR = 0x01000800 and denormal operands modelled (about 190 cases stop): same memory, same stop. */
#ifdef NON_MATCHING
#include "common.h"

void func_80038A60(f32 *x, f32 *y, f32 *z) {
    f32 vx = *x;        /* all three are read before anything is stored */
    f32 vy = *y;
    f32 vz = *z;
    f32 inv = 1.0f / __builtin_sqrtf(vz * vz + (vx * vx + vy * vy));

    *x = vx * inv;
    *y = vy * inv;
    *z = vz * inv;
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl func_80038A60\n"
    ".ent func_80038A60\n"
    "func_80038A60:\n"
    "lwc1 $f4, 0x0($a0)\n"
    "lwc1 $f6, 0x0($a1)\n"
    "lwc1 $f8, 0x0($a2)\n"
    ".word 0x46042282 /* mul.s $f10, $f4, $f4 */\n"
    "lui $t0, (0x3F800000 >> 16)\n"
    "mul.s $f16, $f6, $f6\n"
    "add.s $f18, $f10, $f16\n"
    "mul.s $f16, $f8, $f8\n"
    "add.s $f10, $f16, $f18\n"
    "mtc1 $t0, $f18\n"
    "sqrt.s $f16, $f10\n"
    "div.s $f10, $f18, $f16\n"
    ".word 0x460A2402 /* mul.s $f16, $f4, $f10 */\n"
    "nop\n"
    "mul.s $f18, $f6, $f10\n"
    "nop\n"
    "mul.s $f4, $f8, $f10\n"
    "swc1 $f16, 0x0($a0)\n"
    "swc1 $f18, 0x0($a1)\n"
    "jr $ra\n"
    "swc1 $f4, 0x0($a2)\n"
    "nop\n"
    "nop\n"
    "nop\n"
    ".end func_80038A60\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
