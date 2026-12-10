/* @header
 * bcopy
 * VRAM 0x80036710 | ROM 0x37310 | size 0x31C
 * asm: asm/nonmatchings/main/bcopy.s
 * Originally func_80036710 (its address name in decompdecomp's split assembly); the name bcopy comes from decompdecomp's symbol list.
 */
/* bcopy: libultra bcopy(const void *src, void *dst, s32 len) (inferred: src/libc/bcopy.s; the same words as Revenge's
 * bcopy): copies len bytes, overlap allowed (memmove, but the source comes first). Returns dst in v0 (kept in a3); the
 * callers in src/ ignore it. Clobbers at, v1, a0..a3, t0..t5.
 * Step by step:
 *  - len == 0 or src == dst: return.
 *  - Direction. dst < src: forwards. Otherwise src + len is computed with the trapping `add`, and only if dst < src +
 *    len the copy runs backwards. Both compares are SIGNED (slt): fine for two KSEG0 / KSEG1 pointers. Two names of the
 *    same memory (0x80xxxxxx and 0xA0xxxxxx) are not recognised as overlapping.
 *  - Forwards: len < 16, or src and dst aligned differently (& 3): all bytes one by one (lb / sb, up to src + len).
 *    Otherwise 1, 2 or 3 bytes up to the word boundary (1 byte: lb; 2: lh; 3: lb, then lh, both loaded before they are
 *    stored), 32-byte blocks (eight lw, then eight sw), 16-byte blocks (four and four), single words, and the 0-3 bytes
 *    left by the byte loop.
 *  - Backwards: src += len and dst += len (two more trapping adds), then the mirror image downwards from the ends; the
 *    alignment that counts is that of the END pointers. The last bytes go down one by one to end - len.
 * The alignment test uses v0 and v1 = both & 3; the byte loops end on pointer == end (bne), without a check for len <
 * 0.
 * Edge cases: a negative len. dst < src: the byte loop runs up until the address space, or memory, ends. dst > src:
 * the add gives src + len < src <= dst, so also forwards, unless the sum crosses 0x80000000 (e.g. src 0x80000010, len
 * -0x20): then the add raises an Integer Overflow exception before anything is copied. A positive len cannot overflow
 * for real RDRAM addresses. No nop is there for a hazard: they fill delay slots, and the one at the very end, behind
 * the last b and its delay slot, is padding to 16 bytes (bzero follows; it is not in the size 0x31C above).
 * Callers: 181 jal in 104 functions (27 in main, 18 in overlay 1, 5 in overlay 2, 24 in overlay 3, 27 in overlay 5, 3
 * in overlay 4; its address is never taken), e.g. __osContRamRead, __osContRamWrite, __osGetId, __osPfsRWInode,
 * osPfsInitPak.
 * Why it stays asm: the three trapping adds; the compiler emits addu.
 * Tested against the ROM's instructions: 3,658 cases: overlapping buffers in both directions at every
 * distance -40..40 and with every length 0..99, separate buffers, all alignment pairs, lengths 0..100 and up to
 * 0x48D, src == dst, the 0xFFFFFFFF / 0 wraparound, negative len, and the overflow trap of the first and of the third
 * add: same memory, same v0 (for a negative len: same memory and same stop). The interpreter does not trap by itself:
 * the test makes `add` stop on a signed overflow, and misaligned lh / lw / sh / sw on an address error, in both
 * versions. Review: 3,703 cases per seed, two seeds (page ends, ranges that touch at either end,
 * lengths to 0x7FFFFFFF and INT_MIN, both sides of 0x80000000, garbage in all other registers): same behaviour. Only
 * when a word block runs off mapped memory (5 cases) can the model's first bad access be another word of the block:
 * the compiler orders the loads of a block its own way. */
