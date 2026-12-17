#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800266D0 and func_800266E4 */
void func_800266D0(void *, s32, s32);
void func_800266E4(void *, s32, s32);
#endif
s32 func_80026798(void *, s32);
void bzero(s32, s32);

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800083BC */
void func_800083BC(s32 a, u8 *buf, s32 n);
#endif

/* func_80008468 - name: unpackText7(chars, packed, count)
 *
 * The other way of packText7 (func_800083BC): reads count 7-bit characters from packed into chars, one byte each.
 */
#ifdef TARGET_PC
/* PC: the packed buffer is an address, an s32 on the N64; port_decls.h declares both buffers void *, because each
 * caller passes a record or text of its own. The bit cursor is port_decls.h's BitCursor (16 bytes here, 8 on the
 * N64, where the text keeps it in a 4-byte local and the frame's spare bytes behind it). */
void func_80008468(void *chars, void *packed, s32 count) {
    BitCursor cursor;
    s32 packedBytes = (count * 7 + 7) / 8;
    s8 *nextChar = chars;
    s8 *end;

    func_800266D0(&cursor, packed, packedBytes & 0xFF);
    if (count > 0) {
        end = nextChar + count;
        do {
            *nextChar = func_80026798(&cursor, 7);
            nextChar++;
        } while (nextChar < end);
    }
}
#else
void func_80008468(s8 *buf, s32 x, s32 n) {
    s32 st;
    s32 sz = (n * 7 + 7) / 8;
    func_800266D0(&st, x, sz & 0xFF);
    if (n > 0) {
        s32 end = n + (s32)buf;
        do {
            *buf = func_80026798(&st, 7);
            buf++;
        } while ((s32)buf < end);
    }
}
#endif
