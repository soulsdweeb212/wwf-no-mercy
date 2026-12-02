/* @header
 * osInvalDCache
 * VRAM 0x80034310 | ROM 0x34F10 | size 0xB0
 * asm: asm/nonmatchings/main/osInvalDCache.s
 * Originally func_80034310 (its address name in decompdecomp's split assembly); the name osInvalDCache comes from decompdecomp's symbol list.
 */
/* osInvalDCache: libultra osInvalDCache(void *vaddr, s32 nbytes). Makes the primary data cache forget a range that a DMA is about to fill, so that the CPU then reads
 * RDRAM and not stale lines.
 *  - nbytes <= 0: returns at once (blez, signed).
 *  - nbytes < 0x2000 (DCACHE_SIZE 8 KB): line by line, 16 bytes each. A partial first line and a partial last line also hold bytes outside the range, so they get
 *    CACHE op 0x15 (Hit_Writeback_Invalidate: written back if dirty, then dropped). Lines wholly inside get CACHE op 0x11 (Hit_Invalidate: dropped WITHOUT writing
 *    back; CPU writes still in them are lost). If vaddr + nbytes wraps to 0 or past it (end <= start, unsigned) nothing is done.
 *  - nbytes >= 0x2000: CACHE op 0x01 (Index_Writeback_Invalidate) on all 512 lines by index, KSEG0 0x80000000..0x80001FF0: nothing is lost, everything is dropped;
 *    vaddr is not used at all.
 * Registers: a0 = vaddr, a1 = nbytes; t0 = line, t1 = end - 0x10 (later rounded down to a line), t2 = misalignment, t3 = cache size, at = tests; no result
 * (func_800E56DC_ovl1 and func_8002FFE0 declare s32 / int but do not use it), no stack. The loops test the old t0 and advance it in the branch delay slot. No hazard
 * nops (the nops are branch delay slots). Order kept from the asm: first line, last line, then the middle.
 * Edge cases the asm keeps: after the partial first line it returns if the rounded start is >= end - 0x10 (the range ended in that line); after the partial last line
 * it returns if that line's predecessor is below the next start (no whole lines); the middle loop runs at least once. A range inside one line costs a single op:
 * 0x15, or 0x11 when it is exactly the whole line. end - 0x10 is not checked for underflow: with vaddr + nbytes < 0x10 the middle loop runs on over about 2^28 lines
 * up to 0xFFFFFFF0 (read, and interpreted from a late loop state; by the VR4300 manual the Hit operations translate their address, and the game's TLB has no KUSEG
 * entry, so on the console the first CACHE there should raise a TLB miss instead (not testable here)); nobody calls it like that.
 * Callers (9 jal words in the ROM, no pointer to it): func_8000062C (the synchronous ROM read, over the destination, before its PI DMAs), func_8000073C (the overlay
 * loader, over q.f..q.g, the overlay's data, before func_8000062C; all five records D_80052DA0.. hold 0x7040 bytes or more there, so it is always the whole cache),
 * func_80011340 (the two-buffer ROM stream D_80069F20, at most 0x62 bytes: with 0x62 the last line is partial unless the buffer's address ends in 0xE), func_80004148
 * (0x80 bytes of D_80062DA8 before func_80030560; a flash page read is inferred), func_8002FFE0 (0x10 bytes of D_800A10B8 before a PI read message), func_80037290
 * (SI DMA from the PIF, 0x40 bytes, direction 0: called AFTER the DMA was started), and overlay 1's func_800E4C68_ovl1 and func_800E4CE8_ovl1 (0x100 bytes before
 * Controller Pak reads) and func_800E56DC_ovl1 (0x2300 bytes, i.e. the whole cache, before a Controller Pak file read). func_80000E30.c only declares the prototype.
 * Not C: CACHE has no C form; hand-written in libultra (src/os/invaldcache.s according to Revenge's file). The instructions are the same as Revenge's twin. */
#ifdef NON_MATCHING
#include "common.h"

/* cache 0x15 = Hit_Writeback_Invalidate on the primary D-cache: if the line holds this address, write it back
 * when dirty, then invalidate it. */
static inline void dcacheHitWritebackInvalidate(u32 addr) {
    __asm__ __volatile__("cache 0x15, 0(%0)" : : "r"(addr));
}

