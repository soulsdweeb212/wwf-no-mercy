/* @header
 * func_8002E980
 * VRAM 0x8002E980 | ROM 0x2F580 | size 0xA0
 * asm: asm/nonmatchings/main/func_8002E980.s
 */
/* func_8002E980: libultra's osSetIntMask(OSIntMask im) (inferred: the same 40 instructions as Revenge's osSetIntMask, with this
 * game's addresses). Sets which interrupts are enabled and returns the previous mask in v0. An OSIntMask has the CPU half in
 * bits 0..15 (Status IM0..IM7 in 8..15 and IE in 0: OS_IM_CPU 0xFF01) and the RCP half in bits 16..21 (SP, SI, AI, VI, PI, DP).
 * D_80054B00 is __OSGlobalIntMask (inferred), the interrupts the OS allows at all: 0x003FFF01 in the ROM; func_8003D0D0 and
 * func_8003D110 (__osSetGlobalIntMask / __osResetGlobalIntMask) are the only code that writes it. D_A430000C is the RCP's
 * MI_INTR_MASK register. D_80056070 is __osRcpImTable (inferred): 64 halfwords, entry n = the MI_INTR_MASK write that turns
 * exactly the six lines of n on and the others off, two bits for each line (01 off, 10 on; all 64 checked against that rule).
 * Steps:
 *   1. read Status (t4), D_80054B00 (t3, read once) and MI_INTR_MASK (t2).
 *   2. old mask: Status & 0xFF01, plus every IM bit (0xFF00) the global mask forbids: those are reported as ON, so that giving
 *      the result back later does not lose the request. RCP half: the MI lines, plus (only if any MI line is on) the forbidden
 *      ones, << 16. (The whole word read from the MI register is shifted: it is not cut to 6 bits.)
 *   3. MI_INTR_MASK = table[(im & global & 0x3F0000) >> 16]. The asm shifts right by 15 to get the byte offset of a halfword and
 *      reads it with lhu. This is done BEFORE the Status write.
 *   4. Status: IM0..IM7 = im & global & 0xFF00; IE and all other bits stay. The im bits are ANDed with 0xFF01 but the global mask
 *      with 0xFF00, so bit 0 of the argument never reaches Status: osSetIntMask(1) masks every line but leaves IE alone.
 *   5. mtc0 Status, then two nops so the write has taken effect before the return.
 * Registers: argument a0, result v0; at, t0..t4 are lost. a0 is not changed; no stack.
 * It is not atomic: Status is read at the start and written at the end, and nothing in between switches interrupts off.
 * 16 calls in 5 functions (jal scan of main and all overlays; nothing holds a pointer to it), always as old = f(x) .. f(old):
 *   func_80000D38 and func_80000DB0 (osScAddClient / osScRemoveClient, the latter by Revenge's name) f(1) ... f(old);
 *   func_800010F4 (the render task thread, inferred) f(1) ... f(old) around the globals D_8005D8C0 / D_8005D8C8;
 *   func_8002DCB0 (n_alSynAddPlayer by Revenge's name) f(1) ... f(old);
 *   func_80001340 f(0x80401) (OS_IM_VI: only VI, IM2 and IE) around changing a VI mode, then f(old).
 * Asm because of mfc0 / mtc0 on Status. */
#ifdef NON_MATCHING
#include "common.h"

extern vu32 D_80054B00;     /* __OSGlobalIntMask: interrupts that may be enabled (CPU IM bits 8..15, IE bit 0, RCP SP/SI/AI/VI/PI/DP
                             * enables in bits 16..21) */
extern u16 D_80056070[];    /* __osRcpImTable: MI_INTR_MASK write values, one per 6-bit set of RCP lines */
extern vu32 D_A430000C;     /* MI_INTR_MASK_REG (0x0430000C through KSEG1): a read gives the enabled RCP lines (6 bits), a write takes
                             * clear / set bit pairs */

