/* @header
 * __osSetCompare
 * VRAM 0x8003E290 | ROM 0x3EE90 | size 0xC
 * asm: asm/nonmatchings/main/__osSetCompare.s
 * Originally func_8003E290 (its address name in decompdecomp's split assembly); the name __osSetCompare comes from decompdecomp's symbol list.
 */
/* __osSetCompare: libultra __osSetCompare(u32). Writes CP0 Compare ($11). The write takes back a pending timer interrupt (Cause
 * IP7) and arms the next one for the moment Count ($9) reaches the new value. Changes no CPU register, returns nothing.
 * No nop of its own follows the mtc0 (only jr ra and its delay slot): neither caller needs its effect at once. The exception
 * handler func_8003C760 has its own inline acknowledge for the timer interrupt (mfc0 / mtc0 $11, the same value back).
 * Two calls in two functions (jal scan of main and all overlays; no pointer to it): __osSetTimerIntr (Compare = Count + delay, with interrupts
 * off; the low 32 bits of a 64-bit sum, so a delay over 2^32 counts fires early and func_80037AA4 arms it again) and
 * func_80037AA4 (the timer list, run by the video manager's thread after a timer interrupt; __osSetCompare(0) when no timer is
 * left: the next interrupt then comes when Count wraps round to 0, and finds the list empty unless a timer was set meanwhile,
 * which writes Compare again).
 * mtc0 has no C form, so the routine is hand-written. The fourth word (nop) is padding to 16 bytes.
 * Same instructions as Revenge's __osSetCompare. */
#ifdef NON_MATCHING
#include "common.h"
/* CP0 register 11 is Compare: writing it acknowledges a pending timer interrupt (Cause IP7) and arms the next one for
 * when Count reaches the new value. */
static inline void setCompare(u32 value) {
    __asm__ __volatile__("mtc0 %0, $11" : : "r"(value));
}

void __osSetCompare(u32 value) {
    setCompare(value);
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl __osSetCompare\n"
    ".ent __osSetCompare\n"
    "__osSetCompare:\n"
    "mtc0 $a0, $11\n"
    "jr $ra\n"
    "nop\n"
    "nop\n"
    ".end __osSetCompare\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
