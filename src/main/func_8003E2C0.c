/* @header
 * func_8003E2C0
 * VRAM 0x8003E2C0 | ROM 0x3EEC0 | size 0x10
 * asm: asm/nonmatchings/main/func_8003E2C0.s
 */
/* func_8003E2C0: libultra's __osSetWatchLo (inferred: no symbol; it writes that register). Writes a0 to CP0 WatchLo ($18) and
 * waits one nop (jr and its nop follow). Changes no CPU register, returns nothing. WatchLo holds a physical address (bits
 * 3..31) and two enable bits, W (bit 0: trap on a store) and R (bit 1: trap on a load).
 * The only caller is __osInitialize_common (one jal in main and all overlays, no pointer to it) with 0x04900000: both enable bits are 0, so no
 * load or store can trap: in effect the watch is switched off. Why this address (in the N64's memory map it is the unused range
 * behind the SI registers) is not known. It is the only mtc0 to CP0 $18 in main's code (scan of the ROM; no mfc0 either).
 * mtc0 has no C form, so the routine is hand-written. No Revenge twin. */
#ifdef NON_MATCHING
#include "common.h"
/* CP0 register 18 is WatchLo: bits 31..3 physical address, bit 1 R (watch loads), bit 0 W (watch stores). */
static inline void setWatchLo(u32 value) {
    __asm__ __volatile__(".set noreorder\n\tmtc0 %0, $18\n\tnop\n\t.set reorder" : : "r"(value));
}

void func_8003E2C0(u32 value) {
    setWatchLo(value);
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl func_8003E2C0\n"
    ".ent func_8003E2C0\n"
    "func_8003E2C0:\n"
    "mtc0 $a0, $18\n"
    "nop\n"
    "jr $ra\n"
    "nop\n"
    ".end func_8003E2C0\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
