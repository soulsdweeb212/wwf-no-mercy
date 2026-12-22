#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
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
s32 func_80141F34_ovl3(void);
void func_80141EA4_ovl3(s32);
void func_80142700_ovl3(Part *);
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
extern u8 D_80106268[];
extern s8 D_80105A00[];
extern u8 D_801064E0[];
#ifdef TARGET_PC
/* PC: D_801064FA, D_801064FE and D_80106500 are no variables of their own: they are bytes 0x1A, 0x1E and 0x20 of the
 * 0x30 bytes at D_801064E0, which func_801420F0_ovl3 clears and fills. */
#define D_801064FA D_801064E0[0x1A]
#define D_801064FE D_801064E0[0x1E]
#define D_80106500 D_801064E0[0x20]
#else
extern u8 D_801064FA;
extern u8 D_801064FE;
extern u8 D_80106500;
#endif

void func_801430DC_ovl3(s32 arg0) {
    Menu *m;
    Part *p;
    Part *p2;
    Part *q;
    Part *r;
    s32 row;
    s32 i;

    func_800E6DDC_ovl1(0);
    m = &D_8015AB98;
    p = D_8015AB98.unk14;
    row = p[9].unk60 & 0xFF;
    q = &p[9];
    r = &p[p[9].unk62 & 0xFF];
    r->unk62 &= 0xFF;
    if (arg0 != 0) {
        D_80105A00[row] = r->unk62 = D_80106268[p[9].unk4C + p[9].unk74];
        p[9].unk7A = p[9].unk76;
        p[9].unk7C = p[9].unk78;
        func_80141F34_ovl3();
    } else {
        p[9].unk4A |= 2;
        func_80141EA4_ovl3(D_80105A00[row]);
        r->unk76 = p[9].unk7A;
        r->unk78 = p[9].unk7C;
    }
    q->unk40 = r->unk64->unk0;
    q->unk44 = r->unk64->unk2;
    func_8012D2A0_ovl3(q, 0, 0x30, 0xC0);
    func_8012D2A0_ovl3(r, 3, 0x50, 0xA0);
    p2 = m->unk14;
    q = &p2[10];
    func_80142700_ovl3(q);
    if ((p2[10].unk62 & 0x300) == 0x100) {
        p2[10].unk62 = (p2[10].unk62 & 0xFCFF) | 0x200;
    }
    p2[10].unk40 = p2[10].unk64->unk0;
    p2[10].unk44 = r->unk64->unk2;
    func_8012D2A0_ovl3(q, 0, 0x30, 0xC0);
    q = m->unk14;
    for (i = 0; i < 8; i++, q++) {
        if (i != (m->unk14[9].unk62 & 0xFF)) {
            q->unk4A &= ~2;
            func_8010791C_ovl3(q, 0);
        }
    }
    m->unk14[14].unk4A &= ~2;
    func_8010791C_ovl3(&D_8015B1B0.unk14[16], 0);
    switch (row) {
        case 15:
            D_80106500 = D_801064FE;
            break;
        case 16:
            D_801064FE = D_80106500;
            break;
        case 13:
            D_801064E0[0] = D_801064FA;
            break;
        case 0:
            D_801064FA = D_801064E0[0];
            break;
    }
}
