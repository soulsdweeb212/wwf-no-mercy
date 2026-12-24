#include "common.h"

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[0xC];
    s16 unk114;
} Game;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} S800BD930;

typedef struct {
    u8 pad0[0x62];
    u16 unk62;
    u8 pad64[0x24];
} Part;

extern s16 D_800457A4;
extern Game D_800A9478;
extern S800BD930 D_800BD930;
extern s32 D_80104CFC;
extern s32 D_801582A8;
extern Part *D_801590DC;
s32 func_801091F0_ovl3(void);
s32 func_8010AD10_ovl3(s32);
s32 func_8010BDF0_ovl3(s32);
s32 func_8010F170_ovl3(void);

/* func_8010F194_ovl3 - name: pickSideColour()
 *
 * Sets D_80104CFC, the colour that func_801073EC_ovl3 gives the wrestler lists, by the screen: on 0x1A and 0x1B the
 * byte +3 of the chosen match slot minus 1 (of the slot's side, func_8010BDF0_ovl3, with bit 16 of the rule flags and
 * five or more slots) in game modes 0, 1, 4, 5 and 6, 5 in modes 3 and 13; 5 on 0x1C and 0x2A; func_8010F170_ovl3's
 * on 0x1E and 0xB for some entries; else 0.
 *
 * Terms:
 *   game mode    func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   rule flags   the s32 at D_800A9478 + 0x104; bit 1 (2) is read as two slots a side, a team match (inferred).
 *   match slots  the 50 rows of 0xC bytes at D_800A9478 + 0x128: +0x0 a wrestler, +0x2 his costume in the low two bits,
 *                +0x3 a team or side byte (inferred).
 *   entry        one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0
 *                hides it), +0x60 what it shows.
 */
void func_8010F194_ovl3(void) {
    switch (D_800457A4) {
    case 0x1A:
    case 0x1B:
        switch (func_801091F0_ovl3()) {
        case 0:
        case 1:
        case 4:
        case 5:
        case 6:
            if ((D_800A9478.unk104 & 0x10000) && D_800A9478.unk114 >= 5) {
                D_80104CFC = func_8010AD10_ovl3(((u32)func_8010BDF0_ovl3(D_800BD930.unk18) >> 8) & 3);
            } else {
                D_80104CFC = func_8010AD10_ovl3(D_800BD930.unk18);
            }
            if (D_80104CFC != 0) {
                D_80104CFC--;
            }
            break;
        case 3:
        case 13:
            D_80104CFC = 5;
            break;
        default:
            D_80104CFC = 0;
            break;
        }
        break;
    case 0x1C:
    case 0x2A:
        D_80104CFC = 5;
        break;
    case 0x1E:
        if (D_801582A8 == 0x5116 || D_801582A8 == 0x5117) {
            D_80104CFC = func_8010F170_ovl3();
        }
        break;
    case 0xB:
        if (D_801590DC[10].unk62 == 0x800) {
            D_80104CFC = func_8010F170_ovl3();
        }
        break;
    default:
        D_80104CFC = 0;
        break;
    }
}
