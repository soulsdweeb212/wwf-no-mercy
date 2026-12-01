/* @header
 * func_8003CCEC
 * VRAM 0x8003CCEC | ROM 0x3D8EC | size 0xF0
 * asm: asm/nonmatchings/main/func_8003CCEC.s
 */
/* func_8003CCEC: two pieces of libultra's exception handler (exceptasm.s; names inferred from Revenge, where the same instructions
 * are two symbols): send_mesg (0x8003CCEC..0x8003CDA7) and behind it the block handle_CpU (0x8003CDA8..0x8003CDDB), which belongs to
 * func_8003C760 and is only reached by a branch from there. No jal, j or address word anywhere in the ROM points at 0x8003CDA8.
 *
 * send_mesg(a0 = event * 8): posts the message of a hardware event.
 *   1. t2 = &D_800A9848[event] (__osEventStateTab, inferred: {queue, message}, filled by func_80036F30 = osSetEventMesg).
 *      No queue registered: return.
 *   2. Queue full (validCount >= msgCount, signed): return, the event is lost.
 *   3. msg[(first + validCount) % msgCount] = message; validCount + 1. The sum wraps, the % is signed and keeps the compiler's
 *      checks: msgCount 0 -> break 7, 0x80000000 % -1 -> break 6. Neither can happen with a queue made by func_80036B60 (the full
 *      test has already passed: for msgCount 0 the count would have to be negative). break inside the handler would be a
 *      second exception with the first one half done.
 *   4. If somebody waits for a message (first waiting thread's next is not 0, so it is not the tail record D_800537C0): it is taken off
 *      the queue (func_8003CF2C; the queue's first word is the list of waiting receivers) and put on the run queue D_800537C8
 *      (func_8003CEE4). Its state word +0x10 stays 8 (waiting); func_8003CF44 makes it 4 when it starts it.
 *   Calling convention of its own: the return address is kept in s2 (no stack: the handler runs on the interrupted thread's sp), and
 *   t0, s0, s1, k0, k1, sp are kept for the handler. Lost: at, t1..t5, HI, LO, s2, and if a thread was woken ra, v0 (the thread),
 *   a0 (&D_800537C8), a1 and t6..t9; otherwise a0 comes back unchanged (test: list of changed registers). s2 is free because the handler has already
 *   saved the thread's s2.
 *   14 calls, all in func_8003C760. Events with a queue in this game (all calls of func_80036F30): 3 counter and 7 VI (func_80037EB0), 4 SP, 9
 *   DP and 14 PreNMI (func_80000A90), 5 SI (func_800056C0), 8 PI (func_8002EA20). Not registered: 0, 1 software, 2 cart, 6 AI, 10
 *   CPU break, 11 SP break, 12 fault: these posts do nothing.
 *
 * handle_CpU (0x8003CDA8): entered from func_8003C760 when Cause.ExcCode is 11 (coprocessor unusable) with k0 = the interrupted thread
 * and t0 = Cause. If the coprocessor (Cause bits 28..29) is not 1: back to 0x8003CCBC, the fault path (both exits are branches into
 * func_8003C760 = the .word lines of the asm block). Coprocessor 1, the FPU: the thread's fp word +0x18 = 1 (from now on its FPU
 * registers are saved and loaded with it), Status bit 29 (CU1) is set in its saved Status +0x118, and 0x8003CCA4 puts it back at
 * the head of the run queue: the FPU instruction runs again, now with the FPU on. New threads start without it (Status 0xFF03 in func_80037520),
 * so a thread pays for the FPU at its first FPU instruction. Uses at, t1, t2, k1; the last store sits in the branch's delay slot.
 *
 * No C for send_mesg because of its convention, none for handle_CpU because it has neither a call nor a return. */
#ifdef NON_MATCHING
#include "common.h"

typedef struct OSThread {
    struct OSThread *next;   /* +000 */
    s32 priority;            /* +004 */
    struct OSThread **queue; /* +008 */
    u8 pad00C[0x18 - 0x0C];
    s32 fp;                  /* +018 not 0: the thread uses the FPU */
    u8 pad01C[0x118 - 0x1C];
    u32 sr;                  /* +118 saved Status */
} OSThread;
typedef struct {
    OSThread *mtqueue;       /* +00 threads waiting for a message; the list ends in the tail record D_800537C0 (next 0) */
    OSThread *fullqueue;     /* +04 threads waiting for room */
    s32 validCount;          /* +08 messages in the queue */
    s32 first;               /* +0C index of the oldest */
    s32 msgCount;            /* +10 room for this many */
    void **msg;              /* +14 ring buffer */
} OSMesgQueue;
typedef struct {
    OSMesgQueue *queue;
    void *msg;
} OSEventState;

