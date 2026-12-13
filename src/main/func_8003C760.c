/* @header
 * func_8003C760
 * VRAM 0x8003C760 | ROM 0x3D360 | size 0x58C
 * asm: asm/nonmatchings/main/func_8003C760.s
 */
/* func_8003C760: the CPU exception and interrupt handler of the game: libultra __osExceptionPreamble (the first four instructions)
 * and __osException (inferred; exceptasm.s of libultra 2.0L, whose code equals the ROM's; 2.0J's does not). Two pieces of it lie behind its end, in func_8003CCEC: send_mesg and, entered by
 * the beq at 0x8003C964, handle_CpU (0x8003CDA8); the thread queue and dispatch routines func_8003CDDC..func_8003CF44 follow.
 * Compared with Revenge's __osExceptionPreamble (2.0I) the instructions are the same except for two: in the cart path the `li a0, 0x10` now
 * stands in the delay slot of its own jal and the beqz before it has a nop. So here the cart event is always posted as event 2,
 * also when no hook is installed (Revenge posts whatever a0 holds then).
 *
 * Preamble: lui / addiu k0 = func_8003C760 + 0x10, jr k0, nop. __osInitialize_common copies these 16 bytes (position independent)
 * to the exception vectors 0x80000000 (TLB refill), 0x80000080 (XTLB refill), 0x80000100 (cache error; the CPU takes it uncached) and 0x80000180
 * (everything else, interrupts too).
 * That copy is the only use of the address; nothing calls the routine. k0 and k1 belong to it (no thread keeps anything there).
 *
 * 1. Into the scratch record D_80097D08 (laid out as a thread): at, Status, t0, t1, t2; +0x18 = 0. Status &= ~3: IE off and EXL off: no
 *    interrupt can come, but a second exception in here would be taken as a normal one and overwrite the record and the thread.
 *    Cause is read once and dropped (the next instruction overwrites t0).
 * 2. k0 = D_800537D0, the running thread. at, t0..t2 and Status are copied from the scratch record (the 64-bit copy of +0x118 takes
 *    the scratch word +0x11C along; pc is written below), every other register is stored, HI and LO go through t0.
 * 3. Saved Status +0x118: if any IM bit (8..15) is on, the lines that D_80054B00 (__OSGlobalIntMask, inferred) forbids are put back
 *    (func_8003CF44 had masked them out); k1 = Status with IM & D_80054B00. RCP mask +0x128 = MI_INTR_MASK, and if that is
 *    not 0, the forbidden ones of the old +0x128. pc +0x11C = EPC. If +0x18 is not 0: FCSR and f0, f2 .. f30. Cause -> +0x120; state +0x10 = 2 (runnable).
 * 4. Cause.ExcCode (bits 2..6): 9 break -> flags +0x12 = 1, event 10, step 6. 11 coprocessor unusable -> 0x8003CDA8 (see func_8003CCEC). Any
 *    other but 0 -> fault: D_800537D4 = thread, state 1 (stopped), flags 2, BadVAddr -> +0x124, event 12, next thread; the thread stays off
 *    every queue for good. Events 10 and 12 have no queue in this game (func_80036F30 is never called with them) and nothing else
 *    in the ROM's code names D_800537D4: a fault silently stops the thread, and a break instruction is taken again and again, since
 *    pc still points at it (by reading).
 * 5. Interrupt (ExcCode 0): s0 = k1 & Cause; the highest line is served first. Bits 12..15 (or, if they are 0, bits 8..11 + 16) index the byte table
 *    D_80056420 (__osIntOffTable, inferred; 32 entries 00 14 18 18 1C*4 20*8 00 04 08 08 0C*4 10*8), its value the jump table jtbl_80056440 (9 entries).
 *      line   table  what
 *      8000   0x20   timer: Compare is read and written back (that acknowledges it), event 3.
 *      4000   0x1C   dropped (nothing acknowledges it; a line of development boards, inferred).
 *      2000   0x18   dropped likewise.
 *      1000   0x14   reset button (PreNMI): IM4 off in the thread's saved Status. If D_80054AFC (__osShutdown, inferred) is set already: step 6.
 *                    Else D_80054AFC = 1, event 14, IM4 off in the saved Status of the run queue's first thread too, step 6. The lines
 *                    below wait for the next exception. With an empty run queue the word changed would be the one at
 *                    0x800538D8 (0x118 behind the tail record D_800537C0, in the VI mode table); its ROM value 0x280 has no bit 0x1000.
 *      0800   0x10   cartridge / disk drive: hook D_80054B18 (entry 1 of __osHwIntTable D_80054B10, inferred: {function, stack pointer} of 8 bytes) if there
 *                    is one, with sp = its stack pointer; it returns not 0: step 6 at once. No hook, or 0: event 2.
 *      0400   0x0C   RCP: s1 = MI_INTR & (D_80054B00 >> 16); in this order, each with its acknowledge and event, until s1 is 0:
 *                    SP (1): SP_STATUS is read, 0x8008 written (clear interrupt and signal 3); SIG1 or SIG2 (0x300: yielded / task done): event 4, else event 11.
 *                    VI (8): VI_CURRENT = 0, event 7. AI (4): AI_STATUS = 1, event 6. SI (2): SI_STATUS = 0, event 5.
 *                    PI (0x10): PI_STATUS = 2; hook D_80054B38 (the record behind the table) with sp = its stack pointer and a0 = v0 (the interrupted
 *                    code's, or the thread woken last, or the other hook's result);
 *                    no hook, or it returns 0: event 8. DP (0x20): MI_MODE = 0x800, event 9.
 *                    An event that is pending but masked in D_80054B00 is neither acknowledged nor posted; MI_INTR_MASK and the thread's
 *                    +0x128 are not asked, so an event pending but masked only there is served along with the others.
 *      0200   0x08   software 2: Cause &= ~0x200 (from t0), event 1.
 *      0100   0x04   software 1: Cause &= ~0x100 (from t0), event 0.
 *      none   0x00   step 6.
 *    Both hooks are 0 in the ROM and no code in main or the overlays names D_80054B10 / D_80054B38 except this routine.
 *    Flaws kept from the original: the RCP path uses t0, which the software paths take for the Cause value (after an RCP interrupt they
 *    write D_80054B00 >> 16, normally 0x3F, to Cause, which clears both software lines); a hook may change t0 as well (C functions may), and then the software paths write its value with their line
 *    cleared (seen on the ROM with a hook that does); sp is not put back after a hook (it does not have to be, the
 *    handler keeps nothing on the stack and func_8003CF44 loads the thread's sp).
 * 6. 0x8003CC70: if the first thread of the run queue D_800537C8 has a higher priority (signed) than the interrupted one, that one is inserted
 *    by priority (func_8003CEE4, behind its equals), else (0x8003CCA4) it is put at the very head, before its equals, without
 *    touching its queue word +8. j func_8003CF44, which starts the first thread.
 * No stack of its own: the calls inside keep their return address in s2 (func_8003CCEC). Everything is reached by one path in and left by one
 * of three `j func_8003CF44`. An exception before the first thread runs (D_800537D0 = 0) would store to address 0x20.. (not mapped; by reading).
 * No C: it starts with nothing but k0 and k1 free, stores the interrupted registers, switches stacks, and uses mfc0 / mtc0 / cfc1.
 * The model below is complete and tested against the ROM, with four reservations: a compiler gives it a stack frame (it stores an sp that is
 * lower by the frame and writes below the interrupted sp), it needs a func_8003CCEC that keeps s2 as C does (the original's does not),
 * the PI hook's a0 is not reproduced, and it keeps the Cause value in a register that a hook cannot change (see the flaws). */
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
    u16 state;               /* +10 1 stopped, 2 runnable, 4 running, 8 waiting */
    u16 flags;               /* +12 1 break, 2 fault */
    s32 id;                  /* +14 */
    s32 fp;                  /* +18 not 0: uses the FPU */
    s32 pad;                 /* +1C */
    OSThreadContext context; /* +20 */
} OSThread;
typedef struct {
    s32 (*handler)();
    void *sp;                /* the stack the handler runs on */
} OSHWIntr;

