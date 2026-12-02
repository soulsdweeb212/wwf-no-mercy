/* @header
 * __osSetFpcCsr
 * VRAM 0x8003E2A0 | ROM 0x3EEA0 | size 0x10
 * asm: asm/nonmatchings/main/__osSetFpcCsr.s
 * Originally func_8003E2A0 (its address name in decompdecomp's split assembly); the name __osSetFpcCsr comes from decompdecomp's symbol list.
 */
/* __osSetFpcCsr: libultra __osSetFpcCsr(u32). Swaps the floating-point control / status register (coprocessor 1 control register
 * $31): returns the old value in v0, writes a0. Only v0 and the register itself change. The ctc1 is followed by jr ra and its
 * nop, so a floating-point instruction comes at the earliest after the return.
 * Setting a Cause bit together with its Enable bit would raise a floating-point exception at the ctc1 itself; the one caller
 * does not do that. The only caller is __osInitialize_common (one jal in main and all overlays, no pointer to it) with 0x01000800 = FS (bit 24: results
 * too small for a normal float become zero) | EV (bit 11: an invalid operation traps), rounding to nearest; the old value is
 * not used. func_80037520 (osCreateThread) puts the same 0x01000800 at +0x12C of each new thread, but also 0 at +0x18, and
 * func_8003CF44 loads FCSR from +0x12C only if +0x18 is not 0: not at the first dispatch, but from the one that follows the
 * thread's first floating-point instruction (the coprocessor exception sets +0x18 to 1, at 0x8003CDA8). Until then the
 * register keeps what the last thread that used floating point, or this call, left in it.
 * cfc1 / ctc1 have no C form, so the routine is hand-written. Same instructions as Revenge's __osSetFpcCsr. */
#ifdef NON_MATCHING
#include "common.h"
/* FPU control register 31 is FCSR (rounding mode, flag / enable / cause bits, FS). */
static inline u32 getFpcCsr(void) {
    u32 csr;
    __asm__ __volatile__("cfc1 %0, $31" : "=r"(csr));
    return csr;
}
static inline void setFpcCsr(u32 csr) {
    __asm__ __volatile__("ctc1 %0, $31" : : "r"(csr));
}

/* Returns the previous value. */
u32 __osSetFpcCsr(u32 csr) {
    u32 old = getFpcCsr();
    setFpcCsr(csr);
    return old;
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl __osSetFpcCsr\n"
    ".ent __osSetFpcCsr\n"
    "__osSetFpcCsr:\n"
    "cfc1 $v0, $31\n"
    "ctc1 $a0, $31\n"
    "jr $ra\n"
    "nop\n"
    ".end __osSetFpcCsr\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
