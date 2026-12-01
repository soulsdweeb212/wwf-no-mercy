/* @header
 * func_800344C0
 * VRAM 0x800344C0 | ROM 0x350C0 | size 0x28
 * asm: asm/nonmatchings/main/func_800344C0.s
 */
/* func_800344C0: libultra osWritebackDCacheAll(void) (name inferred: the same instructions as Revenge's twin, which carries that name). Writes the whole primary data
 * cache back to RDRAM and empties it: it walks the 512 lines of the 8 KB cache (16-byte lines) by index, KSEG0 0x80000000..0x80001FF0, with CACHE op 0x01
 * (Index_Writeback_Invalidate, D-cache). Afterwards RDRAM holds everything the CPU wrote and the next access to any address misses, so the RSP, the RDP and the DMA
 * engines see the CPU's data whatever its address.
 * Registers: no arguments, no result, no stack; t0 = line, t1 = last line, t2 = cache size, at = loop test. The loop tests the old t0 and advances it in the branch
 * delay slot, so the line equal to `last` is done too: exactly 512 CACHE instructions, and t0 ends at 0x80002000. No hazard nops; the two words after jr/nop are
 * padding to a 16-byte boundary. The assembler listing writes the step as (0x80000010 & 0xFFFF): it is just +0x10.
 * Callers (3 jal words in the ROM, no pointer to it): func_80000F98 (the thread that hands task messages to the RSP: once per task, before the task is loaded with
 * func_80036FE0; not while bit 1 of D_8005D8D4 is set, when tasks are skipped), func_80003138 (the frame loop thread, before func_80002FA4 builds and sends the
 * frame's tasks), func_80029244 (after it has relocated the pointers of a block; Revenge's twin of that function is __MusIntRemapPtrBank).
 * Not C: CACHE has no C form; hand-written in libultra (src/os/writebackdcacheall.s according to Revenge's file). */
#ifdef NON_MATCHING
#include "common.h"

/* cache 0x01 = Index_Writeback_Invalidate on the primary D-cache: write the line selected by the address's index
 * bits back to RDRAM if dirty, then invalidate it. Only the index bits matter, so KSEG0 addresses walk the cache. */
static inline void dcacheIndexWritebackInvalidate(u32 addr) {
    __asm__ __volatile__("cache 0x01, 0(%0)" : : "r"(addr));
}

void func_800344C0(void) {
    u32 line = 0x80000000;              /* K0BASE */
    u32 last = line + 0x2000 - 0x10;    /* DCACHE_SIZE 8 KB, DCACHE_LINESIZE 16 */

    for (;;) {
        dcacheIndexWritebackInvalidate(line);
        if (line >= last) {
            break;
        }
        line += 0x10;
    }
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl func_800344C0\n"
    ".ent func_800344C0\n"
    "func_800344C0:\n"
    "lui $t0, 0x8000\n"
    "addiu $t2, $zero, 0x2000\n"
    "addu $t1, $t0, $t2\n"
    "addiu $t1, $t1, -0x10\n"
    ".L800344D0:\n"
    "cache 0x01, 0x0($t0)\n"
    "sltu $at, $t0, $t1\n"
    "bnez $at, .L800344D0\n"
    "addiu $t0, $t0, (0x80000010 & 0xFFFF)\n"
    "jr $ra\n"
    "nop\n"
    "nop\n"
    "nop\n"
    ".end func_800344C0\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
