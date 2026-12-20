#include "common.h"

void bzero(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80008468 and func_800E2838_ovl1 */
void func_80008468(u8 *, u8 *, s32);
void func_800E2838_ovl1(u8 *, u8 *);
#endif
void func_800E3F64_ovl1(u8 *, u8 *);
#ifdef TARGET_PC
/* PC: the 15 teams of 0x22 bytes at D_800BD4D0 + 0xD8 are D_800BD5A8, as func_800E4218_ovl1 names them; D_800BD4D0
 * ends before them. */
extern u8 D_800BD5A8[];
#else
extern u8 D_800BD4D0[];
#endif
extern u8 *D_800F6134;

/* func_800E430C_ovl1 - name: loadBlock6E60(texts)
 *
 * The other way of saveBlock6E60 (func_800E4218_ovl1), into texts and the 15 records of D_800BD5A8 (0x22 bytes
 * each; D_800BD4D0 + 0xD8 in the code).
 */
void func_800E430C_ovl1(u8 *arg0) {
    u8 *base;
    u8 *s;
    u8 *d;
    s32 i;

    base = D_800F6134;
    bzero(arg0, 0x36);
#ifdef TARGET_PC
    /* PC: the teams (see above). */
    d = D_800BD5A8;
#else
    d = D_800BD4D0 + 0xD8;
#endif
    bzero(d, 0x1FE);
    func_80008468(arg0, base + 0x6E60, 0x14);
    func_80008468(arg0 + 0x16, base + 0x6E72, 0x14);
    arg0[0x2C] = base[0x6F56];
    arg0[0x2D] = base[0x6F57];
    arg0[0x2E] = base[0x6F58];
    s = base + 0x6E84;
    for (i = 0; i < 0xF; i++) {
        *d = *s;
        func_800E2838_ovl1(s + 0xA, d + 0xF);
        func_800E3F64_ovl1(s + 1, d);
        s += 0xE;
        d += 0x22;
    }
}