#ifdef TARGET_PC
/* PC: the C version below cannot run on a PC. Its addTrap is a MIPS instruction in inline assembly, which a PC's
 * assembler cannot run as meant, and it compares and adds addresses as 32-bit integers, which cuts a 64-bit pointer
 * in half.
 * For len > 0 the N64 routine leaves the same bytes as memmove: it copies backwards exactly when dst lies inside
 * (src, src + len), where a forward copy would overwrite bytes it has not read yet. A negative len makes the N64 copy
 * until memory runs out or trap, so the PC stops with a message. port.h renames bcopy to port_bcopy.
 * __builtin_memmove is the compiler's memmove; it needs no system header, which would have to come before common.h.
 * Adapted from the WCW/nWo Revenge decompilation's src/main/bcopy.c (its port-groundwork branch, written for
 * Turnbuckle Dive). */
#include "common.h"

void *bcopy(const void *src, void *dst, s32 len) {
    if (len < 0) {
        port_fatal("bcopy: negative length %d", (int)len);
    }
    if (len != 0 && src != dst) {
        __builtin_memmove(dst, src, (size_t)len);
    }
    return dst;
}
#else
#ifdef NON_MATCHING
#include "common.h"

/* The TRAPPING add of the asm: on signed overflow the CPU raises an Integer Overflow exception, nothing is written. */
static inline s32 addTrap(s32 a, s32 b) {
    s32 r;
    __asm__ __volatile__("add %0, %1, %2" : "=r"(r) : "r"(a), "r"(b));
    return r;
}