extern OSThread D_80097D08;    /* scratch record for the first registers */
extern OSThread *D_800537C8;   /* run queue */
extern OSThread *D_800537D0;   /* the running thread */
extern OSThread *D_800537D4;   /* the last thread that faulted */
extern vu32 D_80054B00;        /* the interrupts the OS allows: CPU lines in bits 8..15, RCP lines in bits 16..21 */
extern vs32 D_80054AFC;        /* the reset button has been pressed */
extern OSHWIntr D_80054B10[5]; /* hooks; entry 1 = cartridge line */
extern OSHWIntr D_80054B38;    /* PI hook */
extern u8 D_80056420[32];      /* pending lines -> case */
extern vu32 D_A4040010;        /* SP_STATUS */
extern vu32 D_A4300000;        /* MI_MODE */
extern vu32 D_A4300008;        /* MI_INTR: pending RCP interrupts */
extern vu32 D_A430000C;        /* MI_INTR_MASK */
extern vu32 D_A4400010;        /* VI_CURRENT */
extern vu32 D_A450000C;        /* AI_STATUS */
extern vu32 D_A4600010;        /* PI_STATUS */
extern vu32 D_A4800018;        /* SI_STATUS */
void func_8003CCEC(s32 eventOffset);                    /* send_mesg: post an event */
void func_8003CEE4(OSThread **queue, OSThread *thread); /* insert by priority */
void func_8003CF44(void);                               /* start the first thread of the run queue; never returns */

#define EVENT(n) ((n) * 8) /* offset in the event table D_800A9848 */
#define EVENT_SW1 EVENT(0)
#define EVENT_SW2 EVENT(1)
#define EVENT_CART EVENT(2)
#define EVENT_COUNTER EVENT(3)
#define EVENT_SP EVENT(4)
#define EVENT_SI EVENT(5)
#define EVENT_AI EVENT(6)
#define EVENT_VI EVENT(7)
#define EVENT_PI EVENT(8)
#define EVENT_DP EVENT(9)
#define EVENT_CPU_BREAK EVENT(10)
#define EVENT_SP_BREAK EVENT(11)
#define EVENT_FAULT EVENT(12)
#define EVENT_PRENMI EVENT(14)