/* cache 0x11 = Hit_Invalidate on the primary D-cache: drop the line if it holds this address, WITHOUT writing it
 * back (any dirty CPU data in it is lost). */
static inline void dcacheHitInvalidate(u32 addr) {
    __asm__ __volatile__("cache 0x11, 0(%0)" : : "r"(addr));
}

/* cache 0x01 = Index_Writeback_Invalidate on the primary D-cache (by index bits; writes back if dirty). */
static inline void dcacheIndexWritebackInvalidate(u32 addr) {
    __asm__ __volatile__("cache 0x01, 0(%0)" : : "r"(addr));
}

void osInvalDCache(void *addr, s32 len) {
    u32 line;
    u32 last;
    u32 misalign;

    if (len <= 0) {
        return;
    }
    if ((u32)len < 0x2000) {            /* DCACHE_SIZE 8 KB */
        line = (u32)addr;
        last = (u32)addr + (u32)len;
        if (line >= last) {             /* end wrapped to 0 or past it */
            return;
        }
        last -= 0x10;                   /* last = end - DCACHE_LINESIZE (not yet aligned) */

        /* Partial first line: it also holds bytes outside the range, so write it back before dropping it. */
        misalign = line & 0xF;
        if (misalign != 0) {
            line -= misalign;
            dcacheHitWritebackInvalidate(line);
            if (line >= last) {
                return;
            }
            line += 0x10;
        }

        /* Partial last line: same treatment. (last & 0xF) == (end & 0xF); last+0x10 lies in the line holding end. */
        misalign = last & 0xF;
        if (misalign != 0) {
            last -= misalign;
            dcacheHitWritebackInvalidate(last + 0x10);
            if (last < line) {
                return;
            }
        }

        /* Lines wholly inside the range: plain invalidate, the DMA is about to overwrite RDRAM under them. */
        for (;;) {
            dcacheHitInvalidate(line);
            if (line >= last) {
                break;
            }
            line += 0x10;
        }
        return;
    }
    /* A range as big as the cache: write back and invalidate every line by index (nothing dirty is lost). */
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
    ".globl osInvalDCache\n"
    ".ent osInvalDCache\n"
    "osInvalDCache:\n"
    "blez $a1, .L80034394\n"
    "nop\n"
    "addiu $t3, $zero, 0x2000\n"
    "sltu $at, $a1, $t3\n"
    "beqz $at, .L8003439C\n"
    "nop\n"
    "addu $t0, $a0, $zero\n"
    "addu $t1, $a0, $a1\n"
    "sltu $at, $t0, $t1\n"
    "beqz $at, .L80034394\n"
    "nop\n"
    "addiu $t1, $t1, -0x10\n"
    "andi $t2, $t0, 0xF\n"
    "beqz $t2, .L80034364\n"
    "nop\n"
    "subu $t0, $t0, $t2\n"
    "cache 0x15, 0x0($t0)\n"
    "sltu $at, $t0, $t1\n"
    "beqz $at, .L80034394\n"
    "nop\n"
    "addiu $t0, $t0, 0x10\n"
    ".L80034364:\n"
    "andi $t2, $t1, 0xF\n"
    "beqz $t2, .L80034384\n"
    "nop\n"
    "subu $t1, $t1, $t2\n"
    "cache 0x15, 0x10($t1)\n"
    "sltu $at, $t1, $t0\n"
    "bnez $at, .L80034394\n"
    "nop\n"
    ".L80034384:\n"
    "cache 0x11, 0x0($t0)\n"
    "sltu $at, $t0, $t1\n"
    "bnez $at, .L80034384\n"
    "addiu $t0, $t0, 0x10\n"
    ".L80034394:\n"
    "jr $ra\n"
    "nop\n"
    ".L8003439C:\n"
    "lui $t0, 0x8000\n"
    "addu $t1, $t0, $t3\n"
    "addiu $t1, $t1, -0x10\n"
    ".L800343A8:\n"
    "cache 0x01, 0x0($t0)\n"
    "sltu $at, $t0, $t1\n"
    "bnez $at, .L800343A8\n"
    "addiu $t0, $t0, (0x80000010 & 0xFFFF)\n"
    "jr $ra\n"
    "nop\n"
    ".end osInvalDCache\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
