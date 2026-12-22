#include "common.h"

extern u8 D_80063560[];
extern u8 D_80069660;
extern s32 D_8004597C;
extern s32 D_800A8958[];
extern u16 D_800BD900[];

u8 *func_80008D50(s32 i);

s32 func_80008A58(u8 c);

s32 func_80008824(u8 *p);

typedef struct {
    u8 *str;
    u8 pad[0xE];
    u16 flags;
    u16 cnt;
    s32 sum;
} S8694;

/* func_80008694 - name: textChecksum(slot)
 *
 * Counts the bytes of a text slot's text (+0x00) and adds them up into a check sum: for each byte, in turn,
 * sum += byte << ((byte + count) & 0xF), where count is how many bytes came before it. It stops at the text's end (a
 * 0 byte) or, when bit 0 of the slot's flags (+0x12) is set, at the first new line (0x0A). The count goes into +0x14
 * and the sum into +0x18. A text given as a number (bit 30 of +0x00 set) is not read: both stay 0.
 *
 * Terms:
 *   text slot   an entry of the text table D_80091C84 (0x80 entries of 0x1C bytes): the text (+0x00: its address,
 *               or 0x40000000 | a number), the drawn image (+0x04), its bytes (+0x08), pitch (+0x0C), height
 *               (+0x0E) and width (+0x10), the flags it was drawn with (+0x12), and this function's count (+0x14)
 *               and sum (+0x18).
 *   check sum   one number made from every byte of the text, so that two different texts rarely give the same one.
 *
 * Worth knowing:
 *   - Only func_80009E88 calls it, on a slot it builds on the stack: it then looks for a slot of the table with the
 *     same text, flags, count and sum, so a text at the same address whose bytes have changed does not find the old
 *     slot.
 *   - Bytes are counted, not characters: a two-byte character (func_80007F34) counts as two.
 *   - The file declares functions and data it does not use.
 */
void func_80008694(S8694 *s) {
    u8 *p = s->str;
    s->sum = 0;
    s->cnt = 0;
    if (!((u32)s->str & 0x40000000)) {
        while (*p != 0) {
            if ((s->flags & 1) && *p == 10) break;
            s->sum += *p << ((*p + s->cnt) & 0xF);
            p++;
            s->cnt++;
        }
    }
}