#define SR_IMASK 0x0000FF00
#define SR_CU1 0x20000000
#define LINE_SW1 0x0100
#define LINE_SW2 0x0200
#define LINE_RCP 0x0400
#define LINE_CART 0x0800
#define LINE_PRENMI 0x1000
#define LINE_IP5 0x2000
#define LINE_IP6 0x4000
#define LINE_TIMER 0x8000
#define RCP_SP 0x01
#define RCP_SI 0x02
#define RCP_AI 0x04
#define RCP_VI 0x08
#define RCP_PI 0x10
#define RCP_DP 0x20

/* CP0: BadVAddr 8, Compare 11, Status 12, Cause 13, EPC 14; FPU control register 31. */
#define CP0_READ(name, reg) static inline u32 name(void) { u32 v; __asm__ __volatile__(".set noreorder\n\tmfc0 %0, $" #reg "\n\t.set reorder" : "=r"(v)); return v; }
#define CP0_WRITE(name, reg) static inline void name(u32 v) { __asm__ __volatile__(".set noreorder\n\tmtc0 %0, $" #reg "\n\t.set reorder" : : "r"(v)); }
CP0_READ(getBadVAddr, 8)
CP0_READ(getCompare, 11)
CP0_WRITE(setCompare, 11)
CP0_READ(getCause, 13)
CP0_WRITE(setCause, 13)
CP0_READ(getEPC, 14)
static inline u32 getFpcCsr(void) { u32 v; __asm__ __volatile__(".set noreorder\n\tcfc1 %0, $31\n\tnop\n\t.set reorder" : "=r"(v)); return v; }
static inline u32 getV0(void) { u32 v; __asm__ __volatile__("move %0, $2" : "=r"(v)); return v; }
static inline void setSp(void *sp) { __asm__ __volatile__("move $29, %0" : : "r"(sp)); }

/* One register of the interrupted code into the thread at k0, all 64 bits; a register of the scratch record (t0) into the thread (k0), over t1. */
#define SAVE(reg, off) "sd $" #reg ", " #off "($26)\n\t"
#define SAVEF(reg, off) "sdc1 $f" #reg ", " #off "($26)\n\t"
#define COPY(off) "ld $9, " #off "($8)\n\tsd $9, " #off "($26)\n\t"
#define NOREORDER ".set noreorder\n\t.set noat\n\t"
#define REORDER ".set at\n\t.set reorder"

/* 6. Back to the run queue: behind its equals if somebody more important waits there, otherwise at the very head; then the first thread
   of the queue runs. func_8003CF44 never returns. */
static inline void runAtHead(OSThread *t) {
    t->next = D_800537C8;
    D_800537C8 = t;
    func_8003CF44();
}

static inline void redispatch(OSThread *t) {
    if (t->priority < D_800537C8->priority) {
        func_8003CEE4(&D_800537C8, t);
        func_8003CF44();
    } else {
        runAtHead(t);
    }
}

/* 7. Any other exception stops the thread. */
static inline void fault(OSThread *t) {
    D_800537D4 = t;
    t->state = 1;
    t->flags = 2;
    t->context.badvaddr = getBadVAddr();
    func_8003CCEC(EVENT_FAULT);
    func_8003CF44();
}

