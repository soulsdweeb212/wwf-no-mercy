/* @header
 * func_8003E260
 * VRAM 0x8003E260 | ROM 0x3EE60 | size 0xC
 * asm: asm/nonmatchings/main/func_8003E260.s
 */
/* func_8003E260: libultra's __osGetCause (inferred: there is no symbol; the name fits the code and its one caller, and it is the
 * first of the row of CP0 helpers 0x8003E260..0x8003E2CC). Takes nothing, returns CP0 Cause ($13) in v0: pending interrupts
 * IP0..IP7 in bits 8..15, ExcCode in bits 2..6, CE in 28..29, BD in bit 31. Only v0 is changed.
 * The only caller is __osInitialize_common (one jal in main and all overlays, no pointer to it in the ROM): near the end of the OS start-up it tests
 * Cause & 0x1000 (IP4 in the CPU's numbering; libultra's name is CAUSE_IP5, the pre-NMI line of the reset button: inferred) and,
 * if that interrupt is pending, stays in an endless loop, i.e. waits for the reset to come.
 * mfc0 has no C form, so the routine is hand-written. The fourth word (a nop after the delay slot) is padding to 16 bytes;
 * the size in the assembly file (0xC) leaves it out. No Revenge twin. */
#ifdef NON_MATCHING
#include "common.h"
/* CP0 register 13 is Cause. */
static inline u32 getCause(void) {
    u32 cause;
    __asm__ __volatile__("mfc0 %0, $13" : "=r"(cause));
    return cause;
}

u32 func_8003E260(void) {
    return getCause();
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl func_8003E260\n"
    ".ent func_8003E260\n"
    "func_8003E260:\n"
    "mfc0 $v0, $13\n"
    "jr $ra\n"
    "nop\n"
    "nop\n"
    ".end func_8003E260\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
