#include "common.h"

void func_800266D0(void *, s32, u8);
void func_800266E4(void *, s32, s32);
void bzero(s32, s32);

/* func_800083BC - name: packText7(packed, chars, count)
 *
 * Packs count characters of 7 bits each (one byte each in chars) into packed: (count * 7 + 7) / 8 bytes, which it
 * clears first. Uses the bit cursor of func_800266D0 and func_800266E4.
 *
 * Worth knowing:
 *   - The N64 C keeps the packed buffer's address in an s32 and the 8-byte cursor in two s32s.
 */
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
