#include "common.h"

/* func_80008350 - name: readBits(bitCount, buf, bitPos)
 *
 * Reads a field of bitCount bits (up to 25) from the bit stream buf at bit *bitPos, and moves *bitPos on by bitCount.
 *
 * Terms:
 *   bit stream   fields of any number of bits, one after the other; the bits fill each byte from its lowest bit up.
 *   bit position the number of bits from the start of buf.
 *
 * Worth knowing:
 *   - It reads the four bytes from bitPos / 8 on, the lowest first, so it may read up to 3 bytes past the field.
 */
#ifdef TARGET_PC
/* PC: port_decls.h declares the buffer void *, because each caller passes a record of its own. */
s32 func_80008350(s32 bitCount, void *buf, s32 *bitPos) {
    s32 firstBit = *bitPos;
    u8 *bytes = (u8 *)buf + firstBit / 8;
    u32 word;

    word = bytes[0] | (bytes[1] << 8) | (bytes[2] << 16) | (bytes[3] << 24);
    *bitPos = firstBit + bitCount;
    return (word >> (firstBit & 7)) & ((1 << bitCount) - 1);
}
#else
s32 func_80008350(s32 n, u8 *buf, s32 *pos) {
    s32 p = *pos;
    u8 *b = buf + p / 8;
    u32 w;
    w = b[0] | (b[1] << 8) | (b[2] << 16) | (b[3] << 24);
    *pos = p + n;
    return (w >> (p & 7)) & ((1 << n) - 1);
}
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800266D0 and func_800266E4 */
void func_800266D0(void *, s32, s32);
void func_800266E4(void *, s32, s32);
#endif
s32 func_80026798(void *, s32);
void bzero(s32, s32);


void func_800266D0b(void *, s32);

