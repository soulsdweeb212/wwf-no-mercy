/* @header
 * func_8003CEE4
 * VRAM 0x8003CEE4 | ROM 0x3DAE4 | size 0x48
 * asm: asm/nonmatchings/main/func_8003CEE4.s
 */
/* func_8003CEE4: libultra __osEnqueueThread(OSThread **queue, OSThread *thread) (inferred; the instructions are those of Revenge's
 * __osEnqueueThread). Puts a thread into a queue ordered by priority, highest first, and notes in the thread (+8) which queue it
 * is on.
 *   1. t9 = the place whose `next` word will be changed: first the queue variable itself, which works as a thread because `next`
 *      is the first word of a thread; t8 = the first thread; t7 = the new thread's priority (read once); t6 = t8's priority.
 *   2. While t6 >= t7 (signed): t9 = t8, t8 = t8->next. So the new thread comes behind all threads of the same priority (first
 *      come, first served) and before the first lower one.
 *   3. thread->next = t9->next (read again; it equals t8), t9->next = thread, thread->queue = queue (in the jr's delay slot).
 * There is no NULL check: the walk ends at the tail record D_800537C0 {next 0, priority -1}, which is lower than any priority
 * 0 or more. A thread of priority -1 or less would not stop there: the walk would go on to `next` = 0 and read address 4, which
 * is not mapped (func_8003E5B0 empties the TLB). The priorities given in the C files are 0, 8, 0x46, 0x64, 0x6E, 0x78, 0x96 and
 * 0xFE, and the sound thread's comes from a configuration record (func_8002B480).
 * Registers: a0, a1 in (both kept); at, t6..t9 lost; a leaf without a frame; the two nops are branch delay slots. The exception
 * handler func_8003C760 and func_8003CCEC rely on it leaving t0..t5, s0..s2, k0 and k1 alone.
 * Callers (jal words of the whole ROM: 6; no j, no address word): func_80037610 (osSetThreadPri), func_800376E0 (osStartThread,
 * twice), func_8003CDDC (yield), func_8003CCEC (post an event), func_8003C760 (the interrupted thread is outranked); names in
 * brackets inferred from Revenge's twins.
 * Pure logic, and no C has to be impossible: with every value pinned to the original's register and empty asm statements
 * that keep gcc's delay-slot filler away, the C below gives the same 0x48 bytes (checked with the build's own comparison). Plain C takes v0 / v1 / a2
 * and reads the predecessor's next twice per round. The asm block is kept because the original is one piece with the
 * hand-written routines around it (libultra's exceptasm.s). */
#ifdef NON_MATCHING
#include "common.h"

typedef struct OSThread {
    struct OSThread *next;   /* +0 */
    s32 priority;            /* +4 */
    struct OSThread **queue; /* +8 the queue it waits on */
} OSThread;

/* Emits nothing; gcc may not move an instruction across it (so the copies to t9 stay out of the branch delay slots). */
#define BARRIER() __asm__ __volatile__("")

/* The same as
 *     before = (OSThread *)queue;
 *     while (before->next->priority >= thread->priority) before = before->next;
 *     thread->next = before->next; before->next = thread; thread->queue = queue;
 * The register variables only name the registers of the original. */
void func_8003CEE4(OSThread **queue, OSThread *thread) {
    register OSThread *before asm("$25"); /* t9: its `next` will point to the new thread */
    register OSThread *cur asm("$24");    /* t8: the thread looked at */
    register s32 priority asm("$15");     /* t7 */
    register s32 curPriority asm("$14");  /* t6 */
    register s32 lower asm("$1");         /* at: cur is lower than the new thread */

    before = (OSThread *)queue;           /* the queue variable counts as a thread: `next` is at +0 */
    BARRIER();
    cur = *queue;
    priority = thread->priority;
    curPriority = cur->priority;
    lower = curPriority < priority;
    BARRIER();
    if (!lower) {
        do {                              /* ends at the tail record (priority -1) at the latest */
            BARRIER();
            before = cur;
            cur = cur->next;
            curPriority = cur->priority;
            lower = curPriority < priority;
        } while (!lower);
    }
    cur = before->next;
    thread->next = cur;
    before->next = thread;
    thread->queue = queue;
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl func_8003CEE4\n"
    ".ent func_8003CEE4\n"
    "func_8003CEE4:\n"
    "addu $t9, $a0, $zero\n"
    "lw $t8, 0x0($a0)\n"
    "lw $t7, 0x4($a1)\n"
    "lw $t6, 0x4($t8)\n"
    "slt $at, $t6, $t7\n"
    "bnez $at, .L8003CF18\n"
    "nop\n"
    ".L8003CF00:\n"
    "addu $t9, $t8, $zero\n"
    "lw $t8, 0x0($t8)\n"
    "lw $t6, 0x4($t8)\n"
    "slt $at, $t6, $t7\n"
    "beqz $at, .L8003CF00\n"
    "nop\n"
    ".L8003CF18:\n"
    "lw $t8, 0x0($t9)\n"
    "sw $t8, 0x0($a1)\n"
    "sw $a1, 0x0($t9)\n"
    "jr $ra\n"
    "sw $a0, 0x8($a1)\n"
    ".end func_8003CEE4\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
