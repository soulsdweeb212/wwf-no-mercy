/* @header
 * func_8003CF44
 * VRAM 0x8003CF44 | ROM 0x3DB44 | size 0x18C
 * asm: asm/nonmatchings/main/func_8003CF44.s
 */
/* func_8003CF44: libultra __osDispatchThread (inferred; the instructions are those of Revenge's __osDispatchThread), and behind its eret at
 * +0x17C (0x8003D0C0) __osCleanupThread (inferred). Starts the first thread of the run queue; never returns.
 *   1. thread = func_8003CF2C(&D_800537C8); D_800537D0 (running thread) = thread; its state +0x10 = 4 (running); k0 = thread.
 *   2. Status = the thread's +0x118 with the IM bits (8..15) ANDed with D_80054B00 (__OSGlobalIntMask, inferred); all other bits are the thread's. The saved
 *      Status has EXL (bit 1) set, so interrupts stay off until the eret (func_8003CDDC sets it, the exception handler saves
 *      it set, func_80037520 starts with 0xFF03; func_8003C760's own Status has it off, see there).
 *   3. at, v0 .. t9, gp, sp, s8, ra: 64-bit loads from +0x20 .. +0x100; LO +0x108 and HI +0x110 through k1; EPC = +0x11C.
 *   4. If +0x18 (uses the FPU) is not 0: FCSR = +0x12C, f0, f2 .. f30 = +0x130 .. +0x1A8 (the even registers as 64-bit pairs, FR = 0).
 *   5. MI_INTR_MASK (0xA430000C) = D_80056070[thread's +0x128 & (D_80054B00 >> 16)]: the table (64 u16, __osRcpImTable, inferred) holds for
 *      each of the 6 RCP lines the pair 10 (on) or 01 (off), so one store sets all six. The index is not cut to 6 bits: it
 *      stays below 64 because D_80054B00 is 0x003FFF01 at most (ROM value; func_8003D0D0 / func_8003D110 change bits 0x100C01
 *      only). The index shift and the table address are done in k0 / k1, which belong to the kernel.
 *   6. Four nops, eret: PC = EPC, EXL off. The nops let the CP0 writes (EPC, Status) settle, and the uncached store reach the bus (inferred).
 * k0 and k1 are lost; a thread never finds its own values there.
 * +0x17C: a0 = 0, jal func_8003E470 (osDestroyThread(NULL) = the running thread), two nops. func_80037520 (osCreateThread) stores
 * this address as the new thread's ra, so a thread function that returns ends its own thread. Nothing falls into it (the eret
 * never falls through); func_8003E470 jumps back to func_8003CF44 for the running thread and does not return here.
 * Edge cases kept: no check that the run queue holds a real thread. With an empty queue the tail record D_800537C0 {0, -1} would be taken
 * for a thread: the run queue becomes 0 and the state store (+0x10) lands in D_800537D0 itself (0x800537C0 -> 0x000437C0; the test runs it on both). A
 * thread with EXL clear and IE set in its saved Status could be interrupted in the middle of step 3 (by reading; no code here makes one).
 * Who comes here: jal from func_800376E0 (osStartThread, when no thread runs yet: from main) and func_8003E470 (the running thread destroyed
 * itself); j from func_8003CDDC and, three times, from func_8003C760. 6 places, all in main (jal / j scan of the whole ROM; no address word);
 * func_80037520 makes the address + 0x17C with lui / addiu. Names in brackets inferred from Revenge's twins.
 * No C: every register but k0 and k1 has to hold the thread's value at the eret, and mtc0 / ctc1 / mthi / eret have no C form. */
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
    struct OSThread *next;   /* +00 */
    s32 priority;            /* +04 */
    struct OSThread **queue; /* +08 */
    struct OSThread *tlnext; /* +0C */
    u16 state;               /* +10 4 = running */
    u16 flags;               /* +12 */
    s32 id;                  /* +14 */
    s32 fp;                  /* +18 not 0: uses the FPU */
    s32 pad;                 /* +1C */
    OSThreadContext context; /* +20 */
} OSThread;

#define SR_IMASK 0x0000FF00

extern OSThread *D_800537C8; /* run queue */
extern OSThread *D_800537D0; /* the running thread */
extern vu32 D_80054B00;      /* the interrupts the OS allows: CPU lines in bits 8..15, RCP lines in bits 16..21 */
extern u16 D_80056070[64];   /* 6-bit RCP mask -> set / clear word for MI_INTR_MASK */
extern vu32 D_A430000C;      /* MI_INTR_MASK */
OSThread *func_8003CF2C(OSThread **queue); /* take the first thread off a queue */
void func_8003E470(OSThread *thread);      /* destroy a thread; NULL: the running one */

