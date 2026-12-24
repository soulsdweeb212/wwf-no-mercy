#include "common.h"

typedef struct {
    u8 pad0[8];
    s32 unk8;
} S800A10E4;

typedef struct {
    u8 pad0[4];
    s8 unk4;
    s8 unk5;
} S800A945C;

typedef struct {
    u8 pad0[0x24BD];
    s8 unk24BD;
} S800A1974;

typedef struct {
    u8 pad0[0x4C];
    s8 unk4C;
} Part;

extern s16 D_800457A4;
extern s16 D_800457A6;
extern s32 D_80158344;
extern Part *D_80158FA4;
extern S800A10E4 D_800A10E4;
extern S800A945C D_800A945C;
extern S800A1974 D_800A1974;
extern s16 D_8015832C;
s32 func_801091F0_ovl3(void);
s32 func_80109928_ovl3(s32);
s32 func_8010A19C_ovl3(void);
void func_80110FD0_ovl3(s32, s32);
void func_8012D2EC_ovl3(s32);
s32 func_80130D54_ovl3(void);
s32 func_80138360_ovl3(void);
s32 func_8013977C_ovl3(s32);
s32 func_80139A44_ovl3(s32);
s32 func_800EEE28_ovl1(void);

/* func_8010A2E8_ovl3 - name: firstScreenAfterReturn()
 *
 * The screen to show when the menus come back (inferred: after a match): after D_800457A6 0xB the pair pick's
 * (func_8010A19C_ovl3); otherwise by game mode: 3 the next of a run of matches (func_80130D54_ovl3, skipping entries
 * that func_80109928_ovl3 refuses), 2 func_80139A44_ovl3's, 8 overlay 1's next step of the run (func_800EEE28_ovl1;
 * on 0x1A also func_80110FD0_ovl3), 7 func_8013977C_ovl3's (unless on screen 0x18), else D_800A945C + 4 as
 * func_8010A19C_ovl3 does. Empties the back stack.
 *
 * Terms:
 *   game mode   func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   back stack  D_80158218, up to 0x40 halfwords (a screen in the low byte, its chosen entry in the high byte),
 *               D_8015832C the number on it; func_8010B5D4_ovl3 pushes, func_8010B66C_ovl3 pops.
 *   screen      one of the menus' 0x2B screens, each with a 0x138-byte menu record in D_80158360; D_800457A4 is the one
 *               shown.
 *   entry       one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0
 *               hides it), +0x60 what it shows.
 */
s32 func_8010A2E8_ovl3(void) {
    s32 r;

    if (D_800457A6 == 0xB) {
        r = func_8010A19C_ovl3();
    } else {
        switch (func_801091F0_ovl3()) {
        case 3:
            D_80158344 = func_80138360_ovl3();
            r = func_80130D54_ovl3();
            while (func_80109928_ovl3(D_80158FA4->unk4C) != 0) {
            }
            break;
        case 2:
            r = func_80139A44_ovl3(func_80138360_ovl3());
            break;
        case 8:
            r = func_800EEE28_ovl1();
            if (r == 0x1A) {
                func_80110FD0_ovl3(0x1A, 0);
            }
            break;
        case 7:
            if (D_800457A4 != 0x18) {
                if (D_800A10E4.unk8 != 0) {
                    r = func_8013977C_ovl3(1);
                } else {
                    r = func_8013977C_ovl3(0);
                }
                break;
            }
            /* fallthrough */
        default: {
            S800A945C *q = &D_800A945C;

            func_8012D2EC_ovl3(q->unk4);
            r = q->unk4;
            D_800A1974.unk24BD = -r;
            q->unk5 = q->unk4 - 2;
            break;
        }
        }
    }
    D_8015832C = 0;
    return r;
}
