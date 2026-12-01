/* @header
 * func_80037D70
 * VRAM 0x80037D70 | ROM 0x38970 | size 0xB8
 * asm: asm/nonmatchings/main/func_80037D70.s
 */
/* func_80037D70: libultra __osProbeTLB(void *vaddr) (name inferred: the same instructions as Revenge's twin). Returns the physical address the TLB maps vaddr to, or
 * -1.
 *  1. saves EntryHi ($10) and writes EntryHi = current ASID (bits 7..0) | vaddr & ~0x1FFF (VPN2); three nops; tlbp; two nops.
 *  2. Index ($0) bit 31 set (P: no entry matched): result -1.
 *  3. else tlbr (EntryHi, EntryLo0/1 and PageMask <- TLB[Index]); three nops; page size = (PageMask ($5) + 0x2000) >> 1 (PageMask 0 -> 0x1000).
 *  4. the vaddr bit equal to the page size picks EntryLo1 ($3, odd page) or EntryLo0 ($2, even page); V (bit 1) clear: result -1.
 *  5. else result = (EntryLo & 0x3FFFFFC0) << 6 (page base) + (vaddr & (page size - 1)).
 *  6. EntryHi is restored on every path that returns. Index, and after a match EntryLo0/1 and PageMask, are NOT restored: they keep what tlbp / tlbr left.
 * Registers: a0 = vaddr, v0 = result; t0 = saved EntryHi, t1 to t5 and at scratch; no stack. One delay slot matters: `addi t3, t3, -1` in the delay slot of the
 * odd/even branch runs on both paths (page size -> offset mask, after `and t4, t3, a0` used the size).
 * The asm adds with the trapping add / addi. The two addi cannot overflow (PageMask is at most 0x01FFE000). The last `add` can: with a large page (PageMask != 0)
 * whose EntryLo has PFN bits set below the page size (this code does not mask them off; that the hardware ignores them is Revenge's statement, not checked), a base
 * just under 0x80000000 plus the offset crosses it and the CPU takes an Integer Overflow exception (e.g. PFN 0x7FFFF, 16 KB page, offset 0x1000). Only a malformed
 * entry does that, and EntryHi then stays as tlbr left it; the C model keeps the trap with addTrapping(). The shift by 6 drops EntryLo bits 26 and up: 20 bits of PFN
 * count.
 * A vaddr whose high bit is set is fine: it only meets `and`.
 * Caller (one jal word in the ROM): func_80034AE0 (osVirtualToPhysical, inferred), for addresses outside KSEG0/KSEG1. After __osInitialize_common the TLB holds only
 * the rdb entry (see func_8003E5B0 and func_8003E550; no other code writes the TLB), so it answers -1 for everything except 0xC0000000..0xC0000FFF. (Called directly
 * with 0x80000000..0x80001FFF and ASID 0, tlbp would match the 31 emptied entries, whose VPN2 is 0x80000000; V is clear, so the answer is -1 too. Its caller never
 * does that.)
 * Not C: mfc0 / mtc0, tlbp / tlbr and the hand-placed nops; hand-written in libultra (probetlb.s according to Revenge's file). */
#ifdef NON_MATCHING
#include "common.h"

/* CP0 EntryHi ($10): VPN2 (bits 31..13) + ASID (bits 7..0) used by tlbp. */
static inline u32 getEntryHi(void) { u32 v; __asm__ __volatile__("mfc0 %0, $10" : "=r"(v)); return v; }
static inline void setEntryHi(u32 v) { __asm__ __volatile__("mtc0 %0, $10" : : "r"(v)); }
/* CP0 Index ($0): bit 31 (P) is set by tlbp when no entry matched. */
static inline u32 getIndex(void) { u32 v; __asm__ __volatile__("mfc0 %0, $0" : "=r"(v)); return v; }
/* CP0 PageMask ($5), EntryLo0 ($2, even page), EntryLo1 ($3, odd page): loaded by tlbr. */
static inline u32 getPageMask(void) { u32 v; __asm__ __volatile__("mfc0 %0, $5" : "=r"(v)); return v; }
static inline u32 getEntryLo0(void) { u32 v; __asm__ __volatile__("mfc0 %0, $2" : "=r"(v)); return v; }
static inline u32 getEntryLo1(void) { u32 v; __asm__ __volatile__("mfc0 %0, $3" : "=r"(v)); return v; }
static inline void tlbProbe(void) { __asm__ __volatile__("tlbp"); }
static inline void tlbRead(void) { __asm__ __volatile__("tlbr"); }
/* One pipeline-hazard slot (the original pads CP0 writes/TLB ops with nops). */
static inline void cp0Hazard(void) { __asm__ __volatile__("nop"); }
/* MIPS `add` (not addu): raises an Integer Overflow exception if the signed 32-bit sum overflows. */
static inline u32 addTrapping(u32 a, u32 b) {
    u32 v;
    __asm__ __volatile__("add %0, %1, %2" : "=r"(v) : "r"(a), "r"(b));
    return v;
}

