#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3 and D_8015B9E0_ovl3 (they lie where overlay 2
 * has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_8015B9E0 D_8015B9E0_ovl3
/* PC: the menus' screens, their entries and the entries' definitions are port_decls.h's MenuScreen, MenuEntry and
 * MenuEntryDef, and the rows of D_80150AA0 its MenuChoiceRow (fields named as in this file's views). */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreen Menu;
typedef MenuChoiceRow Row;
#else

typedef struct {
    s16 unk0;
    s16 unk2;
    u16 unk4;
    u8 unk6[4];
    u8 padA[4];
    u8 unkE;
    u8 unkF;
} ItemDef;

typedef struct {
    u8 pad0[0x40];
    f32 unk40;
    f32 unk44;
    s16 unk48;
    u16 unk4A;
    s8 unk4C;
    s8 unk4D;
    s8 unk4E;
    s8 unk4F;
    s16 unk50;
    u8 pad52[4];
    u8 unk56;
    u8 pad57[3];
    u16 unk5A;
    u16 unk5C;
    u16 unk5E;
    u16 unk60;
    u16 unk62;
    ItemDef *unk64;
    s32 unk68;
    u8 pad6C[8];
    s16 unk74;
    s16 unk76;
    s16 unk78;
    s16 unk7A;
    s16 unk7C;
    u8 pad7E[0xA];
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

typedef struct {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0xE];
} Row;
#endif

typedef struct {
    u8 pad0[0x100];
    s8 unk100;
} Game;

typedef struct {
    u8 pad0[0x23C];
    s32 unk23C;
} S800A84F0;

typedef struct {
    u16 unk0[3];
    u16 unk6;
    u16 unk8;
} Pad;

s32 func_8010BE34_ovl3(Menu *, s32);
s32 func_8012EC18_ovl3(void);
void func_8010B5D4_ovl3(s32, s32);
void func_8012D2EC_ovl3(s32);
#ifdef TARGET_PC
/* PC: D_80159950 is no variable of its own: it is screen 18 of D_80158360; port_decls.h declares D_80150AA0. The s32
 * that this file's view reaches at D_800A84F0 + 0x23C is the variable D_800A872C, and D_800A9460 is byte 4 of the
 * 0x12 bytes at D_800A945C. */
#define D_80159950 (D_80158360[18])
extern Game D_800A9478;
extern s32 D_800A872C;
extern s8 D_800A945C[];
#define D_800A9460 (D_800A945C[4])
#else
extern Menu D_80159950;
extern Game D_800A9478;
extern S800A84F0 D_800A84F0;
extern s8 D_800A9460; /* D_800A945C + 4 */
extern Row D_80150AA0[];
#endif
extern s8 D_8015834C[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80106638, a PadRecord: this file's Pad.unk6 is its pressed */
extern Pad D_80106638;
#endif
extern s16 D_800457A4;
extern s32 D_8015B9E0;

/* func_8013F584_ovl3 - name: runOptionsMenu()
 *
 * One frame of the menu D_80159950 (inferred: options): on the entries from 8 on, moves the cursor
 * (func_8010BE34_ovl3) or acts on A or Start (0x9000: 0x61C back, 0x627 to state 0x15, 0x628 to screen 0x75) or B
 * (0x4000: back); on the others, Start (0x1000) goes on. Returns the next menu state, 0x12 to stay.
 *
 * Terms:
 *   buttons   D_80106638, overlay 1's record of the controller that drives the menus: pressed (+0x06) and the
 *             presses with key repeat (+0x08).
 *   screen   one of the menus' 0x2B screens, each with a 0x138-byte menu record in D_80158360; D_800457A4 is the one
 *            shown.
 *   menu     one of overlay 3's 0x138-byte menu records (in D_80158360 and on, one for each screen): +0x4 the entry the
 *            cursor is on, +0x14 the address of its entries.
 *   entry    one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0 hides
 *            it), +0x60 what it shows.
 */
s32 func_8013F584_ovl3(void) {
    s32 ret;
    s32 last;
    s32 cur;
    s32 n;
    u32 buttons;
    Part *p;

    last = 8;
    if (D_800A9478.unk100 == 10) {
        last = 7;
    }
    cur = D_80159950.unk4;
    ret = 0x12;
    if (cur >= 8) {
        p = &D_80159950.unk14[cur];
        n = func_8010BE34_ovl3(&D_80159950, D_80106638.unk8);
        if (n != cur) {
            D_80159950.unk4 = n;
            D_8015B9E0 = 0x401;
        } else {
#ifdef TARGET_PC
            /* PC: D_80106638 is a PadRecord; this file's Pad.unk6 (+0x06) is its pressed. */
            buttons = D_80106638.pressed | D_80106638.unk8;
#else
            buttons = D_80106638.unk6 | D_80106638.unk8;
#endif
            if (buttons & 0x9000) {
                switch (p->unk60) {
                    case 0x61C:
                        func_8012EC18_ovl3();
                        ret = 0x200;
                        D_8015B9E0 = 0x402;
                        break;
                    case 0x627:
                        func_8012EC18_ovl3();
                        ret = 0x15;
                        func_8010B5D4_ovl3(D_800457A4, cur);
                        D_8015B9E0 = 0x402;
                        break;
                    case 0x628:
                        func_8012EC18_ovl3();
#ifdef TARGET_PC
                        /* PC: D_800A872C by name, as above. */
                        D_800A872C = 0x75;
#else
                        D_800A84F0.unk23C = 0x75;
#endif
                        D_8015B9E0 = 0x402;
                        break;
                }
            } else if (buttons & 0x4000) {
                func_8012EC18_ovl3();
                ret = 0x200;
                D_8015B9E0 = 0x403;
            }
        }
    } else {
#ifdef TARGET_PC
        /* PC: PadRecord's pressed, as above. */
        buttons = D_80106638.pressed | D_80106638.unk8;
#else
        buttons = D_80106638.unk6 | D_80106638.unk8;
#endif
        if (buttons & 0x1000) {
            if (D_800A9478.unk100 == 10) {
                func_8012EC18_ovl3();
                ret = 4;
                func_8012D2EC_ovl3(4);
            } else {
                D_80159950.unk4 = 8;
            }
            D_8015B9E0 = 0x413;
        } else if (buttons & 0x8400) {
            if ((buttons & 0x8000) && cur == 7) {
                ret = 0x14;
                func_8010B5D4_ovl3(D_800457A4, cur);
                D_8015B9E0 = 0x402;
            } else {
                cur++;
                if (cur > last) {
                    cur = 0;
                }
                D_80159950.unk4 = cur;
                D_8015B9E0 = 0x401;
            }
        } else if (buttons & 0x100) {
            if (cur != 7) {
                if (++D_8015834C[cur] >= D_80150AA0[cur].unk4) {
                    D_8015834C[cur] = 0;
                }
                D_8015B9E0 = 0x405;
            }
        } else if (buttons & 0x200) {
            if (cur != 7) {
                if (--D_8015834C[cur] < 0) {
                    D_8015834C[cur] = D_80150AA0[cur].unk4 - 1;
                }
                D_8015B9E0 = 0x405;
            }
        } else if (buttons & 0x800) {
            cur--;
            if (cur < 0) {
                cur = last;
            }
            D_80159950.unk4 = cur;
            D_8015B9E0 = 0x401;
        } else if (buttons & 0x4000) {
            if (D_800A9478.unk100 == 10) {
                func_8012D2EC_ovl3(D_800A9460);
                ret = D_800A9460;
            } else {
                D_80159950.unk4 = 8;
            }
            D_8015B9E0 = 0x403;
        }
    }
    return ret;
}
