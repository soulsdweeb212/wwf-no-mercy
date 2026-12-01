/* @header
 * func_8003E280
 * VRAM 0x8003E280 | ROM 0x3EE80 | size 0xC
 * asm: asm/nonmatchings/main/func_8003E280.s
 */
/* func_8003E280: libultra's __osGetSR (inferred: same instructions and same use as Revenge's __osGetSR). Takes nothing, returns
 * CP0 Status ($12) in v0 (IE bit 0, EXL bit 1, ERL bit 2, IM0..IM7 bits 8..15, CU1 bit 29 ...). Only v0 is changed.
 * The only caller is __osInitialize_common, its first call: func_8003E2B0(func_8003E280() | 0x20000000) switches the
 * floating-point unit on (SR_CU1) and leaves every other bit as it is. (Everyone else who needs Status, e.g. __osDisableInt,
 * has the mfc0 inline.)
 * mfc0 has no C form, so the routine is hand-written. The fourth word (nop) is padding to 16 bytes. */
#ifdef NON_MATCHING
#include "common.h"
/* CP0 register 12 is Status. */
static inline u32 getStatus(void) {
    u32 sr;
    __asm__ __volatile__("mfc0 %0, $12" : "=r"(sr));
    return sr;
}

u32 func_8003E280(void) {
    return getStatus();
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl func_8003E280\n"
    ".ent func_8003E280\n"
    "func_8003E280:\n"
    "mfc0 $v0, $12\n"
    "jr $ra\n"
    "nop\n"
    "nop\n"
    ".end func_8003E280\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
