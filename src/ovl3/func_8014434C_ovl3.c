#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3 and D_8015B9E0_ovl3 (they lie where overlay 2
 * has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_8015B9E0 D_8015B9E0_ovl3
/* PC: the menus' screens, their entries and the entries' definitions are port_decls.h's MenuScreen, MenuEntry and
 * MenuEntryDef, whose fields have the names of this file's views. */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreen Menu;
/* PC: D_8015AE08 is no variable of its own: it is screen 35 of D_80158360. */
#define D_8015AE08 (D_80158360[35])
/* PC: D_80106640 is no variable of its own: fields of overlay 1's PadRecord D_80106638 (D_80106640 +0x08). */
#define D_80106640 (D_80106638.unk8)
#else

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0xA];
    u8 unkE;
    u8 unkF;
    s16 unk10;
    u16 unk14;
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
    u8 pad78[0x10];
} Part;

typedef struct {
    u8 pad0[4];
    s16 unk4;
    s16 unk6;
    u8 pad8[2];
    s16 unkA;
    u8 padC[8];
    Part *unk14;
    u8 pad18[0x120];
} Menu;

extern Menu D_8015AE08;
extern u16 D_80106640;
#endif
extern u16 D_80104D08[6];
extern s32 D_8015B9E0;
s32 func_80144318_ovl3(void);
s32 func_80133668_ovl3(Part *);

s32 func_8014434C_ovl3(void) {
    Menu *m = &D_8015AE08;
    s32 cur = m->unk4;
    Part *p = m->unk14;
    s32 ret = -1;
    s32 ofs = cur * sizeof(Part); /* on its own: p += cur gives another order */
    Part *parts = p;
    s32 n;
    s32 left;

    p = (Part *)((u8 *)p + ofs);
    switch (cur) {
        case 23:
            n = p->unk4C;
            if (p->unk62 < 2) {
                left = func_80144318_ovl3();
                if ((D_80106640 & 0x200) && D_80104D08[n] >= 2) {
                    D_80104D08[n]--;
                    D_8015B9E0 = 0x404;
                } else if ((D_80106640 & 0x100) && (D_80104D08[n] < 5 && left > 0)) {
                    D_80104D08[n]++;
                    D_8015B9E0 = 0x404;
                } else if (D_80106640 & 0x800) {
                    n--;
                    D_8015B9E0 = 0x401;
                } else if (D_80106640 & 0x400) {
                    n++;
                    D_8015B9E0 = 0x401;
                }
                D_80104D08[5] = func_80144318_ovl3();
            } else {
                if (D_80106640 & 0x800) {
                    if (n == 4) {
                        n = 2;
                    } else {
                        n--;
                    }
                    D_8015B9E0 = 0x401;
                } else if (D_80106640 & 0x400) {
                    if (n == 2) {
                        n = 4;
                    } else {
                        n++;
                    }
                    D_8015B9E0 = 0x401;
                }
            }
            if (n < 0 || n >= 5) {
                cur = 21;
                ret = 0x23;
                p->unk4C = -1;
            } else {
                p->unk4C = n;
            }
            break;
        case 21:
            if (p->unk62 != 0 && !(parts[23].unk4A & 0xF) && (D_80106640 & 0xC00)) {
                if (D_80106640 & 0x400) {
                    parts[23].unk4C = 0;
                } else {
                    parts[23].unk4C = 4;
                }
                cur = 23;
                ret = 0x23;
                D_8015B9E0 = 0x401;
            }
            break;
        case 18:
        case 19:
        case 20:
            break;
        default:
            if (p->unk62 != 0 && func_80133668_ovl3(p) != 0) {
                ret = 0x23;
            }
            break;
    }
    if (cur != m->unk4) {
        m->unk4 = cur;
        ret = 0x23;
    }
    return ret;
}