/* Entered through the copies of the preamble at the exception vectors, with every register but k0 / k1 belonging to the interrupted code. */
void func_8003C760(void) {
    register OSThread *k0 asm("$26");
    OSThread *t;        /* the interrupted thread (k0 in the original) */
    u32 enabled;        /* k1: its Status, IM cut to what the OS allows */
    u32 cause;          /* t0: the Cause value; the RCP path overwrites it */
    u32 lines;          /* s0: CPU lines still to serve */
    u32 rcp;            /* s1: RCP interrupts still to serve */
    u32 bits;
    s32 index;

    /* 1. at, Status, t0..t2 into the scratch record; Status.IE and EXL off; a Cause read that nobody uses. */
    k0 = &D_80097D08;
    __asm__ __volatile__(NOREORDER
        SAVE(1, 0x20)
        "mfc0 $27, $12\n\tsw $27, 0x118($26)\n\t"
        "addiu $1, $0, -4\n\tand $27, $27, $1\n\tmtc0 $27, $12\n\t"
        SAVE(8, 0x58) SAVE(9, 0x60) SAVE(10, 0x68)
        "sw $0, 0x18($26)\n\t"
        "mfc0 $8, $13\n\t"
        "move $8, $26\n\t"
        REORDER : : "r"(k0) : "$8", "$27");

    /* 2. The whole register set into the running thread. */
    k0 = D_800537D0;
    __asm__ __volatile__(NOREORDER
        COPY(0x20) COPY(0x118) COPY(0x58) COPY(0x60) COPY(0x68)
        SAVE(2, 0x28) SAVE(3, 0x30) SAVE(4, 0x38) SAVE(5, 0x40) SAVE(6, 0x48) SAVE(7, 0x50)
        SAVE(11, 0x70) SAVE(12, 0x78) SAVE(13, 0x80) SAVE(14, 0x88) SAVE(15, 0x90)
        SAVE(16, 0x98) SAVE(17, 0xA0) SAVE(18, 0xA8) SAVE(19, 0xB0) SAVE(20, 0xB8) SAVE(21, 0xC0) SAVE(22, 0xC8) SAVE(23, 0xD0)
        SAVE(24, 0xD8) SAVE(25, 0xE0) SAVE(28, 0xE8) SAVE(29, 0xF0) SAVE(30, 0xF8) SAVE(31, 0x100)
        "mflo $8\n\t" SAVE(8, 0x108)
        "mfhi $8\n\t" SAVE(8, 0x110)
        REORDER : : "r"(k0) : "$8", "$9");
    t = k0;

    /* 3. What func_8003CF44 had masked out of Status and the RCP mask goes back in: the OS forbids it, not the thread. */
    enabled = t->context.sr;
    bits = enabled & SR_IMASK;
    if (bits != 0) {
        u32 allowed = D_80054B00;

        t->context.sr = (enabled & ~SR_IMASK) | bits | (~allowed & SR_IMASK);
        enabled = (enabled & ~SR_IMASK) | (bits & allowed);
    }
    rcp = D_A430000C;
    if (rcp != 0) {
        rcp |= ~(D_80054B00 >> 16) & 0x3F & t->context.rcp;
    }
    t->context.rcp = rcp;
    t->context.pc = getEPC();
    if (t->fp != 0) {
        t->context.fpcsr = getFpcCsr();
        k0 = t;
        __asm__ __volatile__(NOREORDER
            SAVEF(0, 0x130) SAVEF(2, 0x138) SAVEF(4, 0x140) SAVEF(6, 0x148) SAVEF(8, 0x150) SAVEF(10, 0x158) SAVEF(12, 0x160) SAVEF(14, 0x168)
            SAVEF(16, 0x170) SAVEF(18, 0x178) SAVEF(20, 0x180) SAVEF(22, 0x188) SAVEF(24, 0x190) SAVEF(26, 0x198) SAVEF(28, 0x1A0) SAVEF(30, 0x1A8)
            REORDER : : "r"(k0));
    }

    /* 4. What kind of exception? */
    cause = getCause();
    t->context.cause = cause;
    t->state = 2;                            /* runnable */
    switch (cause & 0x7C) {
    case 9 << 2:                             /* break */
        t->flags = 1;
        func_8003CCEC(EVENT_CPU_BREAK);
        redispatch(t);
        return;
    case 11 << 2:                            /* coprocessor unusable: this block is the second piece of func_8003CCEC */
        if ((cause & 0x30000000) >> 28 != 1) {
            fault(t);
            return;
        }
        t->fp = 1;
        t->context.sr |= SR_CU1;
        runAtHead(t);
        return;
    case 0:                                  /* interrupt */
        break;
    default:
        fault(t);
        return;
    }

    /* 5. Serve the lines that are both pending and enabled, the highest first. */
    lines = enabled & cause;
    for (;;) {
        bits = lines & SR_IMASK;
        index = bits >> 12;                  /* 8000 4000 2000 1000 -> 1..15 */
        if (index == 0) {
            index = (bits >> 8) + 16;        /* 0800 0400 0200 0100 -> 17..31; nothing left -> 16 */
        }
        switch (D_80056420[index]) {         /* the value is the offset in the jump table jtbl_80056440 */
        case 0x00:                           /* nothing left */
            redispatch(t);
            return;

        case 0x18:
            lines &= ~LINE_IP5;
            break;

        case 0x1C:
            lines &= ~LINE_IP6;
            break;

        case 0x20:                           /* timer */
            setCompare(getCompare());        /* writing Compare acknowledges it */
            func_8003CCEC(EVENT_COUNTER);
            lines &= ~LINE_TIMER;
            break;

        case 0x10:                           /* cartridge */
            lines &= ~LINE_CART;
            if (D_80054B10[1].handler != NULL) {
                s32 (*hook)() = D_80054B10[1].handler;

                setSp(D_80054B10[1].sp);
                if (hook() != 0) {
                    redispatch(t);
                    return;
                }
            }
            func_8003CCEC(EVENT_CART);
            break;

        case 0x0C:                           /* RCP */
            rcp = D_A4300008;
            cause = D_80054B00 >> 16;        /* t0: the Cause value is gone (kept from the original; a hook's t0 is not) */
            rcp &= cause;
            /* the original leaves this chain as soon as rcp is 0; the tests that follow would all fail then */
            if (rcp & RCP_SP) {
                u32 status;

                rcp &= ~RCP_SP & 0x3F;
                status = D_A4040010;
                D_A4040010 = 0x8008;         /* clear the interrupt and signal 3 */
                if (status & 0x300) {        /* signal 1 or 2: yielded or task done */
                    func_8003CCEC(EVENT_SP);
                } else {
                    func_8003CCEC(EVENT_SP_BREAK);
                }
            }
            if (rcp & RCP_VI) {
                rcp &= ~RCP_VI & 0x3F;
                D_A4400010 = 0;
                func_8003CCEC(EVENT_VI);
            }
            if (rcp & RCP_AI) {
                rcp &= ~RCP_AI & 0x3F;
                D_A450000C = 1;
                func_8003CCEC(EVENT_AI);
            }
            if (rcp & RCP_SI) {
                rcp &= ~RCP_SI & 0x3F;
                D_A4800018 = 0;
                func_8003CCEC(EVENT_SI);
            }
            if (rcp & RCP_PI) {
                s32 done = 0;

                rcp &= ~RCP_PI & 0x3F;
                D_A4600010 = 2;
                if (D_80054B38.handler != NULL) {
                    s32 (*hook)() = D_80054B38.handler;

                    setSp(D_80054B38.sp);
                    done = hook(getV0());    /* the original passes whatever v0 holds (not reproduced here) */
                }
                if (done == 0) {
                    func_8003CCEC(EVENT_PI);
                }
            }
            if (rcp & RCP_DP) {
                rcp &= ~RCP_DP & 0x3F;
                D_A4300000 = 0x800;
                func_8003CCEC(EVENT_DP);
            }
            lines &= ~LINE_RCP;
            break;

        case 0x14:                           /* the reset button */
            t->context.sr &= ~LINE_PRENMI;   /* this thread does not take it again */
            if (D_80054AFC == 0) {
                D_80054AFC = 1;
                func_8003CCEC(EVENT_PRENMI);
                D_800537C8->context.sr &= ~LINE_PRENMI; /* nor does the thread that comes first now */
            }
            redispatch(t);
            return;

        case 0x08:                           /* software 2 */
            cause &= ~LINE_SW2;
            setCause(cause);
            func_8003CCEC(EVENT_SW2);
            lines &= ~LINE_SW2;
            break;

        case 0x04:                           /* software 1 */
            cause &= ~LINE_SW1;
            setCause(cause);
            func_8003CCEC(EVENT_SW1);
            lines &= ~LINE_SW1;
            break;
        }
    }
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl func_8003C760\n"
    ".ent func_8003C760\n"
    "func_8003C760:\n"
    "lui $k0, %hi(func_8003C760 + 0x10)\n"
    "addiu $k0, $k0, %lo(func_8003C760 + 0x10)\n"
    "jr $k0\n"
    "nop\n"
    "lui $k0, %hi(D_80097D08)\n"
    "addiu $k0, $k0, %lo(D_80097D08)\n"
    "sd $at, 0x20($k0)\n"
    "mfc0 $k1, $12\n"
    "sw $k1, 0x118($k0)\n"
    "addiu $at, $zero, -0x4\n"
    "and $k1, $k1, $at\n"
    "mtc0 $k1, $12\n"
    "sd $t0, 0x58($k0)\n"
    "sd $t1, 0x60($k0)\n"
    "sd $t2, 0x68($k0)\n"
    "sw $zero, 0x18($k0)\n"
    "mfc0 $t0, $13\n"
    "addu $t0, $k0, $zero\n"
    "lui $k0, %hi(D_800537D0)\n"
    "lw $k0, %lo(D_800537D0)($k0)\n"
    "ld $t1, 0x20($t0)\n"
    "sd $t1, 0x20($k0)\n"
    "ld $t1, 0x118($t0)\n"
    "sd $t1, 0x118($k0)\n"
    "ld $t1, 0x58($t0)\n"
    "sd $t1, 0x58($k0)\n"
    "ld $t1, 0x60($t0)\n"
    "sd $t1, 0x60($k0)\n"
    "ld $t1, 0x68($t0)\n"
    "sd $t1, 0x68($k0)\n"
    "sd $v0, 0x28($k0)\n"
    "sd $v1, 0x30($k0)\n"
    "sd $a0, 0x38($k0)\n"
    "sd $a1, 0x40($k0)\n"
    "sd $a2, 0x48($k0)\n"
    "sd $a3, 0x50($k0)\n"
    "sd $t3, 0x70($k0)\n"
    "sd $t4, 0x78($k0)\n"
    "sd $t5, 0x80($k0)\n"
    "sd $t6, 0x88($k0)\n"
    "sd $t7, 0x90($k0)\n"
    "sd $s0, 0x98($k0)\n"
    "sd $s1, 0xA0($k0)\n"
    "sd $s2, 0xA8($k0)\n"
    "sd $s3, 0xB0($k0)\n"
    "sd $s4, 0xB8($k0)\n"
    "sd $s5, 0xC0($k0)\n"
    "sd $s6, 0xC8($k0)\n"
    "sd $s7, 0xD0($k0)\n"
    "sd $t8, 0xD8($k0)\n"
    "sd $t9, 0xE0($k0)\n"
    "sd $gp, 0xE8($k0)\n"
    "sd $sp, 0xF0($k0)\n"
    "sd $fp, 0xF8($k0)\n"
    "sd $ra, 0x100($k0)\n"
    "mflo $t0\n"
    "sd $t0, 0x108($k0)\n"
    "mfhi $t0\n"
    "sd $t0, 0x110($k0)\n"
    "lw $k1, 0x118($k0)\n"
    "andi $t1, $k1, 0xFF00\n"
    "beqz $t1, .L8003C8A4\n"
    "nop\n"
    "lui $t0, %hi(D_80054B00)\n"
    "addiu $t0, $t0, %lo(D_80054B00)\n"
    "lw $t0, 0x0($t0)\n"
    "addiu $at, $zero, -0x1\n"
    "xor $t2, $t0, $at\n"
    "andi $t2, $t2, 0xFF00\n"
    "or $t4, $t1, $t2\n"
    "lui $at, (0xFFFF00FF >> 16)\n"
    "ori $at, $at, (0xFFFF00FF & 0xFFFF)\n"
    "and $t3, $k1, $at\n"
    "or $t3, $t3, $t4\n"
    "sw $t3, 0x118($k0)\n"
    "andi $t0, $t0, 0xFF00\n"
    "and $t1, $t1, $t0\n"
    "lui $at, (0xFFFF00FF >> 16)\n"
    "ori $at, $at, (0xFFFF00FF & 0xFFFF)\n"
    "and $k1, $k1, $at\n"
    "or $k1, $k1, $t1\n"
    ".L8003C8A4:\n"
    "lui $t1, %hi(D_A430000C)\n"
    "lw $t1, %lo(D_A430000C)($t1)\n"
    "beqz $t1, .L8003C8DC\n"
    "nop\n"
    "lui $t0, %hi(D_80054B00)\n"
    "addiu $t0, $t0, %lo(D_80054B00)\n"
    "lw $t0, 0x0($t0)\n"
    "srl $t0, $t0, 16\n"
    "addiu $at, $zero, -0x1\n"
    "xor $t0, $t0, $at\n"
    "andi $t0, $t0, 0x3F\n"
    "lw $t4, 0x128($k0)\n"
    "and $t0, $t0, $t4\n"
    "or $t1, $t1, $t0\n"
    ".L8003C8DC:\n"
    "sw $t1, 0x128($k0)\n"
    "mfc0 $t0, $14\n"
    "sw $t0, 0x11C($k0)\n"
    "lw $t0, 0x18($k0)\n"
    "beqz $t0, .L8003C940\n"
    "nop\n"
    "cfc1 $t0, $31\n"
    "nop\n"
    "sw $t0, 0x12C($k0)\n"
    "sdc1 $f0, 0x130($k0)\n"
    "sdc1 $f2, 0x138($k0)\n"
    "sdc1 $f4, 0x140($k0)\n"
    "sdc1 $f6, 0x148($k0)\n"
    "sdc1 $f8, 0x150($k0)\n"
    "sdc1 $f10, 0x158($k0)\n"
    "sdc1 $f12, 0x160($k0)\n"
    "sdc1 $f14, 0x168($k0)\n"
    "sdc1 $f16, 0x170($k0)\n"
    "sdc1 $f18, 0x178($k0)\n"
    "sdc1 $f20, 0x180($k0)\n"
    "sdc1 $f22, 0x188($k0)\n"
    "sdc1 $f24, 0x190($k0)\n"
    "sdc1 $f26, 0x198($k0)\n"
    "sdc1 $f28, 0x1A0($k0)\n"
    "sdc1 $f30, 0x1A8($k0)\n"
    ".L8003C940:\n"
    "mfc0 $t0, $13\n"
    "sw $t0, 0x120($k0)\n"
    "addiu $t1, $zero, 0x2\n"
    "sh $t1, 0x10($k0)\n"
    "andi $t1, $t0, 0x7C\n"
    "addiu $t2, $zero, 0x24\n"
    "beq $t1, $t2, .L8003CC58\n"
    "nop\n"
    "addiu $t2, $zero, 0x2C\n"
    ".word 0x112A0110 /* beq .L8003CDA8: target outside this function */\n"
    "nop\n"
    "addiu $t2, $zero, 0x0\n"
    "bne $t1, $t2, .L8003CCBC\n"
    "nop\n"
    "and $s0, $k1, $t0\n"
    ".L8003C97C:\n"
    "andi $t1, $s0, 0xFF00\n"
    "srl $t2, $t1, 12\n"
    "bnez $t2, .L8003C994\n"
    "nop\n"
    "srl $t2, $t1, 8\n"
    "addi $t2, $t2, 0x10\n"
    ".L8003C994:\n"
    "lui $at, %hi(D_80056420)\n"
    "addu $at, $at, $t2\n"
    "lbu $t2, %lo(D_80056420)($at)\n"
    "lui $at, %hi(jtbl_80056440)\n"
    "addu $at, $at, $t2\n"
    "lw $t2, %lo(jtbl_80056440)($at)\n"
    "jr $t2\n"
    "nop\n"
    "addiu $at, $zero, -0x2001\n"
    "b .L8003C97C\n"
    "and $s0, $s0, $at\n"
    "addiu $at, $zero, -0x4001\n"
    "b .L8003C97C\n"
    "and $s0, $s0, $at\n"
    "mfc0 $t1, $11\n"
    "mtc0 $t1, $11\n"
    "addiu $a0, $zero, 0x18\n"
    "jal func_8003CCEC\n"
    "nop\n"
    "lui $at, (0xFFFF7FFF >> 16)\n"
    "ori $at, $at, (0xFFFF7FFF & 0xFFFF)\n"
    "b .L8003C97C\n"
    "and $s0, $s0, $at\n"
    "addiu $at, $zero, -0x801\n"
    "and $s0, $s0, $at\n"
    "lui $t1, %hi(D_80054B10)\n"
    "addiu $t1, $t1, %lo(D_80054B10)\n"
    "addi $t1, $t1, 0x8\n"
    "lw $t2, 0x0($t1)\n"
    "beqz $t2, .L8003CA28\n"
    "nop\n"
    "jalr $t2\n"
    "lw $sp, 0x4($t1)\n"
    "beqz $v0, .L8003CA28\n"
    "nop\n"
    "b .L8003CC70\n"
    "nop\n"
    ".L8003CA28:\n"
    "jal func_8003CCEC\n"
    "addiu $a0, $zero, 0x10\n"
    "b .L8003C97C\n"
    "nop\n"
    "lui $s1, %hi(D_A4300008)\n"
    "lw $s1, %lo(D_A4300008)($s1)\n"
    "lui $t0, %hi(D_80054B00)\n"
    "addiu $t0, $t0, %lo(D_80054B00)\n"
    "lw $t0, 0x0($t0)\n"
    "srl $t0, $t0, 16\n"
    "and $s1, $s1, $t0\n"
    "andi $t1, $s1, 0x1\n"
    "beqz $t1, .L8003CAAC\n"
    "nop\n"
    "andi $s1, $s1, 0x3E\n"
    "lui $t4, %hi(D_A4040010)\n"
    "lw $t4, %lo(D_A4040010)($t4)\n"
    "ori $t1, $zero, 0x8008\n"
    "lui $at, %hi(D_A4040010)\n"
    "sw $t1, %lo(D_A4040010)($at)\n"
    "andi $t4, $t4, 0x300\n"
    "beqz $t4, .L8003CA9C\n"
    "nop\n"
    "jal func_8003CCEC\n"
    "addiu $a0, $zero, 0x20\n"
    "beqz $s1, .L8003CBA0\n"
    "nop\n"
    "b .L8003CAAC\n"
    "nop\n"
    ".L8003CA9C:\n"
    "jal func_8003CCEC\n"
    "addiu $a0, $zero, 0x58\n"
    "beqz $s1, .L8003CBA0\n"
    "nop\n"
    ".L8003CAAC:\n"
    "andi $t1, $s1, 0x8\n"
    "beqz $t1, .L8003CAD4\n"
    "nop\n"
    "andi $s1, $s1, 0x37\n"
    "lui $at, %hi(D_A4400010)\n"
    "sw $zero, %lo(D_A4400010)($at)\n"
    "jal func_8003CCEC\n"
    "addiu $a0, $zero, 0x38\n"
    "beqz $s1, .L8003CBA0\n"
    "nop\n"
    ".L8003CAD4:\n"
    "andi $t1, $s1, 0x4\n"
    "beqz $t1, .L8003CB00\n"
    "nop\n"
    "andi $s1, $s1, 0x3B\n"
    "addiu $t1, $zero, 0x1\n"
    "lui $at, %hi(D_A450000C)\n"
    "sw $t1, %lo(D_A450000C)($at)\n"
    "jal func_8003CCEC\n"
    "addiu $a0, $zero, 0x30\n"
    "beqz $s1, .L8003CBA0\n"
    "nop\n"
    ".L8003CB00:\n"
    "andi $t1, $s1, 0x2\n"
    "beqz $t1, .L8003CB28\n"
    "nop\n"
    "andi $s1, $s1, 0x3D\n"
    "lui $at, %hi(D_A4800018)\n"
    "sw $zero, %lo(D_A4800018)($at)\n"
    "jal func_8003CCEC\n"
    "addiu $a0, $zero, 0x28\n"
    "beqz $s1, .L8003CBA0\n"
    "nop\n"
    ".L8003CB28:\n"
    "andi $t1, $s1, 0x10\n"
    "beqz $t1, .L8003CB7C\n"
    "nop\n"
    "andi $s1, $s1, 0x2F\n"
    "addiu $t1, $zero, 0x2\n"
    "lui $at, %hi(D_A4600010)\n"
    "sw $t1, %lo(D_A4600010)($at)\n"
    "lui $t1, %hi(D_80054B38)\n"
    "addiu $t1, $t1, %lo(D_80054B38)\n"
    "lw $t2, 0x0($t1)\n"
    "beqz $t2, .L8003CB6C\n"
    "nop\n"
    "lw $sp, 0x4($t1)\n"
    "jalr $t2\n"
    "addu $a0, $v0, $zero\n"
    "bnez $v0, .L8003CB74\n"
    "nop\n"
    ".L8003CB6C:\n"
    "jal func_8003CCEC\n"
    "addiu $a0, $zero, 0x40\n"
    ".L8003CB74:\n"
    "beqz $s1, .L8003CBA0\n"
    "nop\n"
    ".L8003CB7C:\n"
    "andi $t1, $s1, 0x20\n"
    "beqz $t1, .L8003CBA0\n"
    "nop\n"
    "andi $s1, $s1, 0x1F\n"
    "addiu $t1, $zero, 0x800\n"
    "lui $at, %hi(D_A4300000)\n"
    "sw $t1, %lo(D_A4300000)($at)\n"
    "jal func_8003CCEC\n"
    "addiu $a0, $zero, 0x48\n"
    ".L8003CBA0:\n"
    "addiu $at, $zero, -0x401\n"
    "b .L8003C97C\n"
    "and $s0, $s0, $at\n"
    "lw $k1, 0x118($k0)\n"
    "addiu $at, $zero, -0x1001\n"
    "and $k1, $k1, $at\n"
    "sw $k1, 0x118($k0)\n"
    "lui $t1, %hi(D_80054AFC)\n"
    "addiu $t1, $t1, %lo(D_80054AFC)\n"
    "lw $t2, 0x0($t1)\n"
    "beqz $t2, .L8003CBDC\n"
    "nop\n"
    "addiu $at, $zero, -0x1001\n"
    "b .L8003CC70\n"
    "and $s0, $s0, $at\n"
    ".L8003CBDC:\n"
    "addiu $t2, $zero, 0x1\n"
    "sw $t2, 0x0($t1)\n"
    "jal func_8003CCEC\n"
    "addiu $a0, $zero, 0x70\n"
    "addiu $at, $zero, -0x1001\n"
    "and $s0, $s0, $at\n"
    "lui $t2, %hi(D_800537C8)\n"
    "lw $t2, %lo(D_800537C8)($t2)\n"
    "lw $k1, 0x118($t2)\n"
    "addiu $at, $zero, -0x1001\n"
    "and $k1, $k1, $at\n"
    "b .L8003CC70\n"
    "sw $k1, 0x118($t2)\n"
    "addiu $at, $zero, -0x201\n"
    "and $t0, $t0, $at\n"
    "mtc0 $t0, $13\n"
    "addiu $a0, $zero, 0x8\n"
    "jal func_8003CCEC\n"
    "nop\n"
    "addiu $at, $zero, -0x201\n"
    "b .L8003C97C\n"
    "and $s0, $s0, $at\n"
    "addiu $at, $zero, -0x101\n"
    "and $t0, $t0, $at\n"
    "mtc0 $t0, $13\n"
    "addiu $a0, $zero, 0x0\n"
    "jal func_8003CCEC\n"
    "nop\n"
    "addiu $at, $zero, -0x101\n"
    "b .L8003C97C\n"
    "and $s0, $s0, $at\n"
    ".L8003CC58:\n"
    "addiu $t1, $zero, 0x1\n"
    "sh $t1, 0x12($k0)\n"
    "jal func_8003CCEC\n"
    "addiu $a0, $zero, 0x50\n"
    "b .L8003CC70\n"
    "nop\n"
    ".L8003CC70:\n"
    "lw $t1, 0x4($k0)\n"
    "lui $t2, %hi(D_800537C8)\n"
    "lw $t2, %lo(D_800537C8)($t2)\n"
    "lw $t3, 0x4($t2)\n"
    "slt $at, $t1, $t3\n"
    "beqz $at, .L8003CCA4\n"
    "nop\n"
    "addu $a1, $k0, $zero\n"
    "lui $a0, %hi(D_800537C8)\n"
    "jal func_8003CEE4\n"
    "addiu $a0, $a0, %lo(D_800537C8)\n"
    "j func_8003CF44\n"
    "nop\n"
    ".L8003CCA4:\n"
    "lui $t1, %hi(D_800537C8)\n"
    "addiu $t1, $t1, %lo(D_800537C8)\n"
    "lw $t2, 0x0($t1)\n"
    "sw $t2, 0x0($k0)\n"
    "j func_8003CF44\n"
    "sw $k0, 0x0($t1)\n"
    ".L8003CCBC:\n"
    "lui $at, %hi(D_800537D4)\n"
    "sw $k0, %lo(D_800537D4)($at)\n"
    "addiu $t1, $zero, 0x1\n"
    "sh $t1, 0x10($k0)\n"
    "addiu $t1, $zero, 0x2\n"
    "sh $t1, 0x12($k0)\n"
    "mfc0 $t2, $8\n"
    "sw $t2, 0x124($k0)\n"
    "jal func_8003CCEC\n"
    "addiu $a0, $zero, 0x60\n"
    "j func_8003CF44\n"
    "nop\n"
    ".end func_8003C760\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
