#include "common.h"

typedef struct {
    u8 unk0[0x60];
    u16 unk60;
    u8 unk62[0x26];
} Part; /* 0x88 */

typedef struct {
    u8 unk0[0x31];
    u8 unk31[0x1D];
} Info; /* 0x4E */

void bcopy(void *, void *, s32);
void func_8001AC44(u8 *, u8 *);
u8 *func_800E6DDC_ovl1(s32);
void func_801420F0_ovl3(void);
extern Part *D_8015B1C4;
extern Info *D_80106618;
extern Info *D_80106510;
extern u8 *D_8015B898;

/* func_80140950_ovl3 - name: stepCostume(step)
 *
 * Moves the editor to the next or previous costume (step added, modulo 4, to the costume number in entry 10's key of
 * D_8015B1C4): points D_80106510 at that costume of D_80106618, unpacks its looks into D_8015B898 (func_8001AC44),
 * copies them to overlay 1's parts and refreshes the menu (func_801420F0_ovl3).
 *
 * Terms:
 *   menu   one of overlay 3's 0x138-byte menu records (in D_80158360 and on, one for each screen): +0x4 the entry the
 *          cursor is on, +0x14 the address of its entries.
 *   entry  one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0 hides
 *          it), +0x60 what it shows.
 */
void func_80140950_ovl3(s32 arg0) {
    s32 n = ((D_8015B1C4[10].unk60 & 3) + arg0) & 3;

    D_80106510 = &D_80106618[n];
    D_8015B1C4[10].unk60 = n | 0x8400;
    func_8001AC44(D_80106510->unk31, D_8015B898);
    bcopy(D_8015B898, func_800E6DDC_ovl1(0), 0x3F);
    func_801420F0_ovl3();
}
