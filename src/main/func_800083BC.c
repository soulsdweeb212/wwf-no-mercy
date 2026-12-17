#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800266D0 and func_800266E4; bzero is declared below */
void func_800266D0(void *, s32, u8);
void func_800266E4(void *, s32, s32);
void bzero(s32, s32);
#else
/* PC: bzero with the types of its definition (src/main/bzero.c; port.h renames it port_bzero). */
void bzero(void *, s32);
#endif

/* func_800083BC - name: packText7(packed, chars, count)
 *
 * Packs count characters of 7 bits each (one byte each in chars) into packed: (count * 7 + 7) / 8 bytes, which it
 * clears first. Uses the bit cursor of func_800266D0 and func_800266E4.
 *
 * Worth knowing:
 *   - The N64 C keeps the packed buffer's address in an s32 and the 8-byte cursor in two s32s.
 */
#ifdef TARGET_PC
/* PC: the packed buffer is an address, an s32 on the N64; port_decls.h declares both buffers void *, because each
 * caller passes a record or text of its own. The bit cursor is port_decls.h's BitCursor (16 bytes here, 8 on the
 * N64). The N64 text's x is always 0 (a byte shifted right by 8, and two values masked to 9 bits and shifted right by
 * 9), so the loop ends at count characters. */
void func_800083BC(void *packed, void *chars, s32 count) {
    BitCursor cursor;
    s32 packedBytes = (count * 7 + 7) / 8;
    u8 *nextChar = chars;
    u8 *end;

    func_800266D0(&cursor, packed, packedBytes);
    bzero(packed, packedBytes);
    if (count > 0) {
        end = nextChar + count;
        do {
            func_800266E4(&cursor, *nextChar, 7);
            nextChar++;
        } while (nextChar < end);
    }
}
#else
void func_800083BC(s32 a, u8 *buf, s32 n) {
    s32 st[2];
    s32 p;
    s32 sz;
    s32 x;
    p = n * 7 + 7;
    sz = p / 8;
    func_800266D0(st, a, sz);
    bzero(a, sz);
    if (n > 0) {
        x = ((u8)p >> 8) + ((sz & 0x1FF) >> 9) + ((n & 0x1FF) >> 9);
        p = (s32)buf;
        n = n + p + x;
        do {
            func_800266E4(st, *(u8 *)p, 7);
            p++;
        } while (p < n);
    }
}
#endif