static inline void setStatus(u32 v) { __asm__ __volatile__(".set noreorder\n\tmtc0 %0, $12\n\t.set reorder" : : "r"(v)); }
/* One register of the thread from byte offset `off` of the record at k0, all 64 bits. */
#define LOAD(reg, off) "ld $" #reg ", " #off "($26)\n\t"
#define LOADF(reg, off) "ldc1 $f" #reg ", " #off "($26)\n\t"

/* Emits nothing; the value has to be in its register here. */
#define KEEP(v) __asm__ __volatile__("" : "=r"(v) : "0"(v))

/* Starts the first thread of the run queue. From "restore" on only k0 and k1 may hold anything of this routine, so every
 * value lives in a variable pinned to one of the two. */
void func_8003CF44(void) {
    register OSThread *k0 asm("$26");
    register u32 k1 asm("$27");
    register vu32 *maskReg asm("$26");
    register u32 allowed asm("$26");
    OSThread *thread;

    thread = func_8003CF2C(&D_800537C8);
    D_800537D0 = thread;
    __asm__ __volatile__("");              /* emits nothing; without it gcc stores the state first, which an empty run queue shows: the tail record's +0x10 is D_800537D0 */
    thread->state = 4;
    k0 = thread;

    k1 = k0->context.sr;
    k1 = (k1 & ~SR_IMASK) | (k1 & SR_IMASK & D_80054B00);
    setStatus(k1);

    /* restore: the general registers (not k0, k1), then LO, HI and EPC through k1 */
    __asm__ __volatile__(
        ".set noreorder\n\t.set noat\n\t"
        LOAD(1, 0x20) LOAD(2, 0x28) LOAD(3, 0x30) LOAD(4, 0x38) LOAD(5, 0x40) LOAD(6, 0x48) LOAD(7, 0x50)
        LOAD(8, 0x58) LOAD(9, 0x60) LOAD(10, 0x68) LOAD(11, 0x70) LOAD(12, 0x78) LOAD(13, 0x80) LOAD(14, 0x88) LOAD(15, 0x90)
        LOAD(16, 0x98) LOAD(17, 0xA0) LOAD(18, 0xA8) LOAD(19, 0xB0) LOAD(20, 0xB8) LOAD(21, 0xC0) LOAD(22, 0xC8) LOAD(23, 0xD0)
        LOAD(24, 0xD8) LOAD(25, 0xE0) LOAD(28, 0xE8) LOAD(29, 0xF0) LOAD(30, 0xF8) LOAD(31, 0x100)
        LOAD(27, 0x108) "mtlo $27\n\t"
        LOAD(27, 0x110) "mthi $27\n\t"
        "lw $27, 0x11C($26)\n\tmtc0 $27, $14\n\t"
        ".set at\n\t.set reorder" : : "r"(k0) : "$27");

    /* the FPU, if the thread has ever used it */
    k1 = *(vs32 *)&k0->fp;
    if (k1 != 0) {
        __asm__ __volatile__(
            ".set noreorder\n\t"
            "lw $27, 0x12C($26)\n\tctc1 $27, $31\n\t"
            LOADF(0, 0x130) LOADF(2, 0x138) LOADF(4, 0x140) LOADF(6, 0x148) LOADF(8, 0x150) LOADF(10, 0x158) LOADF(12, 0x160) LOADF(14, 0x168)
            LOADF(16, 0x170) LOADF(18, 0x178) LOADF(20, 0x180) LOADF(22, 0x188) LOADF(24, 0x190) LOADF(26, 0x198) LOADF(28, 0x1A0) LOADF(30, 0x1A8)
            ".set reorder" : : "r"(k0) : "$27");
    }

    /* the RCP interrupts: those the thread wants and the OS allows; the table turns the 6 bits into the register's set / clear pairs */
    k1 = *(vu32 *)&k0->context.rcp;
    allowed = D_80054B00;                  /* k0 is free from here on */
    allowed >>= 16;
    k1 &= allowed;
    k1 <<= 1;
    allowed = (u32)D_80056070;
    KEEP(allowed);                         /* otherwise the address is folded into the load, which then needs at */
    k1 += allowed;
    k1 = *(u16 *)k1;                       /* D_80056070[mask] */
    maskReg = &D_A430000C;
    *maskReg = k1;

    __asm__ __volatile__(".set noreorder\n\tnop\n\tnop\n\tnop\n\tnop\n\teret\n\t.set reorder");
}

