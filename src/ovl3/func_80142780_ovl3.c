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
#endif

u8 *func_800E6DDC_ovl1(s32);
void func_80141284_ovl3(Part *, s32, s32);
void func_80141EA4_ovl3(s32);
void func_801425B8_ovl3(Part *);
void func_801426D8_ovl3(Part *);
void func_8010791C_ovl3(Part *, s32);
void func_8012D2A0_ovl3(Part *, s32, s32, s32);
#ifdef TARGET_PC
/* PC: D_8015AB98 and D_8015B1B0 are no variables of their own: screens 33 and 38 of D_80158360. */
#define D_8015AB98 (D_80158360[33])
#define D_8015B1B0 (D_80158360[38])
#else
extern Menu D_8015AB98;
extern Menu D_8015B1B0;
#endif
extern s8 D_80105A00[];
extern u8 D_80106268[];
extern s32 D_8015B9E0;

void func_80142780_ovl3(s32 arg0) {
    Menu *m = &D_8015AB98;
    Part *q;
    Part *r;
    s32 i; /* read in the first arm before anything sets it, as in the ROM */

    func_800E6DDC_ovl1(0);
    if (arg0 >= 0) {
        Part *p;
        Part *p2;

        r = &D_8015AB98.unk14[D_8015AB98.unk4];
        p = D_8015AB98.unk14;
        q = &p[9];
        p[9].unk4A = r->unk4A;
        p[9].unk62 = D_8015AB98.unk4;
        p[9].unk60 = arg0 + 0x5700;
        p[9].unk56 = 0xFF;
        p[9].unk76 = p[9].unk7A = i & 0xFF;
        p[9].unk78 = p[9].unk7C = r->unk78 = ((u32)i >> 8) & 0xFF;
        func_80141284_ovl3(q, 8, ((u32)i >> 16) & 0xFF);
        p[9].unk40 = r->unk40;
        p[9].unk44 = r->unk44;
        func_8012D2A0_ovl3(q, 3, 0x50, 0xA0);
        r->unk62 |= 0x8000;
        r->unk40 = p[9].unk64->unk0;
        r->unk44 = p[9].unk64->unk2;
        func_8012D2A0_ovl3(r, 0, 0x10, 0xE0);
        q = D_8015AB98.unk14;
        for (i = 0; i < 8; i++, q++) {
            if ((q->unk60 & 0xFF) != arg0) {
                q->unk4A |= 2;
                func_8010791C_ovl3(q, 1);
            }
        }
        func_8010791C_ovl3(&D_8015B1B0.unk14[16], -1);
        p2 = m->unk14;
        q = &p2[10];
        m->unk4 = 9;
        p2[10].unk56 = 0xFF;
        p2[10].unk62 = 0x200;
        p2[10].unk4A &= 0xFFF0;
        p2[10].unk60 = (p2[9].unk60 & 0xFF) + 0x5400;
        func_801425B8_ovl3(q);
        m->unk14[14].unk4A |= 2;
        p2[10].unk40 = p2[10].unk64->unk0;
        p2[10].unk44 = p2[9].unk44;
        func_8012D2A0_ovl3(q, 3, 0x50, 0xA0);
        D_8015B9E0 = 0x413;
    } else if (arg0 == -2) {
        Part *p = D_8015AB98.unk14;
        Part *p2;

        r = &p[9];
        func_8012D2A0_ovl3(r, 3, 0x10, 0xE0);
        p[9].unk56 = 0xFF;
        p[9].unk4A &= 0xFFF0;
        D_8015AB98.unk14[p[9].unk62].unk62 = D_80105A00[p[9].unk60 & 0xFF] | 0x8000;
        func_80141EA4_ovl3(D_80106268[p[9].unk4C + p[9].unk74]);
        p2 = D_8015AB98.unk14;
        q = &p2[10];
        p2[10].unk62 = 0x100;
        func_801425B8_ovl3(q);
        func_801426D8_ovl3(q);
        func_8012D2A0_ovl3(q, 0, 0x10, 0xE0);
    } else {
        Part *p = D_8015AB98.unk14;
        Part *p2;

        r = &p[9];
        q = &p[p[9].unk62];
        p[9].unk40 = q->unk40;
        p[9].unk44 = q->unk44;
        func_8012D2A0_ovl3(r, 0, 0x30, 0xC0);
        q->unk62 = D_80106268[p[9].unk4C + p[9].unk74];
        func_80141EA4_ovl3(D_80106268[p[9].unk4C + p[9].unk74]);
        p2 = D_8015AB98.unk14;
        q = &p2[10];
        p2[10].unk62 &= 0xFCFF;
        p2[10].unk4C = 0;
        func_801425B8_ovl3(q);
        func_8012D2A0_ovl3(q, 3, 0x10, 0xE0);
        D_8015AB98.unk4 = 10;
    }
}
