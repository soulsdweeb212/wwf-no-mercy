#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3, D_8015832C_ovl3 and D_8015B9E0_ovl3 (they lie
 * where overlay 2 has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_8015832C D_8015832C_ovl3
#define D_8015B9E0 D_8015B9E0_ovl3
/* PC: the menus' screens, their entries and the entries' definitions are port_decls.h's MenuScreen, MenuEntry and
 * MenuEntryDef, whose fields have the names of this file's views. */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0xA];
    u8 unkE;
} ItemDef;

typedef struct {
    u8 pad0[0x40];
    f32 unk40;
    f32 unk44;
    s16 unk48;
    u16 unk4A;
    u8 pad4C[0xA];
    u8 unk56;
    u8 pad57[9];
    u16 unk60;
    u16 unk62;
    ItemDef *unk64;
    u8 pad68[0x20];
} Part;

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC;
    s16 unkE;
    s32 unk10;
    Part *unk14;
    u8 pad18[0x120];
} Menu;
#endif

typedef struct {
    u16 unk0;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u16 unk6;
} Item;

typedef struct {
    Item unk0[6];
    u16 unk30;
    u16 unk32;
} Src;

typedef struct {
    u8 pad0[0x68];
    Src unk68[7];
} S800A3E48;

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
} Game;

typedef struct {
    u8 unk0;
    u8 pad1[0x17];
    s32 unk18;
} Rec;

typedef struct {
    u8 pad0[0x244C];
    Rec unk244C[4];
} S800A1974;

typedef struct {
    u8 pad0[0x18];
    u8 unk18[1];
} S800A98C8;

typedef struct {
    u8 pad0[0x70];
    s32 unk70[4];
} S800A5FB8;

typedef struct {
    u8 pad0[4];
    s16 unk4[4];
} S8009ED0C;

#ifdef TARGET_PC
/* PC: D_801590C8, D_801590DC, D_8015A6B8 and D_8015B1B0 are no variables of their own: screen 11 of D_80158360 and its
 * +0x14, and screens 29 and 38. Nor is D_800AA084: it is the s32 at +0x34 of D_800AA050. The rows at D_800A1974 +
 * 0x244C are the variable D_800A3DC0 (port_decls.h's EntrantRow[4]). */
#define D_801590C8 (D_80158360[11])
#define D_801590DC (D_80158360[11].unk14)
#define D_8015A6B8 (D_80158360[29])
#define D_8015B1B0 (D_80158360[38])
extern S800A3E48 D_800A3E48;
extern s32 D_800AA050[];
#define D_800AA084 (D_800AA050[0x34 / 4])
extern Game D_800A9478;
extern s32 D_8008FA60; /* D_8008F99C + 0xC4 */
extern EntrantRow D_800A3DC0[4];
#else
extern Menu D_801590C8;
extern Part *D_801590DC;
extern Menu D_8015A6B8;
extern Menu D_8015B1B0;
extern S800A3E48 D_800A3E48;
extern s32 D_800AA084; /* D_800AA050 + 0x34 */
extern Game D_800A9478;
extern s32 D_8008FA60; /* D_8008F99C + 0xC4 */
extern S800A1974 D_800A1974;
#endif
extern S800A98C8 D_800A98C8;
extern S800A5FB8 D_800A5FB8;
extern S8009ED0C D_8009ED0C;
extern u16 D_800BD4D0[];
extern u8 D_800A9358[];
extern s32 D_800A4038[];
extern s32 D_800A8958[];
extern s32 D_80158208;
extern s32 D_8015B9E0;
extern s16 D_8015832C;
extern Item D_8015B9E8;
extern u8 D_80105E18[];

