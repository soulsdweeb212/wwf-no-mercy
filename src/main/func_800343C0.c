/* @header
 * func_800343C0
 * VRAM 0x800343C0 | ROM 0x34FC0 | size 0x74
 * asm: asm/nonmatchings/main/func_800343C0.s
 */
/* func_800343C0: libultra osInvalICache(void *vaddr, s32 nbytes) (name inferred: the same instructions as Revenge's twin). Makes the primary instruction cache forget
 * a range, so that code just copied or DMA'd into RDRAM is fetched fresh.
 *  - nbytes <= 0: returns at once (blez, signed).
 *  - nbytes < 0x4000 (ICACHE_SIZE 16 KB): from vaddr rounded down to a 32-byte line up to the line that holds vaddr + nbytes - 1, CACHE op 0x10 (Hit_Invalidate,
 *    I-cache) on each line; only lines that really hold those addresses are dropped. If vaddr + nbytes wraps to 0 or past it (end <= start, unsigned) nothing is
 *    done.
 *  - nbytes >= 0x4000: CACHE op 0x00 (Index_Invalidate, I-cache) on all 512 lines by index, KSEG0 0x80000000..0x80003FE0; vaddr is not used at all.
 * Registers: a0 = vaddr, a1 = nbytes; t0 = line, t1 = end - 0x20, t2 = misalignment, t3 = cache size, at = tests; no result, no stack. Both loops test the old t0 and
 * advance it in the branch delay slot (the line that reaches `last` is done too). No hazard nops (the nops are plain branch delay slots); the three words after the
 * last jr/nop are padding. Edge case the asm keeps: end - 0x20 is not checked for underflow, so a range that ends below address 0x20 (a KUSEG address with vaddr +
 * nbytes < 0x20) never reaches `last` and loops for ever (t0 wraps from 0xFFFFFFE0 to 0: read, and interpreted from a late loop state; by the VR4300 manual the Hit
 * operations translate their address, and the game's TLB has no KUSEG entry, so on the console the first CACHE there should raise a TLB miss instead (not testable
 * here)); nobody calls it like that (its callers pass KSEG0 addresses).
 * Callers (2 jal words in the ROM, no pointer to it): __osInitialize_common, (0x80000000, 0x190), after it has copied the first 16 bytes of func_8003C760 (the
 * exception handler) to 0x80000000, 0x80000080, 0x80000100 and 0x80000180 and written them back; func_8000073C (the overlay loader, over q.d..q.e, before
 * func_8000062C reads the overlay from ROM; q.d..q.e is the code range: in all five records, D_80052DA0, DC4, DE8, E0C and E30, it runs from the overlay's vram to
 * the vram of its data in build.json. Each is longer than 0x4000, so this caller always takes the whole-cache branch). func_80000E30.c only declares the prototype.
 * Not C: CACHE has no C form; hand-written in libultra (src/os/invalicache.s according to Revenge's file). */
#ifdef NON_MATCHING
#include "common.h"

/* cache 0x10 = Hit_Invalidate on the primary I-cache: invalidate the line if it currently holds this address. */
static inline void icacheHitInvalidate(u32 addr) {
    __asm__ __volatile__("cache 0x10, 0(%0)" : : "r"(addr));
}

/* cache 0x00 = Index_Invalidate on the primary I-cache: invalidate whatever line the address's index bits select. */
static inline void icacheIndexInvalidate(u32 addr) {
    __asm__ __volatile__("cache 0x00, 0(%0)" : : "r"(addr));
}

void func_800343C0(void *addr, s32 len) {
    u32 line;
    u32 last;

    if (len <= 0) {
        return;
    }
    if ((u32)len < 0x4000) {            /* ICACHE_SIZE 16 KB */
        line = (u32)addr;
        last = (u32)addr + (u32)len;
        if (line >= last) {             /* end wrapped to 0 or past it */
            return;
        }
        last -= 0x20;                   /* ICACHE_LINESIZE 32: last = start of the final 32 bytes */
        line -= line & 0x1F;            /* align down to a cache line */
        for (;;) {
            icacheHitInvalidate(line);
            if (line >= last) {
                break;
            }
            line += 0x20;
        }
        return;
    }
    /* A range as big as the cache: cheaper to invalidate every line by index. */
    line = 0x80000000;                  /* K0BASE */
    last = line + 0x4000 - 0x20;
    for (;;) {
        icacheIndexInvalidate(line);
        if (line >= last) {
            break;
        }
        line += 0x20;
    }
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl func_800343C0\n"
    ".ent func_800343C0\n"
    "func_800343C0:\n"
    "blez $a1, .L80034408\n"
    "nop\n"
    "addiu $t3, $zero, 0x4000\n"
    "sltu $at, $a1, $t3\n"
    "beqz $at, .L80034410\n"
    "nop\n"
    "addu $t0, $a0, $zero\n"
    "addu $t1, $a0, $a1\n"
    "sltu $at, $t0, $t1\n"
    "beqz $at, .L80034408\n"
    "nop\n"
    "addiu $t1, $t1, -0x20\n"
    "andi $t2, $t0, 0x1F\n"
    "subu $t0, $t0, $t2\n"
    ".L800343F8:\n"
    "cache 0x10, 0x0($t0)\n"
    "sltu $at, $t0, $t1\n"
    "bnez $at, .L800343F8\n"
    "addiu $t0, $t0, 0x20\n"
    ".L80034408:\n"
    "jr $ra\n"
    "nop\n"
    ".L80034410:\n"
    "lui $t0, 0x8000\n"
    "addu $t1, $t0, $t3\n"
    "addiu $t1, $t1, -0x20\n"
    ".L8003441C:\n"
    "cache 0x00, 0x0($t0)\n"
    "sltu $at, $t0, $t1\n"
    "bnez $at, .L8003441C\n"
    "addiu $t0, $t0, (0x80000020 & 0xFFFF)\n"
    "jr $ra\n"
    "nop\n"
    "nop\n"
    "nop\n"
    "nop\n"
    ".end func_800343C0\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
