/* @header
 * bzero
 * VRAM 0x80036A30 | ROM 0x37630 | size 0xA0
 * asm: asm/nonmatchings/main/bzero.s
 * Originally func_80036A30 (its address name in decompdecomp's split assembly); the name bzero comes from decompdecomp's symbol list.
 */
/* bzero: libultra bzero(void *dst, s32 len) (inferred: src/libc/bzero.s; the same 40 words as Revenge's bzero): zeroes
 * len bytes at dst. Returns nothing (v0 is not written); clobbers at, v1, a0, a1, a3.
 * Step by step:
 *  - len < 12 (signed, so a negative len too): straight to the byte loop.
 *  - One `swl zero` zeroes the 1-3 bytes from dst up to the next word boundary in a single store (swl writes only
 *    from its address to the end of that word); dst and len move by -dst & 3.
 *  - 32-byte blocks: eight sw per round; a0 moves in the middle, so the last four stores have negative offsets and the
 *    last one sits in the delay slot of bne. The end pointer is a3 = a0 + (len & ~31); a count of 0 skips the loop.
 *  - single words up to a3 = a0 + (len & ~3); the 0-3 bytes left (or the whole buffer, when len < 12) with sb.
 *  - len <= 0: nothing (blez).
 * The three nops only fill the delay slots of bnez, blez and jr; none is there for a hazard. The loops compare pointers
 * with bne, so they also work across the 0xFFFFFFFF / 0 wraparound.
 * Callers: 131 jal in 91 functions (28 in main, 26 in overlay 1, 17 in overlay 3, 14 in overlay 5, 6 in overlay 4; none
 * in overlay 2; its address is never taken), e.g. __osInitialize_common, osCartRomInit, osPfsChecker, func_8000073C.
 * Why it stays asm: the compiler never emits a lone swl for a fixed zero. The model below stores those head bytes one
 * at a time, which leaves memory in the same state.
 * Tested against the ROM's instructions: 1,220 cases: offsets 0..7 in a word pair, lengths -2..96,
 * longer ones up to 0x808, the most negative len, guard bytes around the range, and a range that wraps past
 * 0xFFFFFFFF: same memory; a misaligned sw stops the run in both versions (it does not happen). Review:
 * 2,586 cases per seed, two seeds (page ends, lengths to 0x7FFFFFFF that run off the mapped page,
 * wraparound from every offset, garbage in all other registers): same memory, same stop. */
#ifdef TARGET_PC
/* PC: the C version below cannot run on a PC: it finds the next word boundary by casting the address to a 32-bit
 * integer, which cuts a 64-bit pointer in half. What the N64 routine leaves in memory is simple: len bytes from dst
 * are zero, and a len of 0 or less writes nothing (every path ends at the blez on the remaining length). So the PC
 * zeroes the same bytes in one call. port.h renames bzero to port_bzero. __builtin_memset is the compiler's memset; it
 * needs no system header, which would have to come before common.h.
 * Adapted from the WCW/nWo Revenge decompilation's src/main/bzero.c (its port-groundwork branch, written for
 * Turnbuckle Dive). */
#include "common.h"

void bzero(void *dst, s32 len) {
    if (len > 0) {
        __builtin_memset(dst, 0, (size_t)len);
    }
}
#else
#ifdef NON_MATCHING
#include "common.h"

void bzero(void *dst, s32 len) {
    u8 *p = dst;
    u8 *end;
    s32 n;

    if (len >= 12) {
        /* bytes up to the next word boundary, 0..3 (the asm: one swl) */
        n = -(s32)p & 3;
        len -= n;
        while (n != 0) {
            *p++ = 0;
            n--;
        }
        /* 32-byte blocks */
        n = len & ~31;
        len -= n;
        if (n != 0) {
            end = p + n;
            do {
                ((u32 *)p)[0] = 0;
                ((u32 *)p)[1] = 0;
                ((u32 *)p)[2] = 0;
                ((u32 *)p)[3] = 0;
                ((u32 *)p)[4] = 0;
                ((u32 *)p)[5] = 0;
                ((u32 *)p)[6] = 0;
                ((u32 *)p)[7] = 0;
                p += 32;
            } while (p != end);
        }
        /* single words */
        n = len & ~3;
        len -= n;
        if (n != 0) {
            end = p + n;
            do {
                *(u32 *)p = 0;
                p += 4;
            } while (p != end);
        }
    }
    /* the last 0..3 bytes, or everything when len < 12 */
    if (len > 0) {
        end = p + len;
        do {
            *p++ = 0;
        } while (p != end);
    }
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl bzero\n"
    ".ent bzero\n"
    "bzero:\n"
    "negu $v1, $a0\n"
    "slti $at, $a1, 0xC\n"
    "bnez $at, .L80036AB0\n"
    "nop\n"
    "andi $v1, $v1, 0x3\n"
    "beqz $v1, .L80036A54\n"
    "subu $a1, $a1, $v1\n"
    "swl $zero, 0x0($a0)\n"
    "addu $a0, $a0, $v1\n"
    ".L80036A54:\n"
    "addiu $at, $zero, -0x20\n"
    "and $a3, $a1, $at\n"
    "beqz $a3, .L80036A90\n"
    "subu $a1, $a1, $a3\n"
    "addu $a3, $a3, $a0\n"
    ".L80036A68:\n"
    "sw $zero, 0x0($a0)\n"
    "sw $zero, 0x4($a0)\n"
    "sw $zero, 0x8($a0)\n"
    "sw $zero, 0xC($a0)\n"
    "addiu $a0, $a0, 0x20\n"
    "sw $zero, -0x10($a0)\n"
    "sw $zero, -0xC($a0)\n"
    "sw $zero, -0x8($a0)\n"
    "bne $a0, $a3, .L80036A68\n"
    "sw $zero, -0x4($a0)\n"
    ".L80036A90:\n"
    "addiu $at, $zero, -0x4\n"
    "and $a3, $a1, $at\n"
    "beqz $a3, .L80036AB0\n"
    "subu $a1, $a1, $a3\n"
    "addu $a3, $a3, $a0\n"
    ".L80036AA4:\n"
    "addiu $a0, $a0, 0x4\n"
    "bne $a0, $a3, .L80036AA4\n"
    "sw $zero, -0x4($a0)\n"
    ".L80036AB0:\n"
    "blez $a1, .L80036AC8\n"
    "nop\n"
    "addu $a1, $a1, $a0\n"
    ".L80036ABC:\n"
    "addiu $a0, $a0, 0x1\n"
    "bne $a0, $a1, .L80036ABC\n"
    "sb $zero, -0x1($a0)\n"
    ".L80036AC8:\n"
    "jr $ra\n"
    "nop\n"
    ".end bzero\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
#endif /* TARGET_PC */
