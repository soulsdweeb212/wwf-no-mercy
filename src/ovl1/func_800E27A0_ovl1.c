#include "common.h"

void bzero(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800082A8 */
void func_800082A8(s32, s32, void *, s32 *);
#endif
extern u8 *D_800F5DEC[];

#ifdef TARGET_PC
/* PC: port_decls.h declares the fields void *, because each caller passes bytes of its own. The N64 text keeps the
 * bit position in the first of two s32s. */
void func_800E27A0_ovl1(void *packed, void *fields, s32 layout) {
    u8 *field = fields;
    u8 *entry;
    s32 bitPos;

    entry = D_800F5DEC[layout];
    bitPos = 0;
    bzero(packed, 4);
    func_800082A8(layout, 4, packed, &bitPos);
    while (entry[1] != 0) {
        func_800082A8(field[entry[0]], entry[1], packed, &bitPos);
        entry += 2;
    }
}
#else
void func_800E27A0_ovl1(void *arg0, u8 *arg1, s32 arg2) {
    s32 sp10[2];
    u8 *p;
    void *dst;

    p = D_800F5DEC[arg2];
    dst = arg0;
    sp10[0] = 0;
    bzero(dst, 4);
    func_800082A8(arg2, 4, dst, sp10);
    while (p[1] != 0) {
        func_800082A8(arg1[p[0]], p[1], dst, sp10);
        p += 2;
    }
}
#endif
