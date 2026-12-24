#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3, D_8015832C_ovl3 and D_8015B9E0_ovl3 (they lie
 * where overlay 2 has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_8015832C D_8015832C_ovl3
#define D_8015B9E0 D_8015B9E0_ovl3
#endif

#ifdef TARGET_PC
/* PC: the screens, their entries and the entries' definitions are port_decls.h's MenuScreen, MenuEntry and
 * MenuEntryDef; port_decls.h declares D_80158360, and D_80159F72 is +0xA of its screen 23 (docs/port.md, "Names inside
 * other objects"). */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreen Menu;
#define D_80159F72 (D_80158360[23].unkA)
#else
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
#endif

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
#ifdef TARGET_PC /* PC: D_800A9460 is +4 of D_800A945C (pc_rules 3.8; as func_800EA774_ovl1) */
extern s8 D_800A945C[];
#define D_800A9460 D_800A945C[4]
#else
extern s8 D_800A9460; /* D_800A945C + 4 */
#endif
extern Game D_800A9478;
#ifdef TARGET_PC
/* PC: port_decls.h declares D_801064B0[4], one entry for each wrestler on screen; the N64's names of entries 1 to 3
 * reach them through the array (pc_rules 3.8), and entry 0 is written [0] below. */
#define D_801064B4 D_801064B0[1]
#define D_801064B8 D_801064B0[2]
#define D_801064BC D_801064B0[3]
#else
extern s32 D_801064B0;
extern s32 D_801064B4;
extern s32 D_801064B8;
extern s32 D_801064BC;
#endif
extern u16 D_80106644;
extern s32 D_801581F0;
#ifndef TARGET_PC /* on PC, the back stack D_80158218 and D_80158360 (above) */
extern u8 D_80158219[];
#endif
extern s16 D_8015832C;
#ifdef TARGET_PC
extern u16 D_80158218[];
#else
extern Menu D_80158360[];
extern u16 D_80159F72;
#endif
extern s32 D_8015B9E0;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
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
#ifdef TARGET_PC /* PC: entry 0 of the array D_801064B0 by index, as above */
        D_801064B0[0] = D_801064B4 = D_801064B8 = D_801064BC = -1;
#else
        D_801064B0 = D_801064B4 = D_801064B8 = D_801064BC = -1;
#endif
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
#ifdef TARGET_PC
            /* PC: the N64 reads the byte at +1 of the back stack's 16-bit entry D_8015832C (D_80158219 + 2n): its low
             * byte, the screen (func_8010B5D4_ovl3 pushes screen | entry << 8). */
            if ((u8)D_80158218[D_8015832C] == 7) {
#else
            if (D_80158219[D_8015832C * 2] == 7) {
#endif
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