/* func_80037D70: physical address that the TLB maps `vaddr` to, or -1 (0xFFFFFFFF) when
 * there is no matching entry or the matching half-entry is not valid. */
u32 func_80037D70(u32 vaddr) {
    u32 savedHi = getEntryHi();
    u32 pageSize, offsetMask, entryLo, result;

    /* Keep the current ASID, look up the 8 KB-aligned VPN2 of vaddr. */
    setEntryHi((savedHi & 0xFF) | (vaddr & ~0x1FFF));
    cp0Hazard(); cp0Hazard(); cp0Hazard();
    tlbProbe();
    cp0Hazard(); cp0Hazard();

    if (getIndex() & 0x80000000) {          /* Index.P: no match */
        result = -1;
    } else {
        tlbRead();                          /* EntryHi/Lo0/Lo1/PageMask <- TLB[Index] */
        cp0Hazard(); cp0Hazard(); cp0Hazard();
        /* PageMask 0 = 4 KB pages: (0 + 0x2000) >> 1 = 0x1000, one page of the even/odd pair. */
        pageSize = (getPageMask() + 0x2000) >> 1;
        offsetMask = pageSize - 1;
        /* The vaddr bit just above the page offset selects the even (Lo0) or odd (Lo1) page. */
        if (vaddr & pageSize) {
            entryLo = getEntryLo1();
        } else {
            entryLo = getEntryLo0();
        }
        if (!(entryLo & 2)) {               /* EntryLo.V clear: mapping not valid */
            result = -1;
        } else {
            /* PFN field (bits 29..6) << 6 = physical page base, plus the offset inside the page.
             * The asm's add traps on signed overflow; addTrapping keeps that (see header). */
            result = addTrapping((entryLo & 0x3FFFFFC0) << 6, vaddr & offsetMask);
        }
    }
    setEntryHi(savedHi);                    /* restore the caller's EntryHi (ASID) */
    return result;
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl func_80037D70\n"
    ".ent func_80037D70\n"
    "func_80037D70:\n"
    "mfc0 $t0, $10\n"
    "andi $t1, $t0, 0xFF\n"
    "addiu $at, $zero, -0x2000\n"
    "and $t2, $a0, $at\n"
    "or $t1, $t1, $t2\n"
    "mtc0 $t1, $10\n"
    "nop\n"
    "nop\n"
    "nop\n"
    "tlbp\n"
    "nop\n"
    "nop\n"
    "mfc0 $t3, $0\n"
    "lui $at, (0x80000000 >> 16)\n"
    "and $t3, $t3, $at\n"
    "bnez $t3, .L80037E18\n"
    "nop\n"
    "tlbr\n"
    "nop\n"
    "nop\n"
    "nop\n"
    "mfc0 $t3, $5\n"
    "addi $t3, $t3, 0x2000\n"
    "srl $t3, $t3, 1\n"
    "and $t4, $t3, $a0\n"
    "bnez $t4, .L80037DE8\n"
    "addi $t3, $t3, -0x1\n"
    "mfc0 $v0, $2\n"
    "b .L80037DEC\n"
    "nop\n"
    ".L80037DE8:\n"
    "mfc0 $v0, $3\n"
    ".L80037DEC:\n"
    "andi $t5, $v0, 0x2\n"
    "beqz $t5, .L80037E18\n"
    "nop\n"
    "lui $at, (0x3FFFFFC0 >> 16)\n"
    "ori $at, $at, (0x3FFFFFC0 & 0xFFFF)\n"
    "and $v0, $v0, $at\n"
    "sll $v0, $v0, 6\n"
    "and $t5, $a0, $t3\n"
    "add $v0, $v0, $t5\n"
    "b .L80037E1C\n"
    "nop\n"
    ".L80037E18:\n"
    "addiu $v0, $zero, -0x1\n"
    ".L80037E1C:\n"
    "mtc0 $t0, $10\n"
    "jr $ra\n"
    "nop\n"
    "nop\n"
    "nop\n"
    ".end func_80037D70\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
