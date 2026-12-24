#include "common.h"

typedef struct {
    u8 pad0[0x12];
    s16 unk12;
} ItemDef;

typedef struct {
    u8 pad0[0x4C];
    s8 unk4C;
    u8 pad4D[0x13];
    u16 unk60;
    u16 unk62;
    ItemDef *unk64;
    u8 pad68[0x20];
} Part;

typedef struct {
    s32 unk0;
    s16 unk4;
    u8 pad6[0xE];
    Part *unk14;
    u8 pad18[0x120];
} Menu;

typedef struct {
    u8 pad0[0x116];
    s16 unk116;
} Game;

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
} Work;

extern s16 D_800457A4;
extern Work D_800A10E4;
extern s8 D_800A9460; /* D_800A945C + 4 */
extern Game D_800A9478;
extern s32 D_801064B0;
extern s32 D_801064B4;
extern s32 D_801064B8;
extern s32 D_801064BC;
extern u16 D_80106644;
extern s32 D_801581F0;
extern u8 D_80158219[];
extern s16 D_8015832C;
extern Menu D_80158360[];
extern u16 D_80159F72;
extern s32 D_8015B9E0;

s32 func_801091F0_ovl3(void);
s32 func_8010A19C_ovl3(void);
s32 func_8010A2E8_ovl3(void);
s32 func_8010B05C_ovl3(void);
void func_8010B5D4_ovl3(s32, s32);
s32 func_8010B63C_ovl3(s32);
void func_8012D2EC_ovl3(s32);
s32 func_8012EB48_ovl3(s32);
s32 func_801326E0_ovl3(s32);
s32 func_8013A0A4_ovl3(s32);

/* func_8010D44C_ovl3 - name: pressBack(screen, entry)
 *
 * What pressing B does, screen by screen: 0x200 (go back a screen) on most; on others back to the screen of
 * D_800A945C + 4 (func_8012D2EC_ovl3), a step of the run, or the pair pick (func_8010A19C_ovl3); on some it moves the
 * choice to another entry instead (then sets D_8015B9E0 to 0x401). Returns the screen to show.
 *
 * Terms:
 *   screen  one of the menus' 0x2B screens, each with a 0x138-byte menu record in D_80158360; D_800457A4 is the one
 *           shown.
 */
s32 func_8010D44C_ovl3(Menu *menu, Part *part) {
    s32 r = D_800457A4;
    s32 next = -1;

    switch (D_800457A4) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 42:
        break;
    case 29:
        D_801064B0 = D_801064B4 = D_801064B8 = D_801064BC = -1;
        if (D_800457A4 == 24 && part->unk4C > 0) {
            part->unk4C = 0;
        } else if (func_8010B05C_ovl3() != 0) {
            r = func_8010A19C_ovl3();
        } else {
            r = func_8010A2E8_ovl3();
        }
        break;
    case 7:
        if (func_801091F0_ovl3() == 2) {
            r = 15;
            if (D_8015832C > 0) {
                D_8015832C--;
            }
            break;
        }
    case 5:
    case 9:
        if (func_801091F0_ovl3() == 2) {
            r = 0x200;
        } else {
            func_8012D2EC_ovl3(D_800A9460);
            r = D_800A9460;
        }
        break;
    case 23:
        switch (D_80159F72) {
        case 1:
            func_8010B5D4_ovl3(D_800457A4, menu->unk4);
            r = func_8012EB48_ovl3(2);
            break;
        case 2:
            func_8012D2EC_ovl3(D_800A9460);
            r = D_800A9460;
            break;
        }
        break;
    case 10:
        if (part->unk64->unk12 == 0x44B) {
            if (D_801581F0 < 0) {
                next = 0x14;
                if (D_800A10E4.unk14 == 2) {
                    next = menu->unk14->unk62 ? 0x16 : 0x14;
                }
                D_800A9478.unk116 = -1;
            } else {
                r = func_801326E0_ovl3(-0x44B);
            }
        } else {
            switch (part->unk60) {
            case 0x642:
            case 0x648:
            case 0x649:
                r = func_801326E0_ovl3(-0x44A);
                break;
            default:
                func_8010B5D4_ovl3(D_800457A4, menu->unk4);
                r = func_8012EB48_ovl3(3);
                break;
            case 0x619:
            case 0x61A:
                func_8012D2EC_ovl3(D_800A9460);
                r = D_800A9460;
                break;
            }
        }
        break;
    case 21:
        switch (func_801091F0_ovl3()) {
        case 2:
            r = 15;
            if (D_8015832C > 0) {
                D_8015832C--;
            }
            if (D_80158219[D_8015832C * 2] == 7) {
                if (D_8015832C > 0) {
                    D_8015832C--;
                }
            }
            break;
        case 3:
            if (func_8010B63C_ovl3(0) == 0x12) {
                r = 0x200;
            } else {
                func_8012D2EC_ovl3(D_800A9460);
                r = D_800A9460;
            }
            break;
        case 8:
            break;
        default:
            func_8012D2EC_ovl3(D_800A9460);
            r = D_800A9460;
            break;
        }
        break;
    case 12:
        if (func_801091F0_ovl3() == 2) {
            r = 15;
            if (D_8015832C > 0) {
                D_8015832C--;
            }
            break;
        }
    case 6:
    case 13:
    case 22:
        func_8012D2EC_ovl3(D_800A9460);
        r = D_800A9460;
        break;
    case 15:
        if ((menu->unk4 < 9 && D_80106644 != 0) || ((D_80106644 & 0x200) && menu->unk4 == 10)) {
            next = 9;
        } else if ((D_80106644 & 0x400) && menu->unk4 == 9) {
            next = 10;
        } else if (D_80106644 & 0x100) {
            func_8010B5D4_ovl3(D_800457A4, menu->unk4);
            r = func_8013A0A4_ovl3(0x643);
        } else if (D_8015832C != 0) {
            r = 0x200;
        } else {
            func_8010B5D4_ovl3(D_800457A4, menu->unk4);
            r = func_8012EB48_ovl3(1);
        }
        break;
    default:
        r = 0x200;
        break;
    }
    if (next >= 0) {
        D_8015B9E0 = 0x401;
        D_80158360[D_800457A4].unk4 = next;
    }
    if (r != D_800457A4) {
        D_8015B9E0 = 0x403;
    }
    return r;
}