/* CP0 register 12 is Status: IE bit 0, IM0..IM7 bits 8..15. */
static inline u32 getStatus(void) {
    u32 sr;
    __asm__ __volatile__("mfc0 %0, $12" : "=r"(sr));
    return sr;
}
/* The two nops after the CP0 write let it take effect before the return. */
static inline void setStatus(u32 sr) {
    __asm__ __volatile__(".set noreorder\n\tmtc0 %0, $12\n\tnop\n\tnop\n\t.set reorder" : : "r"(sr));
}

#define SR_IMASK 0xFF00        /* Status IM0..IM7 */
#define OS_IM_CPU 0xFF01       /* IM bits and IE */
#define RCP_IMASK 0x3F0000     /* the six RCP lines in an OSIntMask */

s32 func_8002E980(s32 mask) {
    u32 im = mask;
    u32 sr = getStatus();
    u32 global = D_80054B00;
    u32 old;
    u32 rcp;

    /* Old mask, CPU half: the IM bits and IE, plus every IM bit the global mask forbids. */
    old = (sr & OS_IM_CPU) | (~global & SR_IMASK);

    /* Old mask, RCP half: the enabled lines; if any is enabled, also the globally forbidden ones. */
    rcp = D_A430000C;
    if (rcp != 0) {
        rcp |= ~(global >> 16) & 0x3F;
    }
    old |= rcp << 16;

    /* New RCP lines: requested and allowed. */
    D_A430000C = D_80056070[(im & RCP_IMASK & global) >> 16];

    /* New CPU lines: requested and allowed; Status keeps IE and everything else. */
    sr = (sr & ~SR_IMASK) | (im & OS_IM_CPU & (global & SR_IMASK));
    setStatus(sr);
    return old;
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl func_8002E980\n"
    ".ent func_8002E980\n"
    "func_8002E980:\n"
    "mfc0 $t4, $12\n"
    "andi $v0, $t4, 0xFF01\n"
    "lui $t0, %hi(D_80054B00)\n"
    "addiu $t0, $t0, %lo(D_80054B00)\n"
    "lw $t3, 0x0($t0)\n"
    "addiu $at, $zero, -0x1\n"
    "xor $t0, $t3, $at\n"
    "andi $t0, $t0, 0xFF00\n"
    "or $v0, $v0, $t0\n"
    "lui $t2, %hi(D_A430000C)\n"
    "lw $t2, %lo(D_A430000C)($t2)\n"
    "beqz $t2, .L8002E9C4\n"
    "srl $t1, $t3, 16\n"
    "addiu $at, $zero, -0x1\n"
    "xor $t1, $t1, $at\n"
    "andi $t1, $t1, 0x3F\n"
    "or $t2, $t2, $t1\n"
    ".L8002E9C4:\n"
    "sll $t2, $t2, 16\n"
    "or $v0, $v0, $t2\n"
    "lui $at, (0x3F0000 >> 16)\n"
    "and $t0, $a0, $at\n"
    "and $t0, $t0, $t3\n"
    "srl $t0, $t0, 15\n"
    "lui $t2, %hi(D_80056070)\n"
    "addu $t2, $t2, $t0\n"
    "lhu $t2, %lo(D_80056070)($t2)\n"
    "lui $at, %hi(D_A430000C)\n"
    "sw $t2, %lo(D_A430000C)($at)\n"
    "andi $t0, $a0, 0xFF01\n"
    "andi $t1, $t3, 0xFF00\n"
    "and $t0, $t0, $t1\n"
    "lui $at, (0xFFFF00FF >> 16)\n"
    "ori $at, $at, (0xFFFF00FF & 0xFFFF)\n"
    "and $t4, $t4, $at\n"
    "or $t4, $t4, $t0\n"
    "mtc0 $t4, $12\n"
    "nop\n"
    "nop\n"
    "jr $ra\n"
    "nop\n"
    ".end func_8002E980\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