extern OSEventState D_800A9848[]; /* one entry per event (func_80036F30 fills it) */
extern OSThread *D_800537C8;      /* run queue */
OSThread *func_8003CF2C(OSThread **queue);              /* take the first thread off a queue */
void func_8003CEE4(OSThread **queue, OSThread *thread); /* insert by priority */

/* send_mesg: post event `eventOffset / 8`. */
void func_8003CCEC(s32 eventOffset) {
    OSEventState *event = (OSEventState *)((u8 *)D_800A9848 + eventOffset);
    OSMesgQueue *mq = event->queue;
    s32 count;

    if (mq == NULL) {
        return;                              /* nobody listens */
    }
    count = mq->validCount;
    if (count >= mq->msgCount) {
        return;                              /* full: the event is lost */
    }
    mq->msg[(mq->first + count) % mq->msgCount] = event->msg;
    mq->validCount = count + 1;
    if (mq->mtqueue->next != NULL) {         /* a receiver waits: make it runnable */
        func_8003CEE4(&D_800537C8, func_8003CF2C(&mq->mtqueue));
    }
}

#define CAUSE_CE(cause) (((cause) & 0x30000000) >> 28) /* the unusable coprocessor */
#define SR_CU1 0x20000000                              /* FPU usable */

/* Places inside func_8003C760 that this block branches to (no calls, never returned from). */
void L8003CCBC(OSThread *thread); /* fault: stop the thread, post event 12, start the next one */
void L8003CCA4(OSThread *thread); /* put the thread back at the head of the run queue and start it again */

/* handle_CpU: the second piece. In the original `thread` is k0 and `cause` is t0. */
void func_8003CDA8(OSThread *thread, u32 cause) {
    if (CAUSE_CE(cause) != 1) {
        L8003CCBC(thread);
        return;
    }
    thread->fp = 1;
    thread->sr |= SR_CU1;
    L8003CCA4(thread);
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl func_8003CCEC\n"
    ".ent func_8003CCEC\n"
    "func_8003CCEC:\n"
    "addu $s2, $ra, $zero\n"
    "lui $t2, %hi(D_800A9848)\n"
    "addiu $t2, $t2, %lo(D_800A9848)\n"
    "addu $t2, $t2, $a0\n"
    "lw $t1, 0x0($t2)\n"
    "beqz $t1, .L8003CDA0\n"
    "nop\n"
    "lw $t3, 0x8($t1)\n"
    "lw $t4, 0x10($t1)\n"
    "slt $at, $t3, $t4\n"
    "beqz $at, .L8003CDA0\n"
    "nop\n"
    "lw $t5, 0xC($t1)\n"
    "addu $t5, $t5, $t3\n"
    "div $zero, $t5, $t4\n"
    "bnez $t4, .L8003CD34\n"
    "nop\n"
    "break 7\n"
    ".L8003CD34:\n"
    "addiu $at, $zero, -0x1\n"
    "bne $t4, $at, .L8003CD4C\n"
    "lui $at, (0x80000000 >> 16)\n"
    "bne $t5, $at, .L8003CD4C\n"
    "nop\n"
    "break 6\n"
    ".L8003CD4C:\n"
    "mfhi $t5\n"
    "lw $t4, 0x14($t1)\n"
    "addiu $at, $zero, 0x4\n"
    "mult $t5, $at\n"
    "mflo $t5\n"
    "addu $t4, $t4, $t5\n"
    "lw $t5, 0x4($t2)\n"
    "sw $t5, 0x0($t4)\n"
    "addiu $t2, $t3, 0x1\n"
    "sw $t2, 0x8($t1)\n"
    "lw $t2, 0x0($t1)\n"
    "lw $t3, 0x0($t2)\n"
    "beqz $t3, .L8003CDA0\n"
    "nop\n"
    "jal func_8003CF2C\n"
    "addu $a0, $t1, $zero\n"
    "addu $t2, $v0, $zero\n"
    "addu $a1, $t2, $zero\n"
    "lui $a0, %hi(D_800537C8)\n"
    "jal func_8003CEE4\n"
    "addiu $a0, $a0, %lo(D_800537C8)\n"
    ".L8003CDA0:\n"
    "jr $s2\n"
    "nop\n"
    ".L8003CDA8:\n"
    "lui $at, (0x30000000 >> 16)\n"
    "and $t1, $t0, $at\n"
    "srl $t1, $t1, 28\n"
    "addiu $t2, $zero, 0x1\n"
    ".word 0x152AFFC0 /* bne .L8003CCBC: target outside this function */\n"
    "nop\n"
    "addiu $t1, $zero, 0x1\n"
    "sw $t1, 0x18($k0)\n"
    "lw $k1, 0x118($k0)\n"
    "lui $at, (0x20000000 >> 16)\n"
    "or $k1, $k1, $at\n"
    ".word 0x1000FFB3 /* b .L8003CCA4: target outside this function */\n"
    "sw $k1, 0x118($k0)\n"
    ".end func_8003CCEC\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
