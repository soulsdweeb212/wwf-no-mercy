#include "common.h"

typedef struct {
    u8 pad0[0xC];
    u8 unkC;
} Unk54;

typedef struct {
    u8 pad0[0x10];
    u8 unk10;
    u8 unk11;
    u8 pad12[0x3C];
    u16 unk4E[1][5];
} Unk80097EC0;

typedef struct {
    u8 pad0[8];
    s32 unk8;
} Unk800A10E4;

void func_800EBE0C_ovl1(s32, s32);
#ifdef TARGET_PC
/* PC: func_800EBFDC_ovl1 returns a u16, as its definition does. It takes a row of the run record's +0x58
 * (port_decls.h, RunMatchLog), which its file reads through a view of its own. */
u16 func_800EBFDC_ovl1(s32, void *);
#else
s32 func_800EBFDC_ovl1(s32, u16 *);
#endif
#ifndef TARGET_PC /* on PC, the file reaches D_80097EC0 through port_decls.h's RunRecord (below) */
extern Unk80097EC0 D_80097EC0;
extern Unk54 *D_80097F14;
#endif
extern Unk800A10E4 D_800A10E4;

/* func_800EDFBC_ovl1 - name: pickMatchOpponents()
 *
 * Unless the match forbids it (D_80097F14 +0xC bit 0x10, D_800A10E4 +8 bits 0xA0000), takes the wrestlers in places 0
 * and 1 of the current match's row of the run record's +0x58 (matchPlaceCode, func_800EBFDC_ovl1, given 4 and 5, of
 * which it uses the low two bits) and passes them to func_800EBE0C_ovl1.
 *
 * Worth knowing:
 *   - b is left unset unless the run's kind (+0x11) is 1.
 *   - The C names the row unk4E[unk10]: unk10 counts the matches from 1, so it is row unk10 - 1 of +0x58.
 */
#ifdef TARGET_PC
/* PC: the run record through its type: D_80097F14, its +0x54, holds the current match's row number in D_800F8FA4 on
 * the PC, not the row's address. */
extern RunRecord D_80097EC0;

void func_800EDFBC_ovl1(void) {
    s32 a;
    s32 b;
    RunMatch *match = &D_800F8FA4[D_80097EC0.matchRow];

    if (!(match->unkC & 0x10) && !(D_800A10E4.unk8 & 0xA0000)) {
        /* N64: unk4E[unk10], the ten bytes at +0x4E + unk10 * 10: the current match's row unk58[unk10 - 1] (unk10
         * counts the matches from 1, as func_800EE640_ovl1 shows). */
        RunMatchLog *matchLog = &D_80097EC0.unk58[D_80097EC0.unk10 - 1];

        a = func_800EBFDC_ovl1(4, matchLog);
        if (D_80097EC0.unk11 == 1) {
            b = func_800EBFDC_ovl1(5, matchLog);
        }
        func_800EBE0C_ovl1(a, b);
    }
}
#else
void func_800EDFBC_ovl1(void) {
    s32 a;
    s32 b;

    if (!(D_80097F14->unkC & 0x10) && !(D_800A10E4.unk8 & 0xA0000)) {
        a = func_800EBFDC_ovl1(4, D_80097EC0.unk4E[D_80097EC0.unk10]);
        if (D_80097EC0.unk11 == 1) {
            b = func_800EBFDC_ovl1(5, D_80097EC0.unk4E[D_80097EC0.unk10]);
        }
        func_800EBE0C_ovl1(a, b);
    }
}
#endif
