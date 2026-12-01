/* @header
 * func_8003CDDC
 * VRAM 0x8003CDDC | ROM 0x3D9DC | size 0x108
 * asm: asm/nonmatchings/main/func_8003CDDC.s
 */
/* func_8003CDDC: libultra __osEnqueueAndYield(OSThread **queue) (inferred; the instructions are those of Revenge's
 * __osEnqueueAndYield). The running thread (D_800537D0) gives up the CPU of its own accord: its state is saved into its thread
 * record, it is put on `queue` by priority (queue 0: on none), and the next thread is started (j func_8003CF44, which never
 * returns). When somebody later makes the thread runnable and func_8003CF44 starts it, eret goes to the saved pc = this
 * call's return address, so to the caller the call simply returns. Interrupts must be off (all six callers have called
 * __osDisableInt). Only what a C function must preserve is saved, because the caller expects at, v, a, t, f0..f18, HI and LO to be lost:
 *   1. +0x118 Status = CP0 Status | 2 (EXL; the eret of func_8003CF44 clears EXL again, and until then interrupts stay off).
 *   2. s0..s7 +0x98.., gp +0xE8, sp +0xF0, s8 +0xF8, ra +0x100 (64-bit stores); pc +0x11C = the low word of ra.
 *   3. If the thread uses the FPU (+0x18 not 0, set by func_8003CCEC's second part): FCSR +0x12C and f20, f22 .. f30 +0x180..
 *   4. Status IM bits: if any of bits 8..15 is on in the saved Status, the lines that D_80054B00 (__OSGlobalIntMask, inferred)
 *      forbids are added: they were taken away when the thread was started, not by the thread itself.
 *   5. RCP mask: MI_INTR_MASK (0xA430000C, 6 bits) -> +0x128. If it is not 0, those bits of the old +0x128 that D_80054B00 >> 16
 *      forbids are added, for the same reason. If it is 0, 0 is stored (the store is in the delay slot of the test of a0).
 *   6. queue not 0: func_8003CEE4(queue, thread). a1 still holds the thread. That call may overwrite ra, it is saved already.
 * The state word +0x10 is not touched: the callers have set it (8 waiting or 2 runnable).
 * Registers: a0 in; a1 = the running thread; at, t0, t1, k0, k1 scratch (k0 / k1 are safe because no interrupt can come). No
 * stack frame, and none is possible: sp and ra must be stored as the caller left them. Edge cases: ~D_80054B00 is made with xor
 * and -1; D_80054B00 bits 22..31 have no effect (andi 0x3F). Hazards: nop after beqz is the branch delay slot; one nop follows
 * cfc1. Nothing else needs one.
 * Callers (jal words of the whole ROM: 6; no j, no address word), names in brackets inferred from Revenge's twins:
 * func_80036B90 (osJamMesg) and func_80036E00 (osSendMesg) with the queue of blocked senders, func_80036CD0 (osRecvMesg) with the
 * queue of blocked receivers, func_80037610 (osSetThreadPri), func_800376E0 (osStartThread) and func_80037840 (osYieldThread) with
 * the run queue D_800537C8. func_80037840 also passes 2 in a1, which is ignored. Nobody passes 0 in this game.
 * No C: it must store the live callee-saved registers, sp and ra with no frame of its own, and read Status and FCSR. The model
 * below is the same routine except for one thing a compiler cannot avoid: its own stack frame, so it stores an sp that is
 * lower by the frame (the test adds the frame size; everything else is equal). */
#ifdef NON_MATCHING
#include "common.h"

