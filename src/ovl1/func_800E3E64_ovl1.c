#include "common.h"

void bzero(void *, s32);
void func_80004EE8(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E27A0_ovl1 and func_800E3CE0_ovl1 */
void func_800E27A0_ovl1(u8 *, u8 *, s32);
void func_800E3AD8_ovl1(u8 *);
void func_800E3CE0_ovl1(u8 *);
#else
void func_800E3AD8_ovl1(u8 *);
#endif
extern s32 D_80091C88;
extern s32 D_80097EC8;
extern s32 D_800A957C;
extern u8 D_800A958B;
extern u8 D_800AA044[];
extern u8 *D_800F6134;

void func_800E3E64_ovl1(void) {
    u8 *base = D_800F6134;
    u8 *p = base + 0x6F90;
    s32 *f = &D_800A957C;
    s32 n;
    s32 flags;

    bzero(p, 0x88);
    base[0x6F90] = *f;
    base[0x6F91] = D_80097EC8;
    base[0x6F92] = D_80091C88;
    base[0x6F93] = D_800A958B - 1;
    func_800E3AD8_ovl1(base + 0x6F98);
    func_800E3CE0_ovl1(base + 0x6FC8);
    flags = *f;
    if (flags & 0x40) {
        n = 4;
    } else if (flags & 0x10) {
        n = 4;
    } else if (flags & 2) {
        n = 1;
    } else {
        n = 0;
    }
    func_800E27A0_ovl1(p + 4, D_800AA044, n);
    func_80004EE8();
}
