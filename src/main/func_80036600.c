/* @header
 * func_80036600
 * VRAM 0x80036600 | ROM 0x37200 | size 0x110
 * asm: asm/nonmatchings/main/func_80036600.s
 */
/* func_80036600: libultra bcmp(const void *s1, const void *s2, s32 len) (name inferred: src/libc/bcmp.s; the same 68
 * words as Revenge's bcmp): returns 0 if the len bytes are identical, 1 otherwise (no order, unlike memcmp). It lies
 * right before bcopy and bzero. Clobbers at, v1, a0..a3, t8.
 * Step by step:
 *  - len < 16 (signed): straight to the byte loop; len <= 0 reads nothing and returns 0.
 *  - s1 and s2 equally aligned ((s1 ^ s2) & 3 == 0): the 1-3 head bytes up to the word boundary are compared with one
 *    lwl from each side. lwl fills only the upper bytes of the register, so `move v0, v1` first gives v0 the same old
 *    lower bytes as v1; then only the head bytes decide. Then whole words.
 *  - other alignment: bytes until s2 is word aligned, then words of s1 read with lwl / lwr against lw from s2.
 *  - the 0-3 bytes left (or everything, when len < 16) with lbu.
 * The loops compare pointers with bne; every nop sits in a delay slot, none is there for a hazard. (The lw v1 / bne v0,
 * v1 pairs have the a0 step between them; the CPU interlocks on loads anyway.)
 * Callers (9 jal in 6 functions, all in main; its address is never taken): __osCheckId (the Controller Pak's ID block
 * against the saved copy, 0x20 bytes), func_80004054 (D_80062EA8 against D_80062DA8, 0x80 bytes: a page read back,
 * inferred), func_80004858 (at most 0x78 bytes, D_80062DB0 against one 0x78-byte record), func_800391F0 (0x30 bytes,
 * twice), func_80039430 (0x20 bytes, three times), func_8003B0F8 (0x20 bytes written and read back). All test only for
 * zero or not.
 * Why it stays asm: the compiler never emits a lone lwl, nor one prepared with a register copy.
 * Tested against the ROM's instructions: 2,939 cases: all 16 alignment pairs, lengths -2..80
 * and some longer ones, equal buffers, one different byte at a random place (inside the range, right before, right
 * after, in the first and last byte), the same pointer twice, unmapped addresses with len <= 0: same v0, memory
 * unchanged; a misaligned lw stops the run in both versions (it does not happen). Review: 3,147 cases
 * per seed, two seeds: garbage in all other registers at entry (v1 too, which the lwl trick reads), buffers that end
 * at the last mapped byte, every position of the difference for lengths 14..39, lengths up to 0x7FFFFFFF that run off
 * the mapped page (both stop at the same address), the wraparound 0xFFFFFFFF / 0, overlapping buffers: same
 * behaviour. */
#ifdef TARGET_PC
/* PC: the C version below cannot run on a PC. It casts the addresses to 32-bit integers to test their alignment, and
 * where s1 and s2 are aligned differently it compares a big-endian word put together from s1's bytes with a plain
 * word read from s2, which a little-endian PC reads the other way round: equal bytes would compare as different. What
 * the N64 routine answers is simple: 0 when the len bytes are the same, 1 when any differs, and 0 for a len of 0 or
 * less (it reads nothing then). __builtin_memcmp is the compiler's memcmp; it needs no system header, which would have
 * to come before common.h. */
#include "common.h"

s32 func_80036600(const void *s1, const void *s2, s32 len) {
    if (len <= 0) {
        return 0;
    }
    return __builtin_memcmp(s1, s2, (size_t)len) != 0;
}
#else
#ifdef NON_MATCHING
#include "common.h"

/* a big-endian word from any address (the asm: lwl / lwr) */
static inline u32 loadWordUnaligned(const u8 *p) {
    return ((u32)p[0] << 24) | ((u32)p[1] << 16) | ((u32)p[2] << 8) | p[3];
}

