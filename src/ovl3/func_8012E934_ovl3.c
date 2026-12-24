#include "common.h"

typedef struct {
    u8 pad0[0x100];
    s8 unk100;
    u8 pad101[3];
    s32 unk104;
    s16 unk108;
    s16 unk10A;
    s16 unk10C;
    s16 unk10E;
    s16 unk110;
    s16 unk112;
    s16 unk114;
} Game;

typedef struct {
    u8 pad0[0x60];
    u16 unk60;
    u8 pad62[0x12];
    s16 unk74;
    u8 pad76[0x12];
} Part;

extern Game D_800A9478;
extern Part *D_80158E6C;

s32 func_801091F0_ovl3(void);
void func_8012E784_ovl3(Part *, s32);

/* func_8012E934_ovl3 - name: openCountMenu()
 *
 * Fills the menu at D_80158E6C: entry 0 by setCountEntry (func_8012E784_ovl3), entry 1's text by the rule flags and
 * the game mode (0x902, 0x981 or 0x900); returns 9, the screen to go to (inferred).
 *
 * Terms:
 *   game mode   func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   rule flags  the s32 at D_800A9478 + 0x104; bit 1 (2) is read as two slots a side, a team match (inferred).
 *   screen      one of the menus' 0x2B screens, each with a 0x138-byte menu record in D_80158360; D_800457A4 is the one
 *               shown.
 *   menu        one of overlay 3's 0x138-byte menu records (in D_80158360 and on, one for each screen): +0x4 the entry
 *               the cursor is on, +0x14 the address of its entries.
 *   entry       one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0
 *               hides it), +0x60 what it shows.
 */
s32 func_8012E934_ovl3(void) {
    Part *p = D_80158E6C;

    if (func_801091F0_ovl3() == 2) {
        func_8012E784_ovl3(p, 0);
    } else if (D_800A9478.unk104 & 0x200) {
        func_8012E784_ovl3(p, D_800A9478.unk114);
    } else {
        func_8012E784_ovl3(p, D_800A9478.unk112);
    }
    if (D_800A9478.unk104 & 0x200) {
        p[1].unk60 = 0x902;
    } else if (D_800A9478.unk104 & 2) {
        p[1].unk60 = 0x981;
    } else if (func_801091F0_ovl3() == 2) {
        p[1].unk60 = 0x900;
    } else {
        p[1].unk60 = 0x902;
    }
    p[0].unk74 = 0;
    p[1].unk74 = 0;
    return 9;
}
