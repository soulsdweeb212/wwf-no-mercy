/* @header
 * __osDisableInt
 * VRAM 0x8002E8F0 | ROM 0x2F4F0 | size 0x70
 * asm: asm/nonmatchings/main/__osDisableInt.s
 * Originally func_8002E8F0 (its address name in decompdecomp's split assembly); the name __osDisableInt comes from decompdecomp's symbol list.
 */
/* __osDisableInt: libultra __osDisableInt(). Switches interrupts off (Status IE = 0) and returns in v0 whether they were on (Status
 * bit 0, so 0 or 1), for __osRestoreInt. Status is CP0 register 12. This is the newer form of the routine: the one in Revenge only
 * clears IE; this one also watches D_80054B00 (__OSGlobalIntMask, inferred).
 * Steps:
 *   1. t3 = D_80054B00 & 0xFF00 (the IM bits the OS allows), read before the switch-off; t0 = Status.
 *   2. Status = Status & ~1 (~1 is built in $at, since andi zero-extends its immediate); v0 = t0 & 1.
 *   3. t0 = D_80054B00 & 0xFF00 again, now that interrupts are off. Equal to t3: done. No nops are needed on this path: five
 *      instructions (andi, lw, andi, beq, lui) lie between the mtc0 and the jr.
 *   4. Different: an interrupt came between the two reads and another thread ran and changed the allowed lines (only threads
 *      write D_80054B00, see below); the Status written in step 2 may be old in its IM bits (it is if the interrupt came after
 *      the mfc0; before it, t0 was read later and is new). A Status is taken from memory, its IM bits ANDed with the new
 *      allowed ones, IE cleared, written; two nops wait for it. All other bits are the memory's.
 * Step 4 does not read the current thread's saved Status. D_800537D0 is a POINTER to the current thread (__osRunningThread,
 * inferred; func_8003CF44 stores the thread it starts there and loads that thread's Status from +0x118, func_8003C760 and
 * func_8003CDDC load the pointer with lui / lw), and 0x118 is where a thread keeps its Status. Here the lui / addiu make the
 * ADDRESS of D_800537D0 and the next instruction is lw t1, 0x118(t2): no load of the pointer in between. The word read is the
 * one at 0x800538E8, which lies in the VI mode table D_80053810 (third entry, +0x38; 2 in the ROM, and no store in main's code
 * names that address). With that word Status would become 2 (EXL on, all IM bits off, floating-point unit off; the test shows
 * it). It looks like an oversight of the original (inferred) and is kept here.
 * As far as the code shows the path is never taken in this game: the only writers of D_80054B00 in main are func_8003D0D0
 * (|= a0) and func_8003D110 (&= ~a0 | 0x401), they are called only by func_8002EFC0 (the PI manager's thread) with 0x100C01 and
 * 0x100401, so only the RCP bit 0x100000 is ever cleared, and the ROM's starting value 0x003FFF01 has all IM bits on:
 * bits 8..15 stay on for good.
 * Registers: no arguments; v0 is the result; at, t0..t3 are lost; a0..a3 and everything else stay; no stack. Hazards: a single
 * andi lies between the mtc0 of step 2 and the second read of D_80054B00.
 * 28 calls, one in each of these functions (jal scan of main and all overlays; nothing holds a pointer to it). The names in
 * brackets come from Revenge's twins where there is one, otherwise inferred from the code:
 *   func_80036B90 (osJamMesg), func_80036CD0 (osRecvMesg), func_80036E00 (osSendMesg), func_80036F30 (osSetEventMesg),
 *   func_80037520 (osCreateThread), func_80037610 (osSetThreadPri), func_800376E0 (osStartThread), func_80037840
 *   (osYieldThread), func_8003E470 (osDestroyThread), func_80037890 (osGetTime), func_80037920 (osSetTimer), func_80037C60
 *   (__osInsertTimer), __osSetTimerIntr, func_80037E30 (osViGetCurrentFramebuffer), func_80037E70 (the same with the other
 *   VI context, osViGetNextFramebuffer), func_80037EB0 (osCreateViManager), func_800381F0 (osViSetEvent), func_80038250
 *   (osViSetMode), func_800382A0 (osViSetSpecialFeatures), func_80038410 (osViSetYScale), func_80038460 (osViSwapBuffer),
 *   func_800387C0 (osViBlack), func_8002EA20 (osCreatePiManager), func_8003D5F0 (osEPiLinkHandle), osCartRomInit,
 *   func_80026BE0 (osDriveRomInit), func_8003D0D0 (__osSetGlobalIntMask), func_8003D110 (__osResetGlobalIntMask).
 * mfc0 / mtc0 have no C form, so the routine is hand-written. */
