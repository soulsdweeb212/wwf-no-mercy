#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80008350 */
s32 func_80008350(u8, s32, s32 *);
#endif
extern u8 *D_800F5DEC[];

/* func_800E2838_ovl1 - name: unpackFields(packed, fields)
 *
 * The other way of packFields (func_800E27A0_ovl1): reads the layout's number (4 bits) into fields[0], then each
 * field of that layout (D_800F5DEC) into its place in fields.
 */
#ifdef TARGET_PC
/* PC: the packed bytes are an address, an s32 on the N64; port_decls.h declares both places void *, because each
 * caller passes bytes of its own. */
void func_800E2838_ovl1(void *packed, void *fields) {
    u8 *field = fields;
    s32 bitPos;
    u8 *layout;

    bitPos = 0;
    field[0] = func_80008350(4, packed, &bitPos);
    for (layout = D_800F5DEC[field[0]]; layout[1] != 0; layout += 2) {
        field[layout[0]] = func_80008350(layout[1], packed, &bitPos);
    }
}
#else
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
#endif
