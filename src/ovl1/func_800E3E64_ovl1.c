#include "common.h"

void bzero(void *, s32);
void func_80004EE8(void);
void func_800E27A0_ovl1(u8 *, u8 *, s32);
void func_800E3AD8_ovl1(u8 *);
void func_800E3CE0_ovl1(u8 *);
extern s32 D_80091C88;
extern s32 D_80097EC8;
extern s32 D_800A957C;
extern u8 D_800A958B;
extern u8 D_800AA044[];
extern u8 *D_800F6134;

/* func_800E3E64_ovl1 - name: saveBlock6F90()
 *
 * The other way of loadBlock6F90 (func_800E3DD0_ovl1): clears the block, packs it, and saves the image
 * (func_80004EE8). The fields record's layout is 4 when bit 6 or bit 4 of D_800A957C is set, 1 for bit 1, else 0.
 *
 * Worth knowing:
 *   - The fourth byte is D_800A958B less 1: D_800A958B is the low byte of the 16-bit D_800A958A that loadBlock6F90
 *     sets (plus 1).
 */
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
