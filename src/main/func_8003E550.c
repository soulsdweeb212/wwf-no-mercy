/* @header
 * func_8003E550
 * VRAM 0x8003E550 | ROM 0x3F150 | size 0x58
 * asm: asm/nonmatchings/main/func_8003E550.s
 */
/* func_8003E550: libultra osMapTLBRdb(void) (name inferred: the same instructions as Revenge's twin). Writes TLB entry 31: Index ($0) = 31, PageMask ($5) = 0 (4 KB
 * pages), EntryHi ($10) = 0xC0000000 (K2BASE, ASID 0), EntryLo0 ($2) = (0x80000000 >> 6) | 0x17 = 0x02000017 (PFN of physical 0x80000000, C = 2 uncached, D, V, G),
 * EntryLo1 ($3) = 1 (G only: the odd page is not valid); tlbwi. So virtual 0xC0000000..0xC0000FFF is mapped uncached to physical 0x80000000, where the development
 * hardware has its rdb (remote debugger) port (from libultra's headers, not from this ROM). Main's code does not use the mapping (its only other `lui 0xC000` are two
 * float constants in func_80035750 and func_80035880; the ones in the overlays are flags ORed into values, or floats), so nothing should depend on it on a retail
 * console (inferred; pointers from data were not searched). The caller's EntryHi is saved and restored.
 * Registers: no arguments, no result, no stack; t0 = saved EntryHi, t1 to t3 scratch. The asm builds 0x80000000 with lui and shifts it at run time (srl 6: a logical
 * shift, so 0x02000000). Hazards: one nop between the last mtc0 (EntryLo1) and tlbwi, four nops between tlbwi and mtc0 EntryHi; nothing but jr and its delay-slot nop
 * after the last mtc0. Two words after jr/nop are padding.
 * Caller (one jal word in the ROM): __osInitialize_common, right after func_8003E5B0.
 * Not C: mfc0 / mtc0 / tlbwi; hand-written in libultra (src/os/maptlbrdb.s according to Revenge's file). */
#ifdef NON_MATCHING
#include "common.h"

/* CP0 TLB registers: Index $0, EntryLo0 $2, EntryLo1 $3, PageMask $5, EntryHi $10. */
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
static inline void setPageMask(u32 v) {
    __asm__ __volatile__("mtc0 %0, $5" : : "r"(v));
}
static inline void setIndex(u32 v) {
    __asm__ __volatile__("mtc0 %0, $0" : : "r"(v));
}
static inline void tlbWriteIndexed(void) {
    __asm__ __volatile__("tlbwi");
}
static inline void cp0Hazard(void) {
    __asm__ __volatile__("nop");
}

void func_8003E550(void) {
    u32 savedEntryHi = getEntryHi();

    setIndex(31);                       /* NTLBENTRIES: the last TLB entry, reserved for rdb */
    setPageMask(0);                     /* 4 KB pages */
    setEntryHi(0xC0000000);             /* K2BASE: virtual pair 0xC0000000/0xC0001000, ASID 0 */
    /* Even page: PFN = 0x80000000 >> 12 (EntryLo PFN field starts at bit 6, hence >> 6), C = 2 uncached
     * (0x10), D dirty/writable (4), V valid (2), G global (1) -> 0x02000017. */
    setEntryLo0((0x80000000 >> 6) | 0x17);
    setEntryLo1(1);                     /* odd page: G only, not valid */
    cp0Hazard();
    tlbWriteIndexed();
    cp0Hazard();
    cp0Hazard();
    cp0Hazard();
    cp0Hazard();
    setEntryHi(savedEntryHi);
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl func_8003E550\n"
    ".ent func_8003E550\n"
    "func_8003E550:\n"
    "mfc0 $t0, $10\n"
    "addiu $t1, $zero, 0x1F\n"
    "mtc0 $t1, $0\n"
    "mtc0 $zero, $5\n"
    "addiu $t2, $zero, 0x17\n"
    "lui $t1, (0xC0000000 >> 16)\n"
    "mtc0 $t1, $10\n"
    "lui $t1, (0x80000000 >> 16)\n"
    "srl $t3, $t1, 6\n"
    "or $t3, $t3, $t2\n"
    "mtc0 $t3, $2\n"
    "addiu $t1, $zero, 0x1\n"
    "mtc0 $t1, $3\n"
    "nop\n"
    "tlbwi\n"
    "nop\n"
    "nop\n"
    "nop\n"
    "nop\n"
    "mtc0 $t0, $10\n"
    "jr $ra\n"
    "nop\n"
    "nop\n"
    "nop\n"
    ".end func_8003E550\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