/* The three instructions behind the eret (func_8003CF44 + 0x17C): where a thread function that returns ends up. */
void func_8003D0C0(void) {
    func_8003E470(NULL);
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl func_8003CF44\n"
    ".ent func_8003CF44\n"
    "func_8003CF44:\n"
    "lui $a0, %hi(D_800537C8)\n"
    "jal func_8003CF2C\n"
    "addiu $a0, $a0, %lo(D_800537C8)\n"
    "lui $at, %hi(D_800537D0)\n"
    "sw $v0, %lo(D_800537D0)($at)\n"
    "addiu $t0, $zero, 0x4\n"
    "sh $t0, 0x10($v0)\n"
    "addu $k0, $v0, $zero\n"
    "lw $k1, 0x118($k0)\n"
    "lui $t0, %hi(D_80054B00)\n"
    "addiu $t0, $t0, %lo(D_80054B00)\n"
    "lw $t0, 0x0($t0)\n"
    "andi $t0, $t0, 0xFF00\n"
    "andi $t1, $k1, 0xFF00\n"
    "and $t1, $t1, $t0\n"
    "lui $at, (0xFFFF00FF >> 16)\n"
    "ori $at, $at, (0xFFFF00FF & 0xFFFF)\n"
    "and $k1, $k1, $at\n"
    "or $k1, $k1, $t1\n"
    "mtc0 $k1, $12\n"
    "ld $at, 0x20($k0)\n"
    "ld $v0, 0x28($k0)\n"
    "ld $v1, 0x30($k0)\n"
    "ld $a0, 0x38($k0)\n"
    "ld $a1, 0x40($k0)\n"
    "ld $a2, 0x48($k0)\n"
    "ld $a3, 0x50($k0)\n"
    "ld $t0, 0x58($k0)\n"
    "ld $t1, 0x60($k0)\n"
    "ld $t2, 0x68($k0)\n"
    "ld $t3, 0x70($k0)\n"
    "ld $t4, 0x78($k0)\n"
    "ld $t5, 0x80($k0)\n"
    "ld $t6, 0x88($k0)\n"
    "ld $t7, 0x90($k0)\n"
    "ld $s0, 0x98($k0)\n"
    "ld $s1, 0xA0($k0)\n"
    "ld $s2, 0xA8($k0)\n"
    "ld $s3, 0xB0($k0)\n"
    "ld $s4, 0xB8($k0)\n"
    "ld $s5, 0xC0($k0)\n"
    "ld $s6, 0xC8($k0)\n"
    "ld $s7, 0xD0($k0)\n"
    "ld $t8, 0xD8($k0)\n"
    "ld $t9, 0xE0($k0)\n"
    "ld $gp, 0xE8($k0)\n"
    "ld $sp, 0xF0($k0)\n"
    "ld $fp, 0xF8($k0)\n"
    "ld $ra, 0x100($k0)\n"
    "ld $k1, 0x108($k0)\n"
    "mtlo $k1\n"
    "ld $k1, 0x110($k0)\n"
    "mthi $k1\n"
    "lw $k1, 0x11C($k0)\n"
    "mtc0 $k1, $14\n"
    "lw $k1, 0x18($k0)\n"
    "beqz $k1, .L8003D074\n"
    "nop\n"
    "lw $k1, 0x12C($k0)\n"
    "ctc1 $k1, $31\n"
    "ldc1 $f0, 0x130($k0)\n"
    "ldc1 $f2, 0x138($k0)\n"
    "ldc1 $f4, 0x140($k0)\n"
    "ldc1 $f6, 0x148($k0)\n"
    "ldc1 $f8, 0x150($k0)\n"
    "ldc1 $f10, 0x158($k0)\n"
    "ldc1 $f12, 0x160($k0)\n"
    "ldc1 $f14, 0x168($k0)\n"
    "ldc1 $f16, 0x170($k0)\n"
    "ldc1 $f18, 0x178($k0)\n"
    "ldc1 $f20, 0x180($k0)\n"
    "ldc1 $f22, 0x188($k0)\n"
    "ldc1 $f24, 0x190($k0)\n"
    "ldc1 $f26, 0x198($k0)\n"
    "ldc1 $f28, 0x1A0($k0)\n"
    "ldc1 $f30, 0x1A8($k0)\n"
    ".L8003D074:\n"
    "lw $k1, 0x128($k0)\n"
    "lui $k0, %hi(D_80054B00)\n"
    "addiu $k0, $k0, %lo(D_80054B00)\n"
    "lw $k0, 0x0($k0)\n"
    "srl $k0, $k0, 16\n"
    "and $k1, $k1, $k0\n"
    "sll $k1, $k1, 1\n"
    "lui $k0, %hi(D_80056070)\n"
    "addiu $k0, $k0, %lo(D_80056070)\n"
    "addu $k1, $k1, $k0\n"
    "lhu $k1, 0x0($k1)\n"
    "lui $k0, (0xA430000C >> 16)\n"
    "ori $k0, $k0, (0xA430000C & 0xFFFF)\n"
    "sw $k1, 0x0($k0)\n"
    "nop\n"
    "nop\n"
    "nop\n"
    "nop\n"
    "eret\n"
    "addu $a0, $zero, $zero\n"
    "jal func_8003E470\n"
    "nop\n"
    "nop\n"
    ".end func_8003CF44\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
