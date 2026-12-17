#include "common.h"

s32 func_80008350(u8, s32, s32 *);
extern u8 *D_800F5DEC[];

/* func_800E2838_ovl1 - name: unpackFields(packed, fields)
 *
 * The other way of packFields (func_800E27A0_ovl1): reads the layout's number (4 bits) into fields[0], then each
 * field of that layout (D_800F5DEC) into its place in fields.
 */
void func_800E2838_ovl1(s32 arg0, u8 *arg1) {
    s32 a = arg0;
    s32 sp10;
    u8 *p;

    sp10 = 0;
    *arg1 = func_80008350(4, a, &sp10);
    for (p = D_800F5DEC[*arg1]; p[1] != 0; p += 2) {
        arg1[p[0]] = func_80008350(p[1], a, &sp10);
    }
}
