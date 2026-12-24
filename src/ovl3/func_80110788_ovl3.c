#include "common.h"

typedef struct {
    u8 pad0[0x60];
    u16 unk60;
    u8 pad62[0x26];
} Part;

typedef struct {
    s32 unk0;
    s16 unk4;
    u8 pad6[0xE];
    Part *unk14;
} Menu;

typedef struct {
    u8 pad0[0x100];
    s8 unk100;
    u8 pad101[3];
    s32 unk104;
} Game;

typedef struct {
    u8 pad0[0x1290];
    s8 unk1290;
} S800A4480;

typedef struct {
    u8 pad0[0x70];
    u8 unk70[0xC];
} S800A9FD4;

typedef struct {
    u8 pad0[0xF];
    u8 unkF[0x13];
} Team;

typedef struct {
    u8 pad0[0xD8];
    Team unkD8[15];
} S800BD4D0;

extern s16 D_800457A4;
extern s8 D_80158154[6];
extern s8 D_80158155;
extern s8 D_80158156;
extern s8 D_80158157;
extern s8 D_80158168;
extern u16 D_801595B2;
extern u8 D_800A946F;
extern Game D_800A9478;
extern S800A4480 D_800A4480;
extern S800A9FD4 D_800A9FD4;
extern S800BD4D0 D_800BD4D0;
extern s16 D_8015B7C8;
extern s32 D_8015B9E0;

void func_80109264_ovl3(void);
void func_8012D918_ovl3(void);
s32 func_801091F0_ovl3(void);
void func_8010D874_ovl3(s32);
s32 func_801370A4_ovl3(void);
void func_8013B5F8_ovl3(s32);
s32 func_8012E934_ovl3(void);
s32 func_8012E9F0_ovl3(void);
s32 func_8012DF98_ovl3(void);
void func_8012E2D0_ovl3(s32);
void func_80134140_ovl3(s32);
void func_80135EE8_ovl3(void);
s32 func_8013B988_ovl3(s32);

/* func_80110788_ovl3 - name: nextScreenOfStep(menu, forward)
 *
 * Works out the screen that follows the current one (D_800457A4) when the player steps forward (forward == 1, the R
 * trigger) or back (the L trigger) from menu's selected entry, and does what leaving the screen needs: for screens 7,
 * 9, 6, 5, 0x15 and 0xC it stores the choice (D_80158154 to D_80158157, D_800A946F, the rule flags at +0x104 of
 * D_800A9478) and asks overlay 3's functions of the game mode which screen comes next. Returns that screen; when it
 * differs from the current one it sets D_8015B7C8 to 1 and D_8015B9E0 to 0x407.
 *
 * Terms:
 *   game mode   func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   rule flags  the s32 at D_800A9478 + 0x104; bit 1 (2) is read as two slots a side, a team match (inferred).
 *   screen      one of the menus' 0x2B screens, each with a 0x138-byte menu record in D_80158360; D_800457A4 is the one
 *               shown.
 *   entry       one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0
 *               hides it), +0x60 what it shows.
 *
 * Worth knowing:
 *   - Screen 0x15 copies 12 bytes from D_800A9FD4 +0x70 into a team record of D_800BD4D0 (bcopy) in game mode 2
 *     (inferred: a team's chosen members).
 *   - D_8015B9E0 = 0x407: a request that func_80111158_ovl3 passes to func_800173C0 at the frame's end (inferred: a
 *     sound).
 */