s32 func_80036600(const void *s1, const void *s2, s32 len) {
    const u8 *a = s1;
    const u8 *b = s2;
    const u8 *end;
    s32 n;

    if (len >= 16) {
        if ((((u32)a ^ (u32)b) & 3) == 0) {
            /* same alignment: the 0..3 head bytes (the asm: one lwl from each side), then whole words */
            n = -(s32)a & 3;
            len -= n;
            while (n != 0) {
                if (*a++ != *b++) {
                    return 1;
                }
                n--;
            }
            n = len & ~3;
            len -= n;
            if (n != 0) {
                end = a + n;
                do {
                    if (*(const u32 *)a != *(const u32 *)b) {
                        return 1;
                    }
                    a += 4;
                    b += 4;
                } while (a != end);
            }
        } else {
            /* different alignment: bytes until s2 is word aligned, then unaligned words of s1 against words of s2 */
            n = -(s32)b & 3;
            len -= n;
            while (n != 0) {
                if (*a++ != *b++) {
                    return 1;
                }
                n--;
            }
            n = len & ~3;
            len -= n;
            if (n != 0) {
                end = a + n;
                do {
                    if (loadWordUnaligned(a) != *(const u32 *)b) {
                        return 1;
                    }
                    a += 4;
                    b += 4;
                } while (a != end);
            }
        }
    }
    /* the last 0..3 bytes, or everything when len < 16 */
    if (len > 0) {
        end = a + len;
        do {
            if (*a++ != *b++) {
                return 1;
            }
        } while (a != end);
    }
    return 0;
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl func_80036600\n"
    ".ent func_80036600\n"
    "func_80036600:\n"
    "xor $v0, $a0, $a1\n"
    "slti $at, $a2, 0x10\n"
    "bnez $at, .L800366DC\n"
    "nop\n"
    "andi $v0, $v0, 0x3\n"
    "bnez $v0, .L80036678\n"
    "negu $t8, $a0\n"
    "andi $t8, $t8, 0x3\n"
    "beqz $t8, .L80036640\n"
    "subu $a2, $a2, $t8\n"
    "addu $v0, $v1, $zero\n"
    "lwl $v0, 0x0($a0)\n"
    "lwl $v1, 0x0($a1)\n"
    "addu $a0, $a0, $t8\n"
    "bne $v0, $v1, .L80036708\n"
    "addu $a1, $a1, $t8\n"
    ".L80036640:\n"
    "addiu $at, $zero, -0x4\n"
    "and $a3, $a2, $at\n"
    "beqz $a3, .L800366DC\n"
    "subu $a2, $a2, $a3\n"
    "addu $a3, $a3, $a0\n"
    ".L80036654:\n"
    "lw $v0, 0x0($a0)\n"
    "lw $v1, 0x0($a1)\n"
    "addiu $a0, $a0, 0x4\n"
    "bne $v0, $v1, .L80036708\n"
    "addiu $a1, $a1, 0x4\n"
    "bne $a0, $a3, .L80036654\n"
    "nop\n"
    "b .L800366DC\n"
    "nop\n"
    ".L80036678:\n"
    "negu $a3, $a1\n"
    "andi $a3, $a3, 0x3\n"
    "beqz $a3, .L800366A8\n"
    "subu $a2, $a2, $a3\n"
    "addu $a3, $a3, $a0\n"
    ".L8003668C:\n"
    "lbu $v0, 0x0($a0)\n"
    "lbu $v1, 0x0($a1)\n"
    "addiu $a0, $a0, 0x1\n"
    "bne $v0, $v1, .L80036708\n"
    "addiu $a1, $a1, 0x1\n"
    "bne $a0, $a3, .L8003668C\n"
    "nop\n"
    ".L800366A8:\n"
    "addiu $at, $zero, -0x4\n"
    "and $a3, $a2, $at\n"
    "beqz $a3, .L800366DC\n"
    "subu $a2, $a2, $a3\n"
    "addu $a3, $a3, $a0\n"
    ".L800366BC:\n"
    "lwl $v0, 0x0($a0)\n"
    "lwr $v0, 0x3($a0)\n"
    "lw $v1, 0x0($a1)\n"
    "addiu $a0, $a0, 0x4\n"
    "bne $v0, $v1, .L80036708\n"
    "addiu $a1, $a1, 0x4\n"
    "bne $a0, $a3, .L800366BC\n"
    "nop\n"
    ".L800366DC:\n"
    "blez $a2, .L80036700\n"
    "addu $a3, $a2, $a0\n"
    ".L800366E4:\n"
    "lbu $v0, 0x0($a0)\n"
    "lbu $v1, 0x0($a1)\n"
    "addiu $a0, $a0, 0x1\n"
    "bne $v0, $v1, .L80036708\n"
    "addiu $a1, $a1, 0x1\n"
    "bne $a0, $a3, .L800366E4\n"
    "nop\n"
    ".L80036700:\n"
    "jr $ra\n"
    "addu $v0, $zero, $zero\n"
    ".L80036708:\n"
    "jr $ra\n"
    "addiu $v0, $zero, 0x1\n"
    ".end func_80036600\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
#endif /* TARGET_PC */
