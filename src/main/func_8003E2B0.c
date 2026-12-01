/* @header
 * func_8003E2B0
 * VRAM 0x8003E2B0 | ROM 0x3EEB0 | size 0x10
 * asm: asm/nonmatchings/main/func_8003E2B0.s
 */
/* func_8003E2B0: libultra's __osSetSR (inferred: same instructions and same use as Revenge's __osSetSR). Writes a0 to CP0
 * Status ($12) and waits one nop (the jr and its nop follow), for the CP0 write to take effect. Changes no CPU register,
 * returns nothing. It writes the whole register as given: nothing is masked.
 * The only caller is __osInitialize_common, its second call: Status | 0x20000000 (SR_CU1, floating-point unit on).
 * mtc0 has no C form, so the routine is hand-written. */
#ifdef NON_MATCHING
#include "common.h"
/* CP0 register 12 is Status. The nop is the wait after the CP0 write; it is in the same noreorder region because the assembler
 * would otherwise use it as the delay slot of the return (tested: mtc0, jr, nop instead of mtc0, nop, jr, nop). */
static inline void setStatus(u32 sr) {
    __asm__ __volatile__(".set noreorder\n\tmtc0 %0, $12\n\tnop\n\t.set reorder" : : "r"(sr));
}

void func_8003E2B0(u32 sr) {
    setStatus(sr);
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl func_8003E2B0\n"
    ".ent func_8003E2B0\n"
    "func_8003E2B0:\n"
    "mtc0 $a0, $12\n"
    "nop\n"
    "jr $ra\n"
    "nop\n"
    ".end func_8003E2B0\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
