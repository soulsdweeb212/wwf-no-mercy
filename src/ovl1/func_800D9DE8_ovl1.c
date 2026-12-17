#include "common.h"

typedef struct {
    s16 v[9];
} Tbl;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800D9AB0_ovl1 */
s32 func_800D9AB0_ovl1(s16, s16, s16);
#endif
void func_800D9CC0_ovl1(s16);
extern Tbl D_80103240;
extern u8 D_80103870[];

/* func_800D9DE8_ovl1 - name: listLockedItems(kind, item, out)
 *
 * Writes into out, once each, what the unlock table of kind still keeps locked (unlockState, func_800D9AB0_ovl1,
 * answers 0): the item of every entry whose sub is -1, and the sub of every entry for item. Returns how many it
 * wrote; 0 for a kind of 9 or more or when out is NULL.
 *
 * Worth knowing:
 *   - Kind 4 with item 0x10 uses the table of kind 5, as unlockState does. Overlay 5's functions call it.
 */
s32 func_800D9DE8_ovl1(s32 arg0, s32 arg1, s16 *arg2) {
    s16 x = arg0;
    Tbl tbl = D_80103240;
    s16 a;
    s16 b;
    s16 c;
    u8 *p;
    s16 *out;
    s32 lo;
    s32 hi;
    s32 n;
    s32 i;

    if ((u16)arg0 >= 9) {
        return 0;
    }
    if (arg2 == NULL) {
        return 0;
    }
    if (((s16)arg0 == 4) & ((s16)arg1 == 0x10)) {
        x = 5;
    }
    func_800D9CC0_ovl1(tbl.v[x]);
    p = D_80103870;
    out = arg2;
    n = 0;
    do {
        a = *p++ << 8;
        lo = *p++;
        a |= lo;
        b = *p++ << 8;
        lo = *p++;
        b |= lo;
        hi = *p++ << 8;
        lo = *p++;
        c = lo | hi;
        if (b == -1) {
            if (!(func_800D9AB0_ovl1(x, a, -1) & 0xFF)) {
                for (i = 0; i < n; i++) {
                    if (arg2[i] == a) {
                        break;
                    }
                }
                if (i == n) {
                    *out++ = a;
                    n++;
                }
            }
        } else if (a == (s16)arg1) {
            if (!(func_800D9AB0_ovl1(x, a, b) & 0xFF)) {
                for (i = 0; i < n; i++) {
                    if (arg2[i] == b) {
                        break;
                    }
                }
                if (i == n) {
                    *out++ = b;
                    n++;
                }
            }
        }
    } while (((a >= 0) | (b >= 0)) || c >= 0);
    return n;
}