typedef struct {
    u64 at, v0, v1, a0, a1, a2, a3;                     /* +20..+50 */
    u64 t0, t1, t2, t3, t4, t5, t6, t7;                 /* +58..+90 */
    u64 s0, s1, s2, s3, s4, s5, s6, s7;                 /* +98..+D0 */
    u64 t8, t9, gp, sp, s8, ra, lo, hi;                 /* +D8..+110 */
    u32 sr, pc, cause, badvaddr, rcp, fpcsr;            /* +118..+12C */
    f64 fp0, fp2, fp4, fp6, fp8, fp10, fp12, fp14;      /* +130..+168 */
    f64 fp16, fp18, fp20, fp22, fp24, fp26, fp28, fp30; /* +170..+1A8 */
} OSThreadContext;
typedef struct OSThread {
    struct OSThread *next;   /* +00 next thread on the same queue */
    s32 priority;            /* +04 */
    struct OSThread **queue; /* +08 the queue it is on */
    struct OSThread *tlnext; /* +0C next in the list of all threads */
    u16 state;               /* +10 1 stopped, 2 runnable, 4 running, 8 waiting */
    u16 flags;               /* +12 1 break, 2 fault */
    s32 id;                  /* +14 */
    s32 fp;                  /* +18 not 0: the thread has used the FPU */
    s32 pad;                 /* +1C */
    OSThreadContext context; /* +20 */
} OSThread;

#define SR_EXL 0x00000002
#define SR_IMASK 0x0000FF00

extern OSThread *D_800537D0; /* the running thread */
extern u32 D_80054B00;       /* the interrupts the OS allows: CPU lines in bits 8..15, RCP lines in bits 16..21 */
extern vu32 D_A430000C;      /* MI_INTR_MASK: the RCP interrupts that are on now */
void func_8003CEE4(OSThread **queue, OSThread *thread); /* insert by priority */
void func_8003CF44(void);                               /* start the next thread; never returns */

static inline u32 getStatus(void) {
    u32 v;
    __asm__ __volatile__(".set noreorder\n\tmfc0 %0, $12\n\t.set reorder" : "=r"(v));
    return v;
}
static inline u32 getFpcCsr(void) {
    u32 v;
    __asm__ __volatile__(".set noreorder\n\tcfc1 %0, $31\n\tnop\n\t.set reorder" : "=r"(v));
    return v;
}
/* store one live register, all 64 bits */
#define SAVE_GPR(reg, field) __asm__ __volatile__("sd " reg ", %0" : "=m"(field))
#define SAVE_FPR(reg, field) __asm__ __volatile__("sdc1 " reg ", %0" : "=m"(field))