void bzero(void *, s32);
s32 func_8012E270_ovl3(void);
s32 func_8013C91C_ovl3(s32);
void func_800E91A0_ovl1(s32, s32);
s32 func_8013B478_ovl3(s32, s32);
void func_8012D2A0_ovl3(Part *, s32, s32, s32);
void func_800E37D4_ovl1(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 (group 1's section: it returns an s8) */
s32 func_801091F0_ovl3(void);
#endif
Item *func_800E35A8_ovl1(Src *, s32);
s32 func_8000AE78(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD740_ovl1 and func_80007F94 */
char *func_800DD740_ovl1(s32);
void func_80007F94(void *, char *);
#endif
s32 func_8014194C_ovl3(s32);
void func_8010791C_ovl3(Part *, s32);
void func_8013B584_ovl3(s32);

/* func_8013BABC_ovl3 - name: runWrestlerSlotMenu(choice)
 *
 * Acts on a choice in the menu of wrestler slots (D_801590C8, its entries at D_801590DC; inferred) and returns the
 * next menu state (0xB when it stays): 0x62D and 0x62F leave through func_8012E270_ovl3 or func_8013C91C_ovl3, 0x633
 * opens screen 0x409 (func_800E91A0_ovl1), 0xD draws the slots with the chosen one marked, 0xB/0x62E/0x642 go back,
 * 0xC copies the picked wrestler's name into D_80105E18 (func_80007F94 from the character's picture text,
 * func_800DD740_ovl1) or opens the text entry 0x5116, 0xE closes; any other value is a slot to mark.
 *
 * Terms:
 *   screen  one of the menus' 0x2B screens, each with a 0x138-byte menu record in D_80158360; D_800457A4 is the one
 *           shown.
 *   menu    one of overlay 3's 0x138-byte menu records (in D_80158360 and on, one for each screen): +0x4 the entry the
 *           cursor is on, +0x14 the address of its entries.
 *   entry   one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0 hides
 *           it), +0x60 what it shows.
 *
 * Worth knowing:
 *   - D_8015B9E0 gets the sound to play (0x402 most often; inferred).
 */
s32 func_8013BABC_ovl3(s32 arg0) {
    Part *p = D_801590DC;
    s32 ret = 0xB;
    Menu *m = &D_801590C8;
    s32 i;

    switch (arg0) {
    case 0x62D:
        D_80158208 = D_800AA084 = -1;
        ret = func_8012E270_ovl3();
        D_8015B9E0 = 0x402;
        break;
    case 0x62F:
        ret = func_8013C91C_ovl3(0);
        D_8015B9E0 = 0x402;
        break;
    case 0x633:
        func_800E91A0_ovl1(0x409, 0);
        break;
    case 0xD:
        for (i = 0; i < 8; i++, p++) {
            if (i == m->unk4) {
                p->unk60 &= 0xFF7F;
                p->unk4A &= 0xFFF7;
            } else if (p->unk60 != 0xFFFF) {
                if (func_8013B478_ovl3(p->unk60 & 0xFF, 0) != 0) {
                    p->unk4A |= 4;
                }
                p->unk4A &= 0xFFF5;
            }
            func_8012D2A0_ovl3(p, 3, 0x50, 0xA0);
        }
        p->unk60 = 0x62D;
        p++;
        p->unk60 = 0x62F;
        p++;
        func_8012D2A0_ovl3(p, 0, 0x30, 0xC0);
        p->unk44 = m->unk14[p->unk62].unk64->unk2;
        D_801590C8.unk4 = p->unk62;
        p->unk62 = 0;
        break;
    case 0xB:
    case 0x62E:
    case 0x642:
        if (m->unk14[10].unk62 == 0x800) {
            func_800E37D4_ovl1();
            m->unk14[10].unk62 = 0;
            D_8015A6B8.unkA = 0;
            D_8015B1B0.unk14[12].unk4A |= 2;
            switch (func_801091F0_ovl3()) {
            case 3:
            case 0xD:
                ret = 2;
                break;
            default:
                ret = 0x464;
                break;
            }
        } else {
            ret = func_8012E270_ovl3();
            if (D_8015832C > 0) {
                D_8015832C--;
            }
        }
        D_8015B9E0 = 0x402;
        break;
    case 0xC:
        func_800E35A8_ovl1(&D_800A3E48.unk68[D_800AA084], D_800A3E48.unk68[D_800AA084].unk30);
        D_80158208 = D_800A3E48.unk68[D_800AA084].unk30 + 1;
        bzero(&D_8015B9E8, 8);
        if (D_800A9478.unk104 & 0x200) {
#ifdef TARGET_PC
            /* PC: the entrants' rows D_800A3DC0, as above. */
            D_8015B9E8.unk2 = func_8000AE78(D_800BD4D0[D_800A3DC0[D_8008FA60].unk18]);
            D_8015B9E8.unk4 = D_800A9358[D_800A3DC0[D_8008FA60].unk18];
            D_8015B9E8.unk3 = D_8015B9E8.unk5 = 0;
            if (D_800A3DC0[D_8008FA60].unk0 == 0) {
                i = D_800A98C8.unk18[D_800A3DC0[D_8008FA60].unk18];
            } else {
                i = -1;
            }
#else
            D_8015B9E8.unk2 = func_8000AE78(D_800BD4D0[D_800A1974.unk244C[D_8008FA60].unk18]);
            D_8015B9E8.unk4 = D_800A9358[D_800A1974.unk244C[D_8008FA60].unk18];
            D_8015B9E8.unk3 = D_8015B9E8.unk5 = 0;
            if (D_800A1974.unk244C[D_8008FA60].unk0 == 0) {
                i = D_800A98C8.unk18[D_800A1974.unk244C[D_8008FA60].unk18];
            } else {
                i = -1;
            }
#endif
        } else {
            if (D_800A9478.unk104 & 2) {
                D_8015B9E8.unk2 = func_8000AE78(D_800A4038[D_8008FA60]);
                D_8015B9E8.unk3 = func_8000AE78(D_800A4038[D_8008FA60 + 1]);
                D_8015B9E8.unk4 = D_800A8958[D_8008FA60];
                D_8015B9E8.unk5 = D_800A8958[D_8008FA60 + 1];
            } else {
                D_8015B9E8.unk2 = func_8000AE78(D_800A4038[D_8008FA60]);
                D_8015B9E8.unk4 = D_800A8958[D_8008FA60];
                D_8015B9E8.unk3 = D_8015B9E8.unk5 = 0;
            }
            if (D_800A5FB8.unk70[D_8008FA60] == 0) {
                i = D_8009ED0C.unk4[D_8008FA60];
            } else {
                i = -1;
            }
        }
        bzero(D_80105E18, 0xD);
        if (i >= 0) {
            func_80007F94(D_80105E18, func_800DD740_ovl1(i + 0xF12D));
        } else {
            ret = func_8014194C_ovl3(0x5116);
        }
        break;
    case 0xE:
        func_800E37D4_ovl1();
        if (D_8015832C > 0) {
            D_8015832C--;
        }
        if (D_8015832C > 0) {
            D_8015832C--;
        }
        ret = 0x200;
        break;
    case 0x7F:
        break;
    default:
        D_800AA084 = arg0;
        for (i = 0; i < 8; i++, p++) {
            if (i == m->unk4) {
                p->unk4A |= 8;
                p->unk60 |= 0x80;
                func_8010791C_ovl3(p, -1);
            } else {
                p->unk4A |= 0xA;
                func_8010791C_ovl3(p, 0);
            }
            func_8012D2A0_ovl3(p, 0, 0x10, 0xE0);
            p->unk44 = -32.0f;
        }
        func_8013B584_ovl3(1);
        p = &m->unk14[10];
        p->unk60 = arg0 | 0x7900;
        p->unk62 = m->unk4;
        p->unk56 = 0xFF;
        p->unk4A &= 0xFFF0;
        func_8012D2A0_ovl3(p, 3, 0x50, 0xA0);
        p->unk44 = m->unk14[m->unk4].unk64->unk2;
        D_801590C8.unk4 = 8;
        break;
    }
    return ret;
}