#ifdef NON_MATCHING
#include "common.h"

#define SR_IE 0x00000001    /* Status bit 0: interrupts on */
#define SR_IMASK 0x0000FF00 /* Status IM0..IM7 */
#define THREAD_SR 0x118     /* where a thread keeps its saved Status */

extern vu32 D_80054B00;     /* __OSGlobalIntMask: the interrupts the OS allows, IM bits in 8..15 */
extern void *D_800537D0;    /* __osRunningThread: the current thread (a pointer) */

/* CP0 register 12 is Status. Each access sits in its own noreorder region so the assembler adds no nops of its own. */
static inline u32 getStatus(void) {
    u32 sr;
    __asm__ __volatile__(".set noreorder\n\tmfc0 %0, $12\n\t.set reorder" : "=r"(sr));
    return sr;
}
static inline void setStatus(u32 sr) {
    __asm__ __volatile__(".set noreorder\n\tmtc0 %0, $12\n\t.set reorder" : : "r"(sr));
}
static inline void setStatusAndWait(u32 sr) {
    __asm__ __volatile__(".set noreorder\n\tmtc0 %0, $12\n\tnop\n\tnop\n\t.set reorder" : : "r"(sr));
}

/* Clears Status.IE and returns its previous value (0 or 1) for __osRestoreInt. */
s32 __osDisableInt(void) {
    u32 allowedBefore;
    u32 allowed;
    u32 sr;
    u32 saved;

    allowedBefore = D_80054B00 & SR_IMASK;
    sr = getStatus();
    setStatus(sr & ~SR_IE);

    /* Did another thread, after an interrupt, change the allowed lines between the first read and the switch-off? */
    allowed = D_80054B00 & SR_IMASK;
    if (allowed != allowedBefore) {
        /* The original reads &D_800537D0 + 0x118 (the VARIABLE's address, see above), not D_800537D0->saved Status. */
        saved = *(vu32 *)((u8 *)&D_800537D0 + THREAD_SR);
        setStatusAndWait(((saved & ~SR_IMASK) | (saved & SR_IMASK & allowed)) & ~SR_IE);
    }
    return sr & SR_IE;
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl __osDisableInt\n"
    ".ent __osDisableInt\n"
    "__osDisableInt:\n"
    "lui $t2, %hi(D_80054B00)\n"
    "addiu $t2, $t2, %lo(D_80054B00)\n"
    "lw $t3, 0x0($t2)\n"
    "andi $t3, $t3, 0xFF00\n"
    "mfc0 $t0, $12\n"
    "addiu $at, $zero, -0x2\n"
    "and $t1, $t0, $at\n"
    "mtc0 $t1, $12\n"
    "andi $v0, $t0, 0x1\n"
    "lw $t0, 0x0($t2)\n"
    "andi $t0, $t0, 0xFF00\n"
    "beq $t0, $t3, .L8002E958\n"
    "lui $t2, %hi(D_800537D0)\n"
    "addiu $t2, $t2, %lo(D_800537D0)\n"
    "lw $t1, 0x118($t2)\n"
    "andi $t2, $t1, 0xFF00\n"
    "and $t2, $t2, $t0\n"
    "lui $at, (0xFFFF00FF >> 16)\n"
    "ori $at, $at, (0xFFFF00FF & 0xFFFF)\n"
    "and $t1, $t1, $at\n"
    "or $t1, $t1, $t2\n"
    "addiu $at, $zero, -0x2\n"
    "and $t1, $t1, $at\n"
    "mtc0 $t1, $12\n"
    "nop\n"
    "nop\n"
    ".L8002E958:\n"
    "jr $ra\n"
    "nop\n"
    ".end __osDisableInt\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