void func_8003CDDC(OSThread **queue) {
    OSThread *t = D_800537D0;
    OSThreadContext *c = &t->context;
    u32 lines;
    u32 rcp;

    c->sr = getStatus() | SR_EXL;

    /* The caller's registers, live (the original has no frame, so its sp is the caller's too). */
    SAVE_GPR("$16", c->s0); SAVE_GPR("$17", c->s1); SAVE_GPR("$18", c->s2); SAVE_GPR("$19", c->s3);
    SAVE_GPR("$20", c->s4); SAVE_GPR("$21", c->s5); SAVE_GPR("$22", c->s6); SAVE_GPR("$23", c->s7);
    SAVE_GPR("$28", c->gp); SAVE_GPR("$29", c->sp); SAVE_GPR("$30", c->s8); SAVE_GPR("$31", c->ra);
    __asm__ __volatile__("sw $31, %0" : "=m"(c->pc)); /* go on where the call returns to */

    if (t->fp != 0) {
        c->fpcsr = getFpcCsr();
        SAVE_FPR("$f20", c->fp20); SAVE_FPR("$f22", c->fp22); SAVE_FPR("$f24", c->fp24);
        SAVE_FPR("$f26", c->fp26); SAVE_FPR("$f28", c->fp28); SAVE_FPR("$f30", c->fp30);
    }

    /* What func_8003CF44 had masked out goes back in: these lines belong to the thread, only the OS forbids them now. */
    lines = c->sr & SR_IMASK;
    if (lines != 0) {
        lines |= ~D_80054B00 & SR_IMASK;
        c->sr = (c->sr & ~SR_IMASK) | lines;
    }
    rcp = D_A430000C;
    if (rcp != 0) {
        rcp |= ~(D_80054B00 >> 16) & 0x3F & c->rcp;
    }
    c->rcp = rcp;

    if (queue != NULL) {
        func_8003CEE4(queue, t);
    }
    func_8003CF44();
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl func_8003CDDC\n"
    ".ent func_8003CDDC\n"
    "func_8003CDDC:\n"
    "lui $a1, %hi(D_800537D0)\n"
    "lw $a1, %lo(D_800537D0)($a1)\n"
    "mfc0 $t0, $12\n"
    "ori $t0, $t0, 0x2\n"
    "sw $t0, 0x118($a1)\n"
    "sd $s0, 0x98($a1)\n"
    "sd $s1, 0xA0($a1)\n"
    "sd $s2, 0xA8($a1)\n"
    "sd $s3, 0xB0($a1)\n"
    "sd $s4, 0xB8($a1)\n"
    "sd $s5, 0xC0($a1)\n"
    "sd $s6, 0xC8($a1)\n"
    "sd $s7, 0xD0($a1)\n"
    "sd $gp, 0xE8($a1)\n"
    "sd $sp, 0xF0($a1)\n"
    "sd $fp, 0xF8($a1)\n"
    "sd $ra, 0x100($a1)\n"
    "sw $ra, 0x11C($a1)\n"
    "lw $k1, 0x18($a1)\n"
    "beqz $k1, .L8003CE54\n"
    "nop\n"
    "cfc1 $k1, $31\n"
    "nop\n"
    "sw $k1, 0x12C($a1)\n"
    "sdc1 $f20, 0x180($a1)\n"
    "sdc1 $f22, 0x188($a1)\n"
    "sdc1 $f24, 0x190($a1)\n"
    "sdc1 $f26, 0x198($a1)\n"
    "sdc1 $f28, 0x1A0($a1)\n"
    "sdc1 $f30, 0x1A8($a1)\n"
    ".L8003CE54:\n"
    "lw $k1, 0x118($a1)\n"
    "andi $t1, $k1, 0xFF00\n"
    "beqz $t1, .L8003CE94\n"
    "nop\n"
    "lui $t0, %hi(D_80054B00)\n"
    "addiu $t0, $t0, %lo(D_80054B00)\n"
    "lw $t0, 0x0($t0)\n"
    "addiu $at, $zero, -0x1\n"
    "xor $t0, $t0, $at\n"
    "andi $t0, $t0, 0xFF00\n"
    "or $t1, $t1, $t0\n"
    "lui $at, (0xFFFF00FF >> 16)\n"
    "ori $at, $at, (0xFFFF00FF & 0xFFFF)\n"
    "and $k1, $k1, $at\n"
    "or $k1, $k1, $t1\n"
    "sw $k1, 0x118($a1)\n"
    ".L8003CE94:\n"
    "lui $k1, %hi(D_A430000C)\n"
    "lw $k1, %lo(D_A430000C)($k1)\n"
    "beqz $k1, .L8003CECC\n"
    "nop\n"
    "lui $k0, %hi(D_80054B00)\n"
    "addiu $k0, $k0, %lo(D_80054B00)\n"
    "lw $k0, 0x0($k0)\n"
    "srl $k0, $k0, 16\n"
    "addiu $at, $zero, -0x1\n"
    "xor $k0, $k0, $at\n"
    "andi $k0, $k0, 0x3F\n"
    "lw $t0, 0x128($a1)\n"
    "and $k0, $k0, $t0\n"
    "or $k1, $k1, $k0\n"
    ".L8003CECC:\n"
    "beqz $a0, .L8003CEDC\n"
    "sw $k1, 0x128($a1)\n"
    "jal func_8003CEE4\n"
    "nop\n"
    ".L8003CEDC:\n"
    "j func_8003CF44\n"
    "nop\n"
    ".end func_8003CDDC\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
