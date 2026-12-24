#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3, D_801581C0_ovl3, D_801581E8_ovl3,
 * D_8015832C_ovl3 and D_8015B9E0_ovl3 (they lie where overlay 2 has memory of its own); overlay 3 uses the same names,
 * so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_801581C0 D_801581C0_ovl3
#define D_801581E8 D_801581E8_ovl3
#define D_8015832C D_8015832C_ovl3
#define D_8015B9E0 D_8015B9E0_ovl3
#endif

#ifdef TARGET_PC
/* PC: the screens, their entries and the entries' definitions are port_decls.h's MenuScreen, MenuEntry and
 * MenuEntryDef, and port_decls.h declares D_80158360. */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
typedef struct {
    u8 pad0[0xF];
    u8 unkF;
    u8 pad10[2];
    s16 unk12;
    u16 unk14;
} ItemDef;

typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    s8 unk4C;
    s8 unk4D;
    s8 unk4E;
    u8 pad4F[3];
    s16 unk52;
    u8 pad54[2];
    u8 unk56;
    u8 pad57[9];
    u16 unk60;
    u16 unk62;
    ItemDef *unk64;
    u8 pad68[0xC];
    s16 unk74;
    s16 unk76;
    u8 pad78[0x10];
} Part;

typedef struct {
    void *unk0;
    s16 unk4;
    u8 pad6[4];
    u16 unkA;
    u8 padC[2];
    s16 unkE;
    u8 pad10[2];
    s16 unk12;
    Part *unk14;
    u8 pad18[0x120];
} Menu;
#endif

typedef struct {
    u8 pad0[0x38];
} Row;

typedef struct {
    u8 pad0[0x100];
    s8 unk100;
    u8 pad101[3];
    s32 unk104;
    u16 unk108;
    s16 unk10A;
    s16 unk10C;
    s16 unk10E;
    s16 unk110;
    s16 unk112;
    u8 pad114[0xA];
    s16 unk11E;
    s16 unk120;
    u8 pad122[2];
#ifdef TARGET_PC
    /* PC: port_decls.h's MatchRules.chosenRow: which row, as a number (MATCH_ROW_MAIN, MATCH_ROW_OVL3). */
    s32 unk124;
#else
    Row *unk124;
#endif
} S800A9478;

typedef struct {
    u8 pad0[0x23C];
    s32 unk23C;
} S800A84F0;

#ifdef TARGET_PC /* PC: D_800A9461 is +5 of D_800A945C (pc_rules 3.8); this file's view names it */
typedef struct {
    u8 pad0[5];
    s8 unk5;       /* N64 +0x05: the N64 code names it D_800A9461 */
    u8 pad6[0xA];
    u8 unk10;      /* +0x10 */
} S800A945C;
#define D_800A9461 (D_800A945C.unk5)
#else
typedef struct {
    u8 pad0[0x10];
    u8 unk10;
} S800A945C;
#endif

typedef struct {
    u8 pad0[8];
    s32 unk8;
} S800A10CC;

typedef struct {
    u8 pad0[0x50];
    s32 unk50;
} S800A93C8;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} S800BD930;

typedef struct {
    u8 pad0[0xDA];
    s16 unkDA;
} S800BD4D0;

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    u8 pad18[0x18];
    s32 unk30;
} S800A10E4;

extern s32 D_800457A0;
extern s16 D_800457A4;
extern s16 D_800457A6;
extern u8 D_800457AA;
extern s32 D_8009ED18; /* D_8009ED0C + 0xC */
extern s32 D_80097EC0;
#ifdef TARGET_PC /* PC: D_800A10CC + 8 is the variable D_800A10D4 (as func_800E91A0_ovl1) */
extern s32 D_800A10D4;
#else
extern S800A10CC D_800A10CC;
#endif
extern S800A10E4 D_800A10E4;
extern s8 D_800A3E31; /* D_800A1974 + 0x24BD */
#ifdef TARGET_PC
/* PC: D_800A84F0 + 0x23C and D_800A93C8 + 0x50 are the variables D_800A872C and D_800A9418 (as
 * func_800E91A0_ovl1). */
extern s32 D_800A872C;
extern s32 D_800A9418;
#else
extern S800A84F0 D_800A84F0;
extern S800A93C8 D_800A93C8;
#endif
extern S800A945C D_800A945C;
#ifndef TARGET_PC /* on PC, D_800A9461 is a field of D_800A945C (above) */
extern s8 D_800A9461; /* D_800A945C + 5 */
#endif
extern S800A9478 D_800A9478;
extern Row D_800A9990[];
#ifdef TARGET_PC
/* PC: D_800BD4D0 + 0xDA (0x800BD5AA) is the s16 at +0x2 of the first of the 15 teams of 0x22 bytes at D_800BD5A8, a
 * variable of its own behind D_800BD4D0's 0xD0 bytes; Team is the view of func_801390AC_ovl3, which tests the same
 * field (unk2[0]). */
