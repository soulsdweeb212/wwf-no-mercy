/* @header
 * osGetCount
 * VRAM 0x8003E270 | ROM 0x3EE70 | size 0xC
 * asm: asm/nonmatchings/main/osGetCount.s
 * Originally func_8003E270 (its address name in decompdecomp's split assembly); the name osGetCount comes from decompdecomp's symbol list.
 */
/* osGetCount: libultra osGetCount(). Returns CP0 Count ($9), the free-running 32-bit counter that goes up by one every second
 * CPU cycle (46.875 MHz with the N64's 93.75 MHz CPU; it wraps about every 91.6 seconds). Takes nothing, changes only v0; there
 * is no hazard to cover, the result is simply not used by the two instructions of the return.
 * 7 calls in 6 functions (jal scan of main and all overlays; nothing holds a pointer to it). Four of them use the difference
 * of two readings, modulo 2^32: func_80037890 (osGetTime, inferred: 64-bit total + Count - the Count latched at the last
 * retrace), func_80037920 (osSetTimer, inferred: time already used up by the first timer of the list), func_80037AA4 (timer
 * list, run by the video manager's thread after a timer interrupt: Count since __osTimerCounter) and func_80038050 (the video
 * manager's thread: adds up the 64-bit time at each retrace). Two use the value itself: __osSetTimerIntr (Compare = Count +
 * delay) and __osRepairPackId (a random number for a new Controller Pak id).
 * func_80038050 has two of the calls, but the first one, which would set the 64-bit time to Count, never runs: it is under a
 * flag (s1) that is only ever set to 0.
 * mfc0 has no C form, so the routine is hand-written. The fourth word (nop) is padding to 16 bytes.
 * Same instructions as Revenge's osGetCount. */
#ifdef NON_MATCHING
#include "common.h"
/* CP0 register 9 is Count: free-running, +1 every second CPU cycle. */
static inline u32 getCount(void) {
    u32 count;
    __asm__ __volatile__("mfc0 %0, $9" : "=r"(count));
    return count;
}

u32 osGetCount(void) {
    return getCount();
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl osGetCount\n"
    ".ent osGetCount\n"
    "osGetCount:\n"
    "mfc0 $v0, $9\n"
    "jr $ra\n"
    "nop\n"
    "nop\n"
    ".end osGetCount\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