void *bcopy(const void *src, void *dst, s32 len) {
    const s8 *s = src;
    s8 *d = dst;
    const s8 *end;

    if (len == 0 || s == (const s8 *)d) {
        return dst;
    }
    /* forwards unless dst lies in [src, src + len); both compares are signed, and the add runs only for dst >= src */
    if ((s32)d < (s32)s || !((s32)d < addTrap((s32)s, len))) {
        /* ---- forwards ---- */
        if (len >= 16 && ((u32)s & 3) == ((u32)d & 3)) {
            switch ((u32)s & 3) {
            case 1: {                       /* 3 bytes to the boundary: one byte, then a halfword */
                s8 b0 = s[0];
                s16 h1 = *(const s16 *)(s + 1);

                s += 3;
                d[0] = b0;
                *(s16 *)(d + 1) = h1;
                d += 3;
                len -= 3;
                break;
            }
            case 2:
                *(s16 *)d = *(const s16 *)s;
                s += 2;
                d += 2;
                len -= 2;
                break;
            case 3:
                *d++ = *s++;
                len -= 1;
                break;
            }
            while (len >= 32) {             /* eight words loaded, then eight stored */
                u32 w0 = ((const u32 *)s)[0], w1 = ((const u32 *)s)[1], w2 = ((const u32 *)s)[2], w3 = ((const u32 *)s)[3];
                u32 w4 = ((const u32 *)s)[4], w5 = ((const u32 *)s)[5], w6 = ((const u32 *)s)[6], w7 = ((const u32 *)s)[7];

                s += 32;
                ((u32 *)d)[0] = w0; ((u32 *)d)[1] = w1; ((u32 *)d)[2] = w2; ((u32 *)d)[3] = w3;
                ((u32 *)d)[4] = w4; ((u32 *)d)[5] = w5; ((u32 *)d)[6] = w6; ((u32 *)d)[7] = w7;
                d += 32;
                len -= 32;
            }
            while (len >= 16) {
                u32 w0 = ((const u32 *)s)[0], w1 = ((const u32 *)s)[1], w2 = ((const u32 *)s)[2], w3 = ((const u32 *)s)[3];

                s += 16;
                ((u32 *)d)[0] = w0; ((u32 *)d)[1] = w1; ((u32 *)d)[2] = w2; ((u32 *)d)[3] = w3;
                d += 16;
                len -= 16;
            }
            while (len >= 4) {
                *(u32 *)d = *(const u32 *)s;
                s += 4;
                d += 4;
                len -= 4;
            }
        }
        /* byte by byte: short or differently aligned buffers, and the 0..3 bytes left */
        if (len == 0) {
            return dst;
        }
        end = s + len;
        do {
            *d++ = *s++;
        } while (s != end);
        return dst;
    }

    /* ---- dst lies inside the source: from the top down ---- */
    s = (const s8 *)addTrap((s32)s, len);
    d = (s8 *)addTrap((s32)d, len);
    if (len >= 16 && ((u32)s & 3) == ((u32)d & 3)) {
        switch ((u32)s & 3) {
        case 3: {                       /* 3 bytes down to the boundary: one byte, then a halfword */
            s8 b0 = s[-1];
            s16 h1 = *(const s16 *)(s - 3);

            s -= 3;
            d[-1] = b0;
            *(s16 *)(d - 3) = h1;
            d -= 3;
            len -= 3;
            break;
        }
        case 2:
            *(s16 *)(d - 2) = *(const s16 *)(s - 2);
            s -= 2;
            d -= 2;
            len -= 2;
            break;
        case 1:
            *--d = *--s;
            len -= 1;
            break;
        }
        while (len >= 32) {
            u32 w0 = ((const u32 *)s)[-1], w1 = ((const u32 *)s)[-2], w2 = ((const u32 *)s)[-3], w3 = ((const u32 *)s)[-4];
            u32 w4 = ((const u32 *)s)[-5], w5 = ((const u32 *)s)[-6], w6 = ((const u32 *)s)[-7], w7 = ((const u32 *)s)[-8];

            s -= 32;
            ((u32 *)d)[-1] = w0; ((u32 *)d)[-2] = w1; ((u32 *)d)[-3] = w2; ((u32 *)d)[-4] = w3;
            ((u32 *)d)[-5] = w4; ((u32 *)d)[-6] = w5; ((u32 *)d)[-7] = w6; ((u32 *)d)[-8] = w7;
            d -= 32;
            len -= 32;
        }
        while (len >= 16) {
            u32 w0 = ((const u32 *)s)[-1], w1 = ((const u32 *)s)[-2], w2 = ((const u32 *)s)[-3], w3 = ((const u32 *)s)[-4];

            s -= 16;
            ((u32 *)d)[-1] = w0; ((u32 *)d)[-2] = w1; ((u32 *)d)[-3] = w2; ((u32 *)d)[-4] = w3;
            d -= 16;
            len -= 16;
        }
        while (len >= 4) {
            ((u32 *)d)[-1] = ((const u32 *)s)[-1];
            s -= 4;
            d -= 4;
            len -= 4;
        }
    }
    if (len == 0) {
        return dst;
    }
    s--;
    d--;
    end = s - len;
    do {
        *d-- = *s--;
    } while (s != end);
    return dst;
}
#else
/* Hand-written in the original; kept as top-level asm so the bytes match exactly. */
asm(
    ".set noreorder\n"
    ".set noat\n"
    ".globl bcopy\n"
    ".ent bcopy\n"
    "bcopy:\n"
    "beqz $a2, .L80036780\n"
    "addu $a3, $a1, $zero\n"
    "beq $a0, $a1, .L80036780\n"
    "nop\n"
    "slt $at, $a1, $a0\n"
    "bnez $at, .L80036744\n"
    "nop\n"
    "add $v0, $a0, $a2\n"
    "slt $at, $a1, $v0\n"
    "beqz $at, .L80036744\n"
    "nop\n"
    "b .L800368B0\n"
    "nop\n"
    ".L80036744:\n"
    "slti $at, $a2, 0x10\n"
    "bnez $at, .L80036760\n"
    "nop\n"
    "andi $v0, $a0, 0x3\n"
    "andi $v1, $a1, 0x3\n"
    "beq $v0, $v1, .L80036788\n"
    "nop\n"
    ".L80036760:\n"
    "beqz $a2, .L80036780\n"
    "nop\n"
    "addu $v1, $a0, $a2\n"
    ".L8003676C:\n"
    "lb $v0, 0x0($a0)\n"
    "addiu $a0, $a0, 0x1\n"
    "sb $v0, 0x0($a1)\n"
    "bne $a0, $v1, .L8003676C\n"
    "addiu $a1, $a1, 0x1\n"
    ".L80036780:\n"
    "jr $ra\n"
    "addu $v0, $a3, $zero\n"
    ".L80036788:\n"
    "beqz $v0, .L800367F4\n"
    "nop\n"
    "addiu $at, $zero, 0x1\n"
    "beq $v0, $at, .L800367D8\n"
    "nop\n"
    "addiu $at, $zero, 0x2\n"
    "beq $v0, $at, .L800367C0\n"
    "nop\n"
    "lb $v0, 0x0($a0)\n"
    "addiu $a0, $a0, 0x1\n"
    "sb $v0, 0x0($a1)\n"
    "addiu $a1, $a1, 0x1\n"
    "b .L800367F4\n"
    "addiu $a2, $a2, -0x1\n"
    ".L800367C0:\n"
    "lh $v0, 0x0($a0)\n"
    "addiu $a0, $a0, 0x2\n"
    "sh $v0, 0x0($a1)\n"
    "addiu $a1, $a1, 0x2\n"
    "b .L800367F4\n"
    "addiu $a2, $a2, -0x2\n"
    ".L800367D8:\n"
    "lb $v0, 0x0($a0)\n"
    "lh $v1, 0x1($a0)\n"
    "addiu $a0, $a0, 0x3\n"
    "sb $v0, 0x0($a1)\n"
    "sh $v1, 0x1($a1)\n"
    "addiu $a1, $a1, 0x3\n"
    "addiu $a2, $a2, -0x3\n"
    ".L800367F4:\n"
    "slti $at, $a2, 0x20\n"
    "bnez $at, .L80036850\n"
    "nop\n"
    "lw $v0, 0x0($a0)\n"
    "lw $v1, 0x4($a0)\n"
    "lw $t0, 0x8($a0)\n"
    "lw $t1, 0xC($a0)\n"
    "lw $t2, 0x10($a0)\n"
    "lw $t3, 0x14($a0)\n"
    "lw $t4, 0x18($a0)\n"
    "lw $t5, 0x1C($a0)\n"
    "addiu $a0, $a0, 0x20\n"
    "sw $v0, 0x0($a1)\n"
    "sw $v1, 0x4($a1)\n"
    "sw $t0, 0x8($a1)\n"
    "sw $t1, 0xC($a1)\n"
    "sw $t2, 0x10($a1)\n"
    "sw $t3, 0x14($a1)\n"
    "sw $t4, 0x18($a1)\n"
    "sw $t5, 0x1C($a1)\n"
    "addiu $a1, $a1, 0x20\n"
    "b .L800367F4\n"
    "addiu $a2, $a2, -0x20\n"
    ".L80036850:\n"
    "slti $at, $a2, 0x10\n"
    "bnez $at, .L8003688C\n"
    "nop\n"
    "lw $v0, 0x0($a0)\n"
    "lw $v1, 0x4($a0)\n"
    "lw $t0, 0x8($a0)\n"
    "lw $t1, 0xC($a0)\n"
    "addiu $a0, $a0, 0x10\n"
    "sw $v0, 0x0($a1)\n"
    "sw $v1, 0x4($a1)\n"
    "sw $t0, 0x8($a1)\n"
    "sw $t1, 0xC($a1)\n"
    "addiu $a1, $a1, 0x10\n"
    "b .L80036850\n"
    "addiu $a2, $a2, -0x10\n"
    ".L8003688C:\n"
    "slti $at, $a2, 0x4\n"
    "bnez $at, .L80036760\n"
    "nop\n"
    "lw $v0, 0x0($a0)\n"
    "addiu $a0, $a0, 0x4\n"
    "sw $v0, 0x0($a1)\n"
    "addiu $a1, $a1, 0x4\n"
    "b .L8003688C\n"
    "addiu $a2, $a2, -0x4\n"
    ".L800368B0:\n"
    "add $a0, $a0, $a2\n"
    "add $a1, $a1, $a2\n"
    "slti $at, $a2, 0x10\n"
    "bnez $at, .L800368D4\n"
    "nop\n"
    "andi $v0, $a0, 0x3\n"
    "andi $v1, $a1, 0x3\n"
    "beq $v0, $v1, .L80036904\n"
    "nop\n"
    ".L800368D4:\n"
    "beqz $a2, .L80036780\n"
    "nop\n"
    "addiu $a0, $a0, -0x1\n"
    "addiu $a1, $a1, -0x1\n"
    "subu $v1, $a0, $a2\n"
    ".L800368E8:\n"
    "lb $v0, 0x0($a0)\n"
    "addiu $a0, $a0, -0x1\n"
    "sb $v0, 0x0($a1)\n"
    "bne $a0, $v1, .L800368E8\n"
    "addiu $a1, $a1, -0x1\n"
    "jr $ra\n"
    "addu $v0, $a3, $zero\n"
    ".L80036904:\n"
    "beqz $v0, .L80036970\n"
    "nop\n"
    "addiu $at, $zero, 0x3\n"
    "beq $v0, $at, .L80036954\n"
    "nop\n"
    "addiu $at, $zero, 0x2\n"
    "beq $v0, $at, .L8003693C\n"
    "nop\n"
    "lb $v0, -0x1($a0)\n"
    "addiu $a0, $a0, -0x1\n"
    "sb $v0, -0x1($a1)\n"
    "addiu $a1, $a1, -0x1\n"
    "b .L80036970\n"
    "addiu $a2, $a2, -0x1\n"
    ".L8003693C:\n"
    "lh $v0, -0x2($a0)\n"
    "addiu $a0, $a0, -0x2\n"
    "sh $v0, -0x2($a1)\n"
    "addiu $a1, $a1, -0x2\n"
    "b .L80036970\n"
    "addiu $a2, $a2, -0x2\n"
    ".L80036954:\n"
    "lb $v0, -0x1($a0)\n"
    "lh $v1, -0x3($a0)\n"
    "addiu $a0, $a0, -0x3\n"
    "sb $v0, -0x1($a1)\n"
    "sh $v1, -0x3($a1)\n"
    "addiu $a1, $a1, -0x3\n"
    "addiu $a2, $a2, -0x3\n"
    ".L80036970:\n"
    "slti $at, $a2, 0x20\n"
    "bnez $at, .L800369CC\n"
    "nop\n"
    "lw $v0, -0x4($a0)\n"
    "lw $v1, -0x8($a0)\n"
    "lw $t0, -0xC($a0)\n"
    "lw $t1, -0x10($a0)\n"
    "lw $t2, -0x14($a0)\n"
    "lw $t3, -0x18($a0)\n"
    "lw $t4, -0x1C($a0)\n"
    "lw $t5, -0x20($a0)\n"
    "addiu $a0, $a0, -0x20\n"
    "sw $v0, -0x4($a1)\n"
    "sw $v1, -0x8($a1)\n"
    "sw $t0, -0xC($a1)\n"
    "sw $t1, -0x10($a1)\n"
    "sw $t2, -0x14($a1)\n"
    "sw $t3, -0x18($a1)\n"
    "sw $t4, -0x1C($a1)\n"
    "sw $t5, -0x20($a1)\n"
    "addiu $a1, $a1, -0x20\n"
    "b .L80036970\n"
    "addiu $a2, $a2, -0x20\n"
    ".L800369CC:\n"
    "slti $at, $a2, 0x10\n"
    "bnez $at, .L80036A08\n"
    "nop\n"
    "lw $v0, -0x4($a0)\n"
    "lw $v1, -0x8($a0)\n"
    "lw $t0, -0xC($a0)\n"
    "lw $t1, -0x10($a0)\n"
    "addiu $a0, $a0, -0x10\n"
    "sw $v0, -0x4($a1)\n"
    "sw $v1, -0x8($a1)\n"
    "sw $t0, -0xC($a1)\n"
    "sw $t1, -0x10($a1)\n"
    "addiu $a1, $a1, -0x10\n"
    "b .L800369CC\n"
    "addiu $a2, $a2, -0x10\n"
    ".L80036A08:\n"
    "slti $at, $a2, 0x4\n"
    "bnez $at, .L800368D4\n"
    "nop\n"
    "lw $v0, -0x4($a0)\n"
    "addiu $a0, $a0, -0x4\n"
    "sw $v0, -0x4($a1)\n"
    "addiu $a1, $a1, -0x4\n"
    "b .L80036A08\n"
    "addiu $a2, $a2, -0x4\n"
    "nop\n"
    ".end bcopy\n"
    ".set at\n"
    ".set reorder\n"
);
#endif
#endif /* TARGET_PC */
