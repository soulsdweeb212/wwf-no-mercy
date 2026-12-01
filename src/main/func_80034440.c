/* @header
 * func_80034440
 * VRAM 0x80034440 | ROM 0x35040 | size 0x74
 * asm: asm/nonmatchings/main/func_80034440.s
 */
/* func_80034440: libultra osWritebackDCache(void *vaddr, s32 nbytes) (name inferred: the same instructions as Revenge's twin). Copies the CPU's writes in a range
 * from the primary data cache to RDRAM, so that the RSP, RDP, PI, SI or AI sees them; the lines stay valid.
 *  - nbytes <= 0: returns at once (blez, signed).
 *  - nbytes < 0x2000 (DCACHE_SIZE 8 KB): from vaddr rounded down to a 16-byte line up to the line that holds vaddr + nbytes - 1, CACHE op 0x19 (Hit_Writeback,
 *    D-cache). If vaddr + nbytes wraps to 0 or past it (end <= start, unsigned) nothing is done.
 *  - nbytes >= 0x2000: CACHE op 0x01 (Index_Writeback_Invalidate, D-cache) on all 512 lines by index, KSEG0 0x80000000..0x80001FF0: the whole cache is written back
 *    AND emptied; vaddr is not used at all.
 * Registers: a0 = vaddr, a1 = nbytes; t0 = line, t1 = end - 0x10, t2 = misalignment, t3 = cache size, at = tests; no result (the callers that declare s32 do not use
 * it), no stack. Both loops test the old t0 and advance it in the branch delay slot. No hazard nops; the three words after the last jr/nop are padding.
 * Edge case the asm keeps: end - 0x10 is not checked for underflow, so a range with vaddr + nbytes < 0x10 loops for ever (t0 wraps from 0xFFFFFFF0 to 0: read, and
 * interpreted from a late loop state; by the VR4300 manual the Hit operations translate their address, and the game's TLB has no KUSEG entry, so on the console the
 * first CACHE there should raise a TLB miss instead (not testable here)); nobody calls it like that.
 * Callers (7 jal words in the ROM, no pointer to it): func_80002DE4 (before sending a display list task: it passes &D_8005D8E0[D_80043610], the address of the
 * pointer instead of the buffer it points to, the assembly agrees (a0 = &D_8005D8E0 + index * 4); harmless, because the length 0x2F58 is >= 8 KB and vaddr is
 * ignored), func_80036FE0 (the RSP task copy D_8008E6F0, 64 bytes, before the SP DMA), func_80037290 (before the SI DMA to the PIF, 0x40 bytes, direction 1),
 * func_80004054 (0x80 bytes of D_80062EA8 before func_80030370; a flash page write is inferred), __osInitialize_common (the exception vectors, 0x80000000, 0x190),
 * func_800E4CE8_ovl1 (0x100 bytes before __osContRamWrite) and func_800E547C_ovl1 (0x2300 bytes, i.e. the whole cache, before a Controller Pak file write).
 * Not C: CACHE has no C form; hand-written in libultra (src/os/writebackdcache.s according to Revenge's file). */
#ifdef NON_MATCHING
#include "common.h"

/* cache 0x19 = Hit_Writeback on the primary D-cache: if the line holds this address and is dirty, write it back
 * to RDRAM; the line stays valid. */
static inline void dcacheHitWriteback(u32 addr) {
    __asm__ __volatile__("cache 0x19, 0(%0)" : : "r"(addr));
}

/* cache 0x01 = Index_Writeback_Invalidate on the primary D-cache (by index bits; writes back if dirty). */
static inline void dcacheIndexWritebackInvalidate(u32 addr) {
    __asm__ __volatile__("cache 0x01, 0(%0)" : : "r"(addr));
}

void func_80034440(void *addr, s32 len) {
    u32 line;
    u32 last;

    if (len <= 0) {
        return;
    }
    if ((u32)len < 0x2000) {            /* DCACHE_SIZE 8 KB */
        line = (u32)addr;
        last = (u32)addr + (u32)len;
        if (line >= last) {             /* end wrapped to 0 or past it */
            return;
        }
        last -= 0x10;                   /* DCACHE_LINESIZE 16 */
        line -= line & 0xF;             /* align down to a cache line */
        for (;;) {
            dcacheHitWriteback(line);
            if (line >= last) {
                break;
            }
            line += 0x10;
        }
        return;
    }
    /* A range as big as the cache: write back (and invalidate) every line by index. */
    line = 0x80000000;                  /* K0BASE */
    last = line + 0x2000 - 0x10;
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
    ".globl func_80034440\n"
    ".ent func_80034440\n"
    "func_80034440:\n"
    "blez $a1, .L80034488\n"
    "nop\n"
    "addiu $t3, $zero, 0x2000\n"
    "sltu $at, $a1, $t3\n"
    "beqz $at, .L80034490\n"
    "nop\n"
    "addu $t0, $a0, $zero\n"
    "addu $t1, $a0, $a1\n"
    "sltu $at, $t0, $t1\n"
    "beqz $at, .L80034488\n"
    "nop\n"
    "addiu $t1, $t1, -0x10\n"
    "andi $t2, $t0, 0xF\n"
    "subu $t0, $t0, $t2\n"
    ".L80034478:\n"
    "cache 0x19, 0x0($t0)\n"
    "sltu $at, $t0, $t1\n"
    "bnez $at, .L80034478\n"
    "addiu $t0, $t0, 0x10\n"
    ".L80034488:\n"
    "jr $ra\n"
    "nop\n"
    ".L80034490:\n"
    "lui $t0, 0x8000\n"
    "addu $t1, $t0, $t3\n"
    "addiu $t1, $t1, -0x10\n"
    ".L8003449C:\n"
    "cache 0x01, 0x0($t0)\n"
    "sltu $at, $t0, $t1\n"
    "bnez $at, .L8003449C\n"
    "addiu $t0, $t0, (0x80000010 & 0xFFFF)\n"
    "jr $ra\n"
    "nop\n"
    "nop\n"
    "nop\n"
    "nop\n"
    ".end func_80034440\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