s32 func_80110788_ovl3(Menu *menu, s32 arg1) {
    Part *part = &menu->unk14[menu->unk4];
    s32 r = D_800457A4;

    switch (D_800457A4) {
    case 7:
        func_80109264_ovl3();
        func_8012D918_ovl3();
        if (func_801091F0_ovl3() != 2) {
            if (D_80158154[0] != menu->unk4) {
                func_8010D874_ovl3(2);
            }
            D_80158154[0] = menu->unk4;
        }
        switch (func_801091F0_ovl3()) {
        case 2:
            if (D_80158154[0] != menu->unk4) {
                func_8010D874_ovl3(4);
            }
            D_80158154[0] = menu->unk4;
            if (arg1 == 1) {
                r = 0x15;
                break;
            }
            if (func_801370A4_ovl3() == 0) {
                r = 0x15;
            } else {
                func_8013B5F8_ovl3(0x15);
                r = 0xC;
            }
            break;
        case 1:
            D_800A9478.unk100 = 1;
            if (part->unk60 == 0x8522) {
                D_800A9478.unk104 = 0x20200;
                func_8012E934_ovl3();
            } else if (part->unk60 == 0x8524) {
                D_800A9478.unk104 = 0x10200;
                func_8012E934_ovl3();
            } else if (part->unk60 == 0x8523) {
                D_800A9478.unk104 = 0x40200;
                func_8012E934_ovl3();
            }
            if (arg1 == 1) {
                r = 9;
            } else if (func_801370A4_ovl3() == 0) {
                r = 0x15;
            } else {
                func_8013B5F8_ovl3(0x15);
                r = 0xC;
            }
            break;
        default:
            if (arg1 == 1) {
                if (func_801091F0_ovl3() == 3) {
                    r = func_8012E934_ovl3();
                } else {
                    r = func_8012DF98_ovl3();
                }
            } else if (func_801370A4_ovl3() == 0) {
                r = 0x15;
            } else {
                func_8013B5F8_ovl3(0x15);
                r = 0xC;
            }
            break;
        }
        break;
    case 9:
        if (func_801091F0_ovl3() != 2) {
            func_8012E9F0_ovl3();
            if (func_801091F0_ovl3() == 3) {
                r = (arg1 == 1) ? 5 : 7;
            } else if (arg1 == 1) {
                r = func_8012DF98_ovl3();
            } else {
                r = 7;
            }
        }
        break;
    case 6:
        func_8012E2D0_ovl3(part->unk60);
        D_80158155 = menu->unk4;
        if (arg1 == 1) {
            r = 5;
        } else if (func_801091F0_ovl3() == 1) {
            func_8012E934_ovl3();
            r = 9;
        } else {
            r = 7;
        }
        break;
    case 5:
        switch (func_801091F0_ovl3()) {
        case 2:
            break;
        case 7:
            D_800A946F = part->unk60 & 0xF;
            r = 0x15;
            D_80158156 = part->unk60 & 0xF;
            break;
        default:
            D_800A946F = part->unk60 & 0xF;
            if (arg1 == 1) {
                r = 0x15;
            } else if (func_801091F0_ovl3() == 3) {
                func_8012E934_ovl3();
                r = 9;
            } else {
                r = func_8012DF98_ovl3();
            }
            D_80158156 = part->unk60 & 0xF;
            break;
        }
        break;
    case 0x15:
        if (D_80158168 != 0 || func_801091F0_ovl3() == 7) {
            func_80134140_ovl3(0);
            func_80135EE8_ovl3();
            switch (func_801091F0_ovl3()) {
            case 2:
                D_80158157 = 1;
                if (D_801595B2 == 1) {
                    if (arg1 == 1) {
                        bcopy(D_800A9FD4.unk70, D_800BD4D0.unkD8[D_800A4480.unk1290].unkF, 0xC);
                        if (func_801370A4_ovl3() == 0) {
                            r = 7;
                        } else {
                            func_8013B5F8_ovl3(0x15);
                            r = 0xC;
                        }
                    } else {
                        bcopy(D_800A9FD4.unk70, D_800BD4D0.unkD8[D_800A4480.unk1290].unkF, 0xC);
                        r = 7;
                    }
                }
                break;
            case 7:
                r = 5;
                break;
            default:
                if (arg1 == 1) {
                    if (func_801370A4_ovl3() == 0) {
                        r = 7;
                    } else {
                        func_8013B5F8_ovl3(0x15);
                        r = 0xC;
                    }
                } else {
                    r = 5;
                }
                D_80158157 = 1;
                break;
            }
        }
        break;
    case 0xC:
        func_8013B988_ovl3(part->unk60);
        if (arg1 == 1) {
            r = 7;
        } else {
            r = 0x15;
        }
        break;
    }
    if (r != D_800457A4) {
        D_8015B7C8 = 1;
        D_8015B9E0 = 0x407;
    }
    return r;
}
