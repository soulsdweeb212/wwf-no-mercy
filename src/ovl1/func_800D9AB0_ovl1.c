#include "common.h"

typedef struct {
    s16 v[9];
} Tbl;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800D9A5C_ovl1 */
s32 func_800D9A5C_ovl1(s16);
#endif
void func_800D9CC0_ovl1(s16);
extern Tbl D_80103240;
extern u8 D_80103870[];

/* func_800D9AB0_ovl1 - name: unlockState(kind, item, sub)
 *
 * Whether item (and sub) of a kind is open, by the unlock table of that kind: loads the table (func_800D9CC0_ovl1,
 * resource D_80103240[kind]) and walks its entries of three big-endian 16-bit values (item, sub, flag), up to an entry
 * whose three values are all negative. Returns 1 when an entry for item with this sub (or with sub -1) has its flag
 * set (func_800D9A5C_ovl1), 0 when there are such entries but none has its flag set, and 2 when there is none.
 * Returns 0 for a kind of 9 or more, and 2 for a negative item.
 *
 * Terms:
 *   flag   one of the 0xAF bits at D_800BD900 + 0x10 (func_800D9A5C_ovl1 reads one, func_800D9A10_ovl1 sets one),
 *          which the save keeps (func_800E2C44_ovl1).
 *
 * Worth knowing:
 *   - Kind 4 with item 0x10 is looked up as kind 5 with item sub.
 *   - That the flags unlock things is inferred: func_80025BA8 and overlays 3 and 5 ask, func_800ED210_ovl1 sets.
 */
s32 func_800D9AB0_ovl1(s32 arg0, s32 arg1, s32 arg2) {
    s16 x = arg0;
    s16 y = arg1;
    s16 z = arg2;
    Tbl tbl = D_80103240;
    s16 a;
    s16 b;
    s16 c;
    u8 *p;
    s32 lo;
    s32 hi;
    s32 found;

    if ((u16)arg0 >= 9) {
        return 0;
    }
    if ((s16)arg1 < 0) {
        return 2;
    }
    if (((s16)arg0 == 4) & ((s16)arg1 == 0x10)) {
        x = 5;
        y = z;
    }
    p = D_80103870;
    func_800D9CC0_ovl1(tbl.v[x]);
    found = 0;
    do {
        a = *p++ << 8;
        lo = *p++;
        a |= lo;
        b = *p++ << 8;
        lo = *p++;
        b |= lo;
        c = *p++ << 8;
        lo = *p++;
        c |= lo;
        if (a == y) {
            if ((b == (s16)arg2) | (b == -1)) {
                if (func_800D9A5C_ovl1(c) & 0xFF) {
                    return 1;
                }
                found = 1;
            }
        }
    } while (((a >= 0) | (b >= 0)) || c >= 0);
    return (found ^ 1) * 2;
}
