#include "common.h"

typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    u8 pad4C[0x60 - 0x4C];
    u16 unk60;
    u16 unk62;
    u8 pad64[0x88 - 0x64];
} Part;

typedef struct {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0x14 - 6];
    Part *unk14;
    u8 pad18[0x138 - 0x18];
} Menu;

extern Menu D_8015A580;
extern s32 D_8015B930[4][11];
s32 func_801091F0_ovl3(void);
void func_80138D10_ovl3(void);

/* func_80140104_ovl3 - name: openSaveMenu(keep)
 *
 * Sets up the menu D_8015A580: clears D_8015B930 (4 rows of 11), func_80138D10_ovl3, entry 7 shows 0x61B or (game
 * mode 0 and keep 0) 0x61C, entry 6 shown only in game mode 0, cursor to 5. Returns state 0x1C. (Name inferred.)
 *
 * Terms:
 *   game mode  func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   menu       one of overlay 3's 0x138-byte menu records (in D_80158360 and on, one for each screen): +0x4 the entry
 *              the cursor is on, +0x14 the address of its entries.
 *   entry      one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0
 *              hides it), +0x60 what it shows.
 */
s32 func_80140104_ovl3(s32 arg0) {
    Part *p = D_8015A580.unk14;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 11; j++) {
            D_8015B930[i][j] = 0;
        }
    }
    func_80138D10_ovl3();
    p[1].unk62 = 0;
    if (func_801091F0_ovl3() == 0) {
        if (arg0 != 0) {
            p[7].unk60 = 0x61B;
        } else {
            p[7].unk60 = 0x61C;
        }
        p[6].unk4A &= 0xFFF0;
    } else {
        p[7].unk60 = 0x61B;
        p[6].unk4A |= 1;
    }
    D_8015A580.unk4 = 5;
    return 0x1C;
}
