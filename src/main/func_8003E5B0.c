/* @header
 * func_8003E5B0
 * VRAM 0x8003E5B0 | ROM 0x3F1B0 | size 0x44
 * asm: asm/nonmatchings/main/func_8003E5B0.s
 */
/* func_8003E5B0: libultra osUnmapTLBAll(void) (name inferred: the same instructions as Revenge's twin). Empties TLB entries 30 down to 0: EntryHi ($10) = 0x80000000
 * (a KSEG0 address, ASID 0: KSEG0 is never looked up in the TLB, so no load, store or fetch can match the entry; only a tlbp with that VPN2 and ASID 0 would),
 * EntryLo0 ($2) = EntryLo1 ($3) = 0 (V clear, G clear), then for each index Index ($0) = i; tlbwi. PageMask ($5) is left as it is. Entry 31 is skipped: func_8003E550
 * (osMapTLBRdb) fills it next. The caller's EntryHi (its ASID) is saved and restored.
 * Registers: no arguments, no result, no stack; t0 = saved EntryHi, t1 = index, t2 = 0x80000000. Hazards: one nop between mtc0 Index and tlbwi, two nops after tlbwi;
 * the nop after bgez is its delay slot, the mtc0 EntryHi at the end has only jr and its delay-slot nop after it. The counter uses the trapping addi, which cannot
 * overflow (30..-1). Three words after jr/nop are padding.
 * Caller (one jal word in the ROM): __osInitialize_common, just before func_8003E550. The only TLB instructions of main and the overlays are in this function,
 * func_8003E550 and func_80037D70 (searched in asm/nonmatchings): the game maps nothing else, so after start-up the TLB holds only the rdb entry.
 * Not C: mfc0 / mtc0 / tlbwi; hand-written in libultra (src/os/unmaptlball.s according to Revenge's file). */
#ifdef NON_MATCHING
#include "common.h"

/* CP0 TLB registers: Index $0, EntryLo0 $2, EntryLo1 $3, EntryHi $10. */
static inline u32 getEntryHi(void) {
    u32 v;
    __asm__ __volatile__("mfc0 %0, $10" : "=r"(v));
    return v;
}
static inline void setEntryHi(u32 v) {
    __asm__ __volatile__("mtc0 %0, $10" : : "r"(v));
}
static inline void setEntryLo0(u32 v) {
    __asm__ __volatile__("mtc0 %0, $2" : : "r"(v));
}
static inline void setEntryLo1(u32 v) {
    __asm__ __volatile__("mtc0 %0, $3" : : "r"(v));
}
static inline void setIndex(u32 v) {
    __asm__ __volatile__("mtc0 %0, $0" : : "r"(v));
}
/* tlbwi: write EntryHi/EntryLo0/EntryLo1/PageMask into the TLB entry selected by Index. */
static inline void tlbWriteIndexed(void) {
    __asm__ __volatile__("tlbwi");
}
static inline void cp0Hazard(void) {
    __asm__ __volatile__("nop");
}

void func_8003E5B0(void) {
    u32 savedEntryHi = getEntryHi();    /* holds the current ASID; restored at the end */
    s32 i;

    /* Every entry gets VPN2 = 0x80000000 (K0BASE: KSEG0 is never translated, so no access can match it)
     * and both EntryLo halves 0 (invalid). PageMask is left as it is. */
    setEntryHi(0x80000000);
    setEntryLo0(0);
    setEntryLo1(0);
    for (i = 30; i >= 0; i--) {         /* entries 30..0; entry 31 is kept for osMapTLBRdb */
        setIndex(i);
        cp0Hazard();
        tlbWriteIndexed();
        cp0Hazard();
        cp0Hazard();
    }
    setEntryHi(savedEntryHi);
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl func_8003E5B0\n"
    ".ent func_8003E5B0\n"
    "func_8003E5B0:\n"
    "mfc0 $t0, $10\n"
    "addiu $t1, $zero, 0x1E\n"
    "lui $t2, (0x80000000 >> 16)\n"
    "mtc0 $t2, $10\n"
    "mtc0 $zero, $2\n"
    "mtc0 $zero, $3\n"
    ".L8003E5C8:\n"
    "mtc0 $t1, $0\n"
    "nop\n"
    "tlbwi\n"
    "nop\n"
    "nop\n"
    "addi $t1, $t1, -0x1\n"
    "bgez $t1, .L8003E5C8\n"
    "nop\n"
    "mtc0 $t0, $10\n"
    "jr $ra\n"
    "nop\n"
    "nop\n"
    "nop\n"
    "nop\n"
    ".end func_8003E5B0\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
