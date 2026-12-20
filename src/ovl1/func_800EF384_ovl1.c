#include "common.h"

typedef struct {
    u8 unk0[8];
} Unk80097FB8;

extern Unk80097FB8 D_80097FB8[];
extern s16 D_8009ED10[];
extern s32 D_800A4038[];
extern s32 D_800A6028[];
extern s32 D_800A8958[];
extern u8 D_800A9358[];
extern u8 D_800A98E0[];
extern u16 D_800BD4D0[];

/* func_800EF384_ovl1 - name: setEntrant(slot, code)
 *
 * Empties slot (D_800A4038 = -1, D_800BD4D0 = 0xFFFF, D_800A8958 = 0) for code 0, else writes code's id and costume
 * into the match's lists, gives the slot full health and body values (100 and five 50s in its row at run record
 * +0xF8) and 3 into D_8009ED10 and D_800A98E0. Clears the slot's D_800A6028 (0: the computer plays it).
 *
 * Worth knowing:
 *   - D_80097FB8, D_8009ED10 and D_800A6028 in the C are places inside the run record, D_8009ED0C and D_800A5FB8.
 */
void func_800EF384_ovl1(s32 arg0, u32 arg1) {
    Unk80097FB8 *p = &D_80097FB8[arg0];

    if (arg1 == 0) {
        D_800A4038[arg0] = -1;
        D_800BD4D0[arg0] = 0xFFFF;
        D_800A8958[arg0] = 0;
    } else {
        D_800A4038[arg0] = arg1 & 0xFFF;
        D_800BD4D0[arg0] = arg1 & 0xFFF;
        D_800A8958[arg0] = (arg1 >> 12) & 0xF;
        D_800A9358[arg0] = (arg1 >> 12) & 0xF;
        p->unk0[0] = 0x64;
        p->unk0[5] = 0x32;
        p->unk0[4] = 0x32;
        p->unk0[3] = 0x32;
        p->unk0[2] = 0x32;
        p->unk0[1] = 0x32;
        p->unk0[7] = 0;
        p->unk0[6] = 0;
        D_8009ED10[arg0] = 3;
        D_800A98E0[arg0] = 3;
    }
    D_800A6028[arg0] = 0;
}