typedef struct {
    s8 unk0;
    s16 unk2[4];
    u8 unkA[0x14];
    u8 unk1E;
    u8 unk1F;
    u16 unk20;
} Team;
extern Team D_800BD5A8[15];
#else
extern S800BD4D0 D_800BD4D0;
#endif
#ifdef TARGET_PC
/* PC: the s32 at D_800BD930 + 0x18 is the variable D_800BD948 (D_800BD930 is the main program's message queue, which
 * ends there). */
extern s32 D_800BD948;
#else
extern S800BD930 D_800BD930;
#endif
extern s32 D_800F295C;
extern s8 D_800F2970;
extern s32 D_80104CE8;
extern s32 D_801056E0;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80105A18 (an address) */
extern s32 D_80105A18;
#endif
extern s32 D_80106470;
extern s32 D_801064B0[4];
extern s32 D_80106518;
#ifdef TARGET_PC
/* PC: D_8010663E and D_80106640 are no variables of their own: fields of overlay 1's PadRecord D_80106638 (D_8010663E
 * +0x06 and D_80106640 +0x08). */
#define D_8010663E (D_80106638.pressed)
#define D_80106640 (D_80106638.unk8)
#else
extern u16 D_8010663E;
extern u16 D_80106640;
#endif
extern s32 D_80147F20;
extern s32 D_80147F44[3];
extern s32 D_80147F50[3];
extern s32 D_80158150;
extern s8 D_80158168;
extern s32 D_801581AC;
extern s16 D_801581C0;
extern s8 D_801581E8;
extern s16 D_8015832C;
extern s32 D_8015833C;
extern s32 D_80158340;
extern s32 D_80158344;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80158360 */
extern Menu D_80158360[];
#endif
extern s16 D_8015B7C8;
extern s32 D_8015B80C;
extern s32 D_8015B9E0;
extern s32 D_8015B9E4;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000093C, func_800173C0, func_800DD5A4_ovl1, func_800DD614_ovl1 and func_800DF3BC_ovl1 */
void func_8000093C(s32);
void func_80003714(s32);
void func_800173C0(s16);
void func_800DD5A4_ovl1(s32, s32, s32, s32, s32);
void func_800DD614_ovl1(s32, s32, s32, s32, s32);
void func_800DD668_ovl1(s32, s32, s32);
void func_800DF3BC_ovl1(s32, s32);
#else
void func_80003714(s32);
void func_800DD668_ovl1(s32, s32, s32);
#endif
void func_800E2CAC_ovl1(void);
void func_800E83A0_ovl1(s32, s32);
void func_800EA774_ovl1(s32);
void func_800EF258_ovl1(void);
s32 func_800EF478_ovl1(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
void func_801094B8_ovl3(void);
s32 func_8010958C_ovl3(s32);
s32 func_80109928_ovl3(s32);
void func_801099A4_ovl3(void);
s32 func_8010A908_ovl3(s32);
s32 func_8010A960_ovl3(s32, s32, s32);
s32 func_8010A9E8_ovl3(void);
s32 func_8010B254_ovl3(s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8010B428_ovl3 */
void func_8010B428_ovl3(s32, s32, s32, s32); /* the last one only goes on to func_8010B254_ovl3 */
#endif
s32 func_8010B66C_ovl3(Menu *);
s32 func_8010BE34_ovl3(Menu *, s32);
s32 func_8010BF54_ovl3(Menu *, s32);
void func_8010C85C_ovl3(void);
void func_8010F194_ovl3(void);
void func_8010F3FC_ovl3(void);
void func_80110254_ovl3(void);
s32 func_80110504_ovl3(Part *);
s32 func_801106C4_ovl3(s32, s32, s32);
s32 func_80110C20_ovl3(Menu *, Part *);
void func_80110FD0_ovl3(s32, s32);
void func_8011290C_ovl3(void);
s32 func_80118064_ovl3(void);
void func_8012D2A0_ovl3(Part *, s32, s32, s32);
void func_8012D2EC_ovl3(s32);
void func_8012D614_ovl3(void);
void func_8012D720_ovl3(void);
void func_8012DD2C_ovl3(s32, s32);
s32 func_8012E4D0_ovl3(void);
s32 func_801320B0_ovl3(s32);
void func_80132628_ovl3(void);
void func_80132EB4_ovl3(void);
s32 func_80133170_ovl3(void);
s32 func_80133668_ovl3(Part *);
void func_80133CD8_ovl3(void);
void func_80133DF8_ovl3(void);
void func_8013437C_ovl3(void);
s32 func_801343D4_ovl3(void);
void func_80135534_ovl3(s32);
void func_80136CC8_ovl3(s32);
s32 func_80137B34_ovl3(s32);
s32 func_8013A8B0_ovl3(void);
s32 func_8013CC1C_ovl3(void);
s32 func_8013CDC0_ovl3(s32);
s32 func_8013D5A0_ovl3(s32);
void func_8013DA18_ovl3(void);
s32 func_8013DAB4_ovl3(void);
s32 func_8013F450_ovl3(void);
s32 func_8013F584_ovl3(void);
s32 func_8013F8C4_ovl3(void);
s32 func_801404D8_ovl3(void);
s32 func_80140590_ovl3(void);
void func_80140950_ovl3(s32);
s32 func_8014175C_ovl3(void);
void func_8014227C_ovl3(void);
void func_80143390_ovl3(void);
s32 func_80143EA0_ovl3(void);
s32 func_8014434C_ovl3(void);
s32 func_80144E74_ovl3(void);
void func_801463F0_ovl3(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80146610_ovl3 */
void func_80146610_ovl3(s32);
#endif

#define SET4(v) D_801064B0[0] = D_801064B0[1] = D_801064B0[2] = D_801064B0[3] = (v)
#define SETALL(v) D_801056E0 = SET4(v)

/* func_80111158_ovl3 - name: menusInput()
 *
 * The menus' logic for one frame (func_80108C54_ovl3 calls it, before func_80117A84_ovl3 builds the picture). It shows
 * or hides overlay 3's model scenes (func_80146610_ovl3, func_801463F0_ovl3), draws the two counters at the top right
 * (func_800DD668_ovl1 with D_8015832C and D_800BD930 +0x18), runs the menus' common steps (func_8010F194_ovl3,
 * func_8010F3FC_ovl3), and hands the frame to overlay 1's save menu while D_800A84F0 +0x23C is set. Then, for the
 * selected entry of the screen D_800457A4: the screen's own work, the hint and the buttons (func_80110504_ovl3,
 * func_80110C20_ovl3), the entry's value when it changes with left and right, and, when a new screen is chosen, what
 * leaving the old screen and entering the new one needs (large switches by screen, which set the rule flags, the
 * slots of the four wrestlers D_801064B0 and the requests D_8015B9E0).
 *
 * Terms:
 *   rule flags  the s32 at D_800A9478 + 0x104; bit 1 (2) is read as two slots a side, a team match (inferred).
 *   screen      one of the menus' 0x2B screens, each with a 0x138-byte menu record in D_80158360; D_800457A4 is the one
 *               shown.
 *   entry       one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0
 *               hides it), +0x60 what it shows.
 *
 * Worth knowing:
 *   - Its last step passes D_8015B9E0 to func_800173C0 (inferred: a sound to play).
 *   - The names are inferred from the calls; the screens' meanings are not shown here.
 */
void func_80111158_ovl3(void) {
    Menu *m;
    Menu *q;
    Part *p;
    Part *next;
    s32 r;
    s32 c;
    s32 n;

    func_8010C85C_ovl3();
    D_8015833C = 0;
    if (D_800457A4 > 0 && D_800F2970 != 0) {
        if (func_801091F0_ovl3() == 2 && D_801581E8 != 0) {
            func_80146610_ovl3(0);
        } else if (D_800457A4 < 0x19) {
            if (D_800457A4 != 10) {
                func_80146610_ovl3(1);
            } else {
                func_80146610_ovl3(0);
            }
        } else {
            if (D_800457A4 == 0x15) {
                func_80146610_ovl3(1);
            } else {
                func_80146610_ovl3(0);
            }
        }
        func_801463F0_ovl3();
    }
    m = &D_80158360[D_800457A4];
    p = &m->unk14[m->unk4];
    func_800DD668_ovl1(D_8015832C, 0x1A4, 0x28);
#ifdef TARGET_PC /* PC: the s32 at D_800BD930 + 0x18 is the variable D_800BD948 (above) */
    func_800DD668_ovl1(D_800BD948, 0x1B0, 0x28);
#else
    func_800DD668_ovl1(D_800BD930.unk18, 0x1B0, 0x28);
#endif
    func_8010F194_ovl3();
    D_800A9478.unk108++;
    D_801056E0 = -1;
    func_8010F3FC_ovl3();
    if (D_800F295C != 0) {
        D_800F295C -= 0x10;
        if (D_800F295C < 0) {
            D_800F295C = 0;
        }
    }
#ifdef TARGET_PC /* PC: D_800A872C, as above */
    if (D_800A872C != 0) {
#else
    if (D_800A84F0.unk23C != 0) {
#endif
        D_8009ED18++;
#ifdef TARGET_PC /* PC: D_800A872C, as above */
        func_800EA774_ovl1(D_800A872C);
#else
        func_800EA774_ovl1(D_800A84F0.unk23C);
#endif
        return;
    }
    if (D_800457A0 != 0) {
        return;
    }
    switch (D_800457A4) {
    case 0:
        m->unk14[1].unk56 = 0xFF;
        break;
    case 0x1A:
    case 0x1B:
        func_801094B8_ovl3();
        break;
    case 0x1E:
        func_800DF3BC_ovl1(0x39, 0);
        break;
    case 0x19:
    case 0x1D:
        if (m->unkA != 0) {
            func_800EA774_ovl1(0x5E);
        }
        break;
    }
    if (!(p->unk4A & 1) && p->unk56 != 0xFF) {
        return;
    }
    if (m->unkE != 0 || m->unk12 != 0) {
        return;
    }
    D_80106518 = -1;
    r = -1;
    if (D_80158344 != 0) {
        func_80110254_ovl3();
        r = D_800457A4;
    } else {
        if (func_80110504_ovl3(p) == 0) {
            return;
        }
        if ((p->unk4A & 0x90) == 0x10) {
            r = D_800457A4;
        }
    }
    if (r < 0 && p->unk52 == 0 && (p->unk4A & 0xFF00)) {
        c = p->unk4C;
        switch (p->unk64->unkF & 0xF) {
        case 8:
            if (func_80140590_ovl3() < 0) {
                break;
            }
        case 3:
        case 4:
            if (D_80106640 & 0x100) {
                p->unk4C++;
            } else if (D_80106640 & 0x200) {
                p->unk4C--;
            }
            break;
        case 2:
            if (p->unk62 == 0) {
                if (D_80106640 & 0x28) {
                    p->unk4C--;
                } else if (D_80106640 & 0x14) {
                    p->unk4C++;
                }
            }
            break;
        case 6:
            if (D_80106640 & 0x200) {
                p->unk4C--;
                if (p->unk4C < 0) {
                    p->unk4C = (p->unk4A >> 8) & 0xF;
                }
            } else if (D_80106640 & 0x100) {
                p->unk4C++;
                if (p->unk4C > ((p->unk4A >> 8) & 0xFU)) {
                    p->unk4C = 0;
                }
            }
            break;
        case 0x17:
            p->unk74 = func_801106C4_ovl3(p->unk74, p->unk60, p->unk62);
            break;
        case 5:
            if (p->unk74 == 0) {
                if (D_80106640 & 0x400) {
                    p->unk4C--;
                } else if (D_80106640 & 0x800) {
                    p->unk4C++;
                }
            }
            break;
        }
        if (c != p->unk4C) {
            s32 value = p->unk4C;

            if ((p->unk4A & 0xFF00) != 0xF000) {
                s32 max = (p->unk4A >> 8) & 0xF;

                if (max < value) {
                    p->unk4E = (p->unk4A >> 12) & 0xF;
                } else if (value < ((p->unk4A >> 12) & 0xF)) {
                    p->unk4E = max;
                } else {
                    p->unk4E = p->unk4C;
                }
            } else {
                p->unk4E = p->unk4C;
            }
            D_8015B9E0 = 0x404;
            r = D_800457A4;
        }
    }
    if (r < 0) {
        switch (D_800457A4) {
        case 2:
        case 3:
        case 4:
            if (D_80106640 & 0x220) {
                for (c = 2; c < 5; c++) {
                    if (c == D_800457A4) {
                        r = D_80147F50[c - 2];
                        D_800A3E31 = 1;
                        D_8015B9E0 = 0x40A;
                        D_80158360[r].unk4 = 0;
                        D_800A9461 = r + 1;
                    }
                }
            } else if (D_80106640 & 0x110) {
                for (c = 2; c < 5; c++) {
                    if (c == D_800457A4) {
                        r = D_80147F44[c - 2];
                        D_800A3E31 = 1;
                        D_8015B9E0 = 0x40A;
                        D_80158360[r].unk4 = 0;
                        D_800A9461 = r - 2;
                    }
                }
            }
            break;
        case 0x12:
            r = func_8013F584_ovl3();
            break;
        case 0x15:
            r = func_8013F450_ovl3();
            break;
        case 0:
            if (D_80158150 >= 0) {
                D_80158150++;
                func_800DD5A4_ovl1(0xF, 0xF0, 0xC8, 0, 0xC01);
                if (D_80158150 >= 0x384) {
                    if (!(D_800457AA & 1)) {
                        D_800457AA = func_800EF478_ovl1(D_800457AA);
#ifdef TARGET_PC /* PC: D_800A10D4, as above */
                        D_800A10D4 = -6;
#else
                        D_800A10CC.unk8 = -6;
#endif
                    } else {
#ifdef TARGET_PC /* PC: D_800A10D4, as above */
                        D_800A10D4 = -10;
#else
                        D_800A10CC.unk8 = -10;
#endif
                    }
#ifdef TARGET_PC /* PC: D_800A872C, as above */
                    D_800A872C = 0x6B;
#else
                    D_800A84F0.unk23C = 0x6B;
#endif
                    D_800457A6 = 0;
                    D_80158150 = -1;
                    D_800457AA++;
                    return;
                }
            }
            break;
        case 0x18:
            p->unk4C--;
            if (p->unk4C > 0) {
                D_8015B9E0 = 0x41F;
            } else {
                p->unk4C = 0;
            }
            break;
        case 0x28:
            D_8009ED18 = 0;
#ifdef TARGET_PC /* PC: D_800A872C, as above */
            D_800A872C = m->unkA;
#else
            D_800A84F0.unk23C = m->unkA;
#endif
            return;
        case 6:
            func_8012DD2C_ovl3(6, 0);
            break;
        case 8:
            if (m->unk4 < 4) {
                r = func_8012E4D0_ovl3();
            }
            break;
        case 0x1A:
        case 0x1B:
            if (m->unk4 == 9 && (p->unk60 & 0x80)) {
                r = func_80137B34_ovl3(D_800457A4);
                break;
            }
            if (D_8015B80C == 2) {
                func_800DD5A4_ovl1(0xF35E, 0x152, 0x78, 0x30, 0xC00);
            }
            if (m->unk4 >= 10 && m->unk4 <= 11) {
                n = m->unk4 == 10 ? -1 : 1;
                D_80147F20 = 1;
                r = func_8010958C_ovl3(n);
#ifdef TARGET_PC
                /* PC: the chosen row is kept as a number: row n of D_800A9990 is MATCH_ROW_MAIN + n (port_decls.h). */
                D_800A9478.unk124 = MATCH_ROW_MAIN + D_800A9478.unk10E;
#else
                D_800A9478.unk124 = &D_800A9990[D_800A9478.unk10E];
#endif
                p = &m->unk14[m->unk4];
                D_8015B7C8 = 1;
                D_8015B9E0 = 0x407;
                D_801064B0[0] = -1;
                D_801064B0[1] = -1;
            } else if (!(D_8015B80C & 0x80) && (D_8010663E & 3)) {
                s16 *f = &D_800A9478.unk110;

                c = *f;
                if (D_8010663E & 1) {
                    *f = func_8010A960_ovl3(p->unk62, c, 1);
                } else {
                    *f = func_8010A960_ovl3(p->unk62, c, -1);
                }
                if (c != D_800A9478.unk110) {
                    D_801581AC = 0;
                    D_8015B9E0 = 0x401;
                }
                r = D_800457A4;
            } else if (D_8010663E & 8) {
                if (func_801091F0_ovl3() != 0xC) {
                    r = func_8010A9E8_ovl3();
                    D_8015B9E0 = 0x40A;
                    D_801064B0[D_80104CE8] = -1;
                }
            } else if (D_80106640 & 0x20) {
                r = D_800457A4;
                m->unk4 = 10;
            } else if (D_80106640 & 0x10) {
                r = D_800457A4;
                m->unk4 = 11;
            }
            break;
        case 0xA:
            if (D_800A9478.unk11E == 0 && D_800A9478.unk120 == 0) {
                r = func_801320B0_ovl3(D_80106640);
            } else {
                r = D_800457A4;
            }
            break;
        case 0xF:
            r = func_8013A8B0_ovl3();
            break;
        case 0x1F:
            if (m->unk14[7].unk62 == 0) {
                if (D_80106640 & 0x22) {
                    func_80140950_ovl3(-1);
                    r = D_800457A4;
                } else if (D_80106640 & 0x11) {
                    func_80140950_ovl3(1);
                    r = D_800457A4;
                }
            }
            break;
        case 0x20:
            if ((p->unk64->unk12 == 0x424 && p->unk62 != 0) || m->unk14[8].unk62 != 0) {
                r = func_8014175C_ovl3();
            }
            break;
        case 0x22:
            func_800E83A0_ovl1(-1, -1);
            r = func_80143EA0_ovl3();
            break;
        case 0x23:
            if (m->unk4 < 0x12 || m->unk4 > 0x14) {
                r = func_8014434C_ovl3();
            }
            break;
        case 0x24:
            func_800E83A0_ovl1(-1, -1);
            r = func_80144E74_ovl3();
            break;
        case 0x13:
            if (m->unkA != 0) {
                r = func_80133170_ovl3();
            } else if (p->unk64->unk12 == 0x424 && p->unk62 != 0) {
                if (func_80133668_ovl3(p) != 0) {
                    r = D_800457A4;
                }
            }
            break;
        case 0x11:
            if (p->unk64->unk12 == 0x424 && p->unk62 != 0) {
                if (func_80133668_ovl3(p) != 0) {
                    r = D_800457A4;
                }
            }
            break;
        case 0x19:
            if (m->unkA == 0) {
                if (D_80097EC0 & 0x8000000) {
#ifdef TARGET_PC /* PC: D_800A872C, as above */
                    D_800A872C = 0x69;
#else
                    D_800A84F0.unk23C = 0x69;
#endif
                } else {
#ifdef TARGET_PC /* PC: D_800A872C, as above */
                    D_800A872C = 0x5D;
#else
                    D_800A84F0.unk23C = 0x5D;
#endif
                }
                r = 0x19;
#ifdef TARGET_PC /* PC: D_800A9418, as above */
                D_800A9418 = 0;
#else
                D_800A93C8.unk50 = 0;
#endif
                m->unkA = 1;
            } else {
                if (func_80118064_ovl3() != 0) {
                    r = 0x19;
                } else if (m->unk4 != 0) {
                    func_8012DD2C_ovl3(0x19, 0);
                }
                if (D_800A9478.unk100 == 8) {
                    func_800EF258_ovl1();
                }
            }
            break;
        case 0x1D:
            if (m->unkA == 0) {
                r = 0x1D;
#ifdef TARGET_PC /* PC: D_800A872C, as above */
                D_800A872C = 0x5D;
                D_800A9418 = -2;
#else
                D_800A84F0.unk23C = 0x5D;
                D_800A93C8.unk50 = -2;
#endif
                m->unkA = 1;
            }
            break;
        case 0x1C:
            if (m->unk4 == 5) {
                r = func_801404D8_ovl3();
            }
            break;
        case 0x14:
            r = func_801343D4_ovl3();
            break;
        case 0x1E:
            r = func_8013F8C4_ovl3();
            break;
        case 0xD:
            func_800DF3BC_ovl1(0x4D, 0);
            func_800DF3BC_ovl1(0x4C, 0);
            func_800DF3BC_ovl1(0x4593, 0);
            if (m->unkA & 2) {
                c = m->unk14[8].unk60 & 0xFF;
                n = 8;
                if (m->unkA & 1) {
                    n = 4;
                }
                if (D_80106640 & 0x800) {
                    c--;
                    r = 0xD;
                } else if (D_80106640 & 0x400) {
                    c++;
                    r = 0xD;
                } else if (D_80106640 & 8) {
                    c -= n;
                    r = 0xD;
                } else if (D_80106640 & 4) {
                    c += n;
                    r = 0xD;
                }
                if (c <= m->unk14[8].unk74) {
                    c = m->unk14[8].unk74;
                } else if (c >= m->unk14[8].unk76) {
                    c = m->unk14[8].unk76;
                }
                if (c != (m->unk14[8].unk60 & 0xFF)) {
                    m->unk14[8].unk60 &= 0xFF00;
                    m->unk14[8].unk60 |= c;
                    D_8015B9E0 = 0x404;
                }
            } else {
                r = func_8013CC1C_ovl3();
                if (m->unk4 >= 6 && m->unk4 <= 7) {
                    if (r < 0) {
                        r = func_8013D5A0_ovl3(D_80106640);
                        c = m->unk14[8].unk74;
                        if (c & ~1) {
                            func_800DD614_ovl1(c | 0x7900, 0, 0x29, 0, 1);
                        }
                    } else {
                        func_8013CDC0_ovl3(7);
                        r = 0xD;
                    }
                }
            }
            break;
        case 0xE:
            r = func_8013DAB4_ovl3();
            break;
        }
    }
    if (r < 0) {
        r = func_80110C20_ovl3(m, p);
        if (r >= 0 && r != D_800457A4 && D_8015B7C8 != 0) {
            switch (r) {
            case 0x19 ... 0x1B: /* a range: as three cases the compiler makes a jump table */
                if (r == 0x19) {
                    func_80135534_ovl3(1);
                } else {
                    if (D_800457A4 >= 0x1A && D_800457A4 <= 0x1B) {
                        break;
                    }
                    func_80110FD0_ovl3(r, 1);
                }
            case 8:
            case 0x17:
                D_801581C0 = r;
#ifdef TARGET_PC /* PC: D_800A872C, as above */
                D_800A872C = 0x71;
#else
                D_800A84F0.unk23C = 0x71;
#endif
                func_800173C0(0x402);
                return;
            }
        }
        if (r < 0) {
            switch (D_800457A4) {
            case 0x1A:
            case 0x1B:
                c = func_8010BF54_ovl3(m, D_80106640);
                break;
            default:
                c = func_8010BE34_ovl3(m, D_80106640);
                break;
            }
            if (m->unk4 != c) {
                switch (D_800457A4) {
                case 0x1A:
                case 0x1B:
                    func_800173C0(0x406);
                    break;
                case 0x15:
                    if (D_80158168 == 0) {
                        break;
                    }
                default:
                    func_800173C0(0x401);
                    break;
                }
                m->unk4 = c;
                next = &m->unk14[c];
                if (!(next->unk64->unk14 & 0x700)) {
                    if (next->unk64->unk12 != 0x424 || next->unk62 == 0) {
                        func_8012D2A0_ovl3(next, 6, 0x90, 0x60);
                    }
                }
            }
        }
    }
    if (r == 0x200) {
        if (D_8015832C > 0) {
            r = func_8010B66C_ovl3(m);
            switch (D_800457A4) {
            case 8:
                if (m->unkA == 0) {
                    break;
                }
            case 0x19:
                if (r == 0x19) {
                    break;
                }
                D_801581C0 = r;
#ifdef TARGET_PC /* PC: D_800A872C, as above */
                D_800A872C = 0x71;
#else
                D_800A84F0.unk23C = 0x71;
#endif
                func_800173C0(0x403);
                return;
            case 0x1A:
            case 0x1B:
                if (r >= 0x1A && r <= 0x1B) {
                    break;
                }
                D_801581C0 = r;
#ifdef TARGET_PC /* PC: D_800A872C, as above */
                D_800A872C = 0x71;
#else
                D_800A84F0.unk23C = 0x71;
#endif
                func_800173C0(0x403);
                return;
            }
            m = &D_80158360[D_800457A4];
            p = &m->unk14[m->unk4];
        } else {
            r = -1;
        }
    }
    if (r >= 0 && r != D_800457A4) {
        q = &D_80158360[r];
        if (D_8015B7C8 != 0) {
            switch (r) {
            case 2:
                func_8012D2EC_ovl3(2);
                D_8015832C = 0;
                break;
            case 3:
                func_8012D2EC_ovl3(3);
                D_8015832C = 0;
                break;
            case 4:
                func_8012D2EC_ovl3(4);
                D_8015832C = 0;
                break;
            case 7:
                func_8012D720_ovl3();
                break;
            case 5:
                func_8012D614_ovl3();
                m->unkA = 0;
                D_80106470 = 0;
                break;
            case 0xE:
                func_8013DA18_ovl3();
                break;
            case 0x1A:
            case 0x1B:
                func_80110FD0_ovl3(r, 0);
                break;
            case 0x11:
                func_80132EB4_ovl3();
                D_80158340 = D_800A945C.unk10;
                if (D_800A945C.unk10 == 0) {
                    func_80003714(1);
                } else {
                    func_80003714(0);
                }
                break;
            case 0x25:
#ifdef TARGET_PC /* PC: the first team's +0x2, as above */
                if (D_800BD5A8[0].unk2[0] == 0) {
#else
                if (D_800BD4D0.unkDA == 0) {
#endif
                    q->unk14[3].unk4A |= 1;
                } else {
                    q->unk14[3].unk4A &= 0xFFF0;
                }
                break;
            case 0x15:
                func_80133DF8_ovl3();
                break;
            case 0x14:
                func_8013437C_ovl3();
                break;
            case 0x21:
                func_8014227C_ovl3();
                break;
            case 0x22:
                func_80143390_ovl3();
                break;
            case 0x19:
                func_80135534_ovl3(1);
#ifdef TARGET_PC /* PC: D_800A10D4, as above */
                D_800A10D4 = 0;
#else
                D_800A10CC.unk8 = 0;
#endif
                break;
            case 0x16:
                func_80133CD8_ovl3();
                break;
            case 0x2A:
                D_80158360[0x2A].unk4 = 0;
                break;
            }
        }
        D_800457A4 = r;
    } else {
        next = &m->unk14[m->unk4];
        switch (D_800457A4) {
        case 0x1A:
        case 0x1B:
            if (p->unk64->unk12 == 0x41F) {
                n = 0;
                if (D_800A9478.unk104 & 2) {
#ifdef TARGET_PC /* PC: the s32 at D_800BD930 + 0x18 is the variable D_800BD948 (above) */
                    c = D_800BD948 - D_8015B9E4;
#else
                    c = D_800BD930.unk18 - D_8015B9E4;
#endif
                } else {
                    c = D_8015B80C == 0x82;
                }
                if (D_80104CE8 != c) {
                    D_80104CE8 = c;
                    n = -1;
                }
                if (p != next && next->unk64->unk12 == 0x41F) {
                    c = func_8010A908_ovl3(p->unk62);
                    if (c >= 0) {
                        p->unk60 = (p->unk60 & 0xFFFC) | c;
                    }
                    D_800A9478.unk110 = func_8010A908_ovl3(next->unk62);
                    next->unk60 &= 0xFFFC;
                    next->unk60 |= D_800A9478.unk110;
                    D_801581AC = 0;
                    n = -1;
                } else {
                    if (D_800A9478.unk110 >= 0) {
                        p->unk60 &= 0xFFFC;
                        p->unk60 |= D_800A9478.unk110 & 3;
                    }
                    D_801581AC++;
                    if (n == 0) {
                        n = 1;
                    }
                }
                if (n <= 0) {
                    D_801064B0[D_80104CE8] = D_801056E0 = -1;
                } else {
                    D_801064B0[D_80104CE8] = D_801056E0 = -2;
                }
                if (m->unk4 < 9) {
                    D_800A9478.unk10C = m->unk4;
                }
                if (!(p->unk62 & 0xF000)) {
                    D_801581AC = func_8010B254_ovl3(0, p->unk62, D_800A9478.unk110 | 0x1F00, D_801581AC);
                }
            } else {
                SETALL(-2);
            }
#ifdef TARGET_PC /* PC: the s32 at D_800BD930 + 0x18 is the variable D_800BD948 (above) */
            D_80158360[38].unk14[9].unk60 = D_800BD948 | 0x8200;
#else
            D_80158360[38].unk14[9].unk60 = D_800BD930.unk18 | 0x8200;
#endif
            break;
        case 0x20:
            SETALL(-0xF);
            D_801581AC = 6;
            func_8010B428_ovl3(0, m->unkA, 0, 6);
            break;
        case 0x1F:
            SETALL(-0xF);
            D_801581AC = 6;
            func_8010B428_ovl3(0, m->unkA, 0, 6);
            if (m->unk14[7].unk62 != 0) {
#ifdef TARGET_PC /* PC: the s32 at D_800BD930 + 0x18 is the variable D_800BD948 (above) */
                func_8010B428_ovl3(1, D_800BD948 - 1, 0, 6);
#else
                func_8010B428_ovl3(1, D_800BD930.unk18 - 1, 0, 6);
#endif
                D_80104CE8 = 2;
            } else {
                D_80104CE8 = 0;
            }
            break;
        case 0x21:
            D_801581AC = 6;
            if (m->unk4 < 11) {
                D_801056E0 = -0x14 - (m->unk14[m->unk4].unk60 & 0xFF);
            } else {
                D_801056E0 = -0xF;
            }
            SET4(D_801056E0);
            func_8010B428_ovl3(0, m->unkA, D_801056E0 == -0x19 ? 0xF8 : 0, 6);
            break;
        case 0xA:
            switch (D_800A10E4.unk14) {
            case 1:
                func_801099A4_ovl3();
                break;
            case 0:
                if (m->unk4 >= 1 && m->unk4 <= 8) {
                    m->unk14->unk4C = 0;
                } else if (m->unk4 >= 9 && m->unk4 <= 16) {
                    if (D_800A9478.unk112 == 9) {
                        m->unk14->unk4C = 5;
                    } else {
                        m->unk14->unk4C = 6;
                    }
                }
                func_80109928_ovl3(m->unk14->unk4C);
                break;
            }
            if (m->unk14[1].unk4A & 0xF) {
                if (D_800A10E4.unk30 >= 0) {
                    func_800DD614_ovl1(D_800A10E4.unk30 | 0x2200, 0, 0x24, 0, 1);
                }
            }
            break;
        case 0x10:
            func_800DF3BC_ovl1(0x51, 0);
            func_800DF3BC_ovl1(0x50, 0);
            func_800DF3BC_ovl1(0x52, 0);
            break;
        case 0x11:
            if (D_80105A18 != 0) {
                func_8000093C(D_80105A18);
                D_80105A18 = 0;
            }
            break;
        case 0x13:
            if (m->unk14->unk4E == 0) {
                func_80003714(1);
            } else {
                func_80003714(0);
            }
            break;
        case 0x1D:
#ifdef TARGET_PC /* PC: D_800A872C, as above */
            if (D_800A872C == 0) {
#else
            if (D_800A84F0.unk23C == 0) {
#endif
                func_800DD614_ovl1(0x2280, 0, 0xC8, 0, 4);
            }
            break;
        case 0x17:
            func_800EF258_ovl1();
            break;
        case 0x2A:
            SET4(-1);
#ifdef TARGET_PC /* PC: D_800A872C, as above */
            D_800A872C = 1;
#else
            D_800A84F0.unk23C = 1;
#endif
            if (func_801091F0_ovl3() != 7) {
                func_80136CC8_ovl3(0);
            }
            func_800E2CAC_ovl1();
            if (func_801091F0_ovl3() != 3) {
                func_80132628_ovl3();
            }
            D_8009ED18 = 0;
            func_8011290C_ovl3();
            break;
        }
    }
    if (D_8015B9E0 >= 0) {
        func_800173C0(D_8015B9E0);
    }
    D_8015B9E0 = -1;
}
