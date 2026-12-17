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
