#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3 and D_8015B9E0_ovl3 (they lie where overlay 2
 * has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_8015B9E0 D_8015B9E0_ovl3
/* PC: the menus' screens, their entries and the entries' definitions are port_decls.h's MenuScreen, MenuEntry and
 * MenuEntryDef, whose fields have the names of this file's views. This file only stores into unkA and unk5C. */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreen Menu;
/* PC: D_8015AF40 and D_8015ACD0 are no variables of their own: screens 36 and 34 of D_80158360. */
#define D_8015AF40 (D_80158360[36])
#define D_8015ACD0 (D_80158360[34])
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

extern Menu D_8015AF40;
extern Menu D_8015ACD0;
#endif
extern u16 D_80104D08[6];
extern s32 D_8015B9E0;
void func_8012D2A0_ovl3(Part *, s32, s32, s32);
void func_8010791C_ovl3(Part *, s32);

s32 func_80144BB8_ovl3(void) {
    Menu *m = &D_8015AF40;
    s32 cur = m->unk4;
    Part *p = &m->unk14[cur];
    s32 label;
    s32 i;
    s32 ret;

    if (p->unk60 == 0x6231) {
        D_8015ACD0.unkA = p->unk62 | 0x800;
        ret = 0x22;
    } else {
        switch (cur) {
            case 1:
            case 2:
                label = 14;
                break;
            case 3:
            case 4:
                label = 15;
                break;
            default:
                label = -1;
                break;
        }
        if (p->unk62 == 0) {
            p->unk62 = 1;
            p->unk44 = m->unk14->unk64->unk2 / 2 + 7;
            p->unk5C = 0x500;
            if (label >= 0) {
                p->unk40 = m->unk14[2].unk64->unk0 * 3 / 4;
                func_8012D2A0_ovl3(&m->unk14[label], 1, 0x10, 0xE0);
                m->unk14[label].unk44 = p->unk44;
                m->unk14[label].unk5C = 0x500;
            } else {
                p->unk40 = m->unk14->unk64->unk0 / 2;
            }
            func_8010791C_ovl3(p, -2);
            func_8012D2A0_ovl3(p, 1, 0x10, 0xE0);
            D_80104D08[0] = p->unk4C;
            for (i = 0; i < 16; i++) {
                if (i != m->unk4) {
                    if (i != label) {
                        m->unk14[i].unk4A |= 2;
                        func_8010791C_ovl3(&m->unk14[i], 0);
                    }
                }
            }
        } else {
            p->unk62 = 2;
            func_8012D2A0_ovl3(p, 4, 0x50, 0xA0);
            if (label >= 0) {
                func_8012D2A0_ovl3(&m->unk14[label], 4, 0x50, 0xA0);
            }
            for (i = 0; i < 16; i++) {
                if (i != m->unk4) {
                    if (i != label) {
                        m->unk14[i].unk4A &= ~2;
                    }
                }
            }
        }
        D_8015B9E0 = 0x413;
        ret = 0x24;
    }
    return ret;
}
