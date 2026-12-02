/* @header
 * __osRestoreInt
 * VRAM 0x8002E960 | ROM 0x2F560 | size 0x1C
 * asm: asm/nonmatchings/main/__osRestoreInt.s
 * Originally func_8002E960 (its address name in decompdecomp's split assembly); the name __osRestoreInt comes from decompdecomp's symbol list.
 */
/* __osRestoreInt: libultra __osRestoreInt(OSIntMask). Status ($12) |= a0, where a0 is what __osDisableInt returned (1 if IE was on
 * before, else 0): interrupts come back on only if they were on before, so the pair can be nested. It only ever SETS bits;
 * nothing masks a0 (every caller passes 0 or 1 back). Two nops wait for the mtc0 to take effect before the return, so a
 * pending interrupt is taken before the caller goes on. Changes t0 only; v0 is left alone, returns nothing.
 * 31 calls in the same 28 functions that call __osDisableInt (listed in __osDisableInt.c); three of them
 * (func_80036B90, func_80036CD0, func_80036E00: the message queue functions) have an early exit with a call of its own.
 * The read and the write are two separate instructions, not atomic, which is harmless: in the critical section interrupts
 * are off.
 * mfc0 / mtc0 have no C form, so the routine is hand-written. The eighth word (nop) is padding to 16 bytes. Same instructions
 * as Revenge's __osRestoreInt (its __osDisableInt is an older one: see __osDisableInt.c). */
#ifdef NON_MATCHING
#include "common.h"
/* CP0 register 12 is Status. Each CP0 access sits in its own noreorder region so the assembler adds no nops of its own;
 * the two nops after mtc0 are the original's. */
#define GET_STATUS(sr) __asm__ __volatile__(".set noreorder\n\tmfc0 %0, $12\n\t.set reorder" : "=r"(sr))
#define SET_STATUS_THEN_2_NOPS(sr) \
    __asm__ __volatile__(".set noreorder\n\tmtc0 %0, $12\n\tnop\n\tnop\n\t.set reorder" : : "r"(sr))

/* `mask` is what __osDisableInt returned: 1 if Status.IE was set before, else 0. */
void __osRestoreInt(s32 mask) {
    register u32 sr asm("$8"); /* $t0, the register the original uses */
    GET_STATUS(sr);
    sr |= mask;
    SET_STATUS_THEN_2_NOPS(sr);
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl __osRestoreInt\n"
    ".ent __osRestoreInt\n"
    "__osRestoreInt:\n"
    "mfc0 $t0, $12\n"
    "or $t0, $t0, $a0\n"
    "mtc0 $t0, $12\n"
    "nop\n"
    "nop\n"
    "jr $ra\n"
    "nop\n"
    "nop\n"
    ".end __osRestoreInt\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
