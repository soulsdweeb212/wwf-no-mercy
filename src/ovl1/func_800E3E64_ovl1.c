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
#ifdef TARGET_PC
/* PC: D_80097EC8 is the field at +0x08 of the run record D_80097EC0 (port_decls.h's RunRecord), D_800A957C the field
 * at +0x104 of D_800A9478 (port_decls.h's MatchRules) (docs/port.md, "Names inside other objects"). D_800A958B is the
 * low byte of the 16-bit field at +0x112 (D_800A958A): the N64 reads it with lbu at 0x800A958B, the second byte of the
 * big-endian number, which the PC takes from the number (pc_rules.md 3.10). */
extern RunRecord D_80097EC0;
extern MatchRules D_800A9478;
#define D_80097EC8 D_80097EC0.unk8
#define D_800A957C D_800A9478.unk104
#define D_800A958B ((u8)D_800A9478.unk112)
#else
extern s32 D_80097EC8;
extern s32 D_800A957C;
extern u8 D_800A958B;
#endif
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
