#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens, their entries and the entries' definitions are port_decls.h's MenuScreen, MenuEntry and
 * MenuEntryDef, whose fields have the names of this file's views. This file only stores into unk76. */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
typedef struct {
    s16 unk0;
    s16 unk2;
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
    u8 pad50[0x10];
    u16 unk60;
    u16 unk62;
    ItemDef *unk64;
    void *unk68;
    u8 pad6C[8];
    s16 unk74;
    u16 unk76;
    u8 pad78[0x10];
} Part;

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC;
    s32 unk10;
    Part *unk14;
} Menu;
#endif

typedef struct {
    u8 unk0[0x15];
    u8 unk15[0x33];
    u16 unk48;
    u8 unk4A;
    u8 unk4B;
    u8 unk4C;
} Info; /* 0x4E */

typedef struct {
    u8 unk0[0x22];
    u8 unk22[0x22];
} Names;

#ifdef TARGET_PC
/* PC: D_8015AA60 is no variable of its own: it is screen 32 of D_80158360. */
#define D_8015AA60 (D_80158360[32])
#else
extern Menu D_8015AA60;
#endif
extern s32 D_80158330;
extern Info *D_80106510;
extern Names D_80105E18;
extern u8 D_800F5384[];
extern s16 D_8015045C[]; /* per row: lowest, highest value */

void bcopy(void *, void *, s32);
void *func_8014056C_ovl3(void);
s32 func_801412DC_ovl3(Part *);
s32 func_80140590_ovl3(void);

s32 func_8014130C_ovl3(void) {
    Menu *m = &D_8015AA60;
    Part *p = m->unk14;
    Part *q;
    s32 i;
    s32 n;

    func_8014056C_ovl3();
    D_80158330 = 0;
    bcopy(D_80106510->unk0, D_80105E18.unk0, 0x14);
    bcopy(D_80106510->unk15, D_80105E18.unk22, 0xA);
    p[2].unk74 = D_80106510->unk4A + 0x3C;
    p[3].unk74 = D_80106510->unk48 + 0xC8;
    p[6].unk74 = 0;
    for (i = 0; i < 0x3A; i++) {
        if (D_800F5384[i] == D_80106510->unk4B) {
            p[6].unk74 = i;
            break;
        }
    }
    p[7].unk74 = D_80106510->unk4C;
    for (i = 4, p = &m->unk14[4]; i < 8; i++, p++) {
        p->unk4C = p->unk4E = p->unk4D = func_801412DC_ovl3(p);
        p->unk76 = D_8015045C[i * 2 + 1];
    }
    q = m->unk14;
    n = func_80140590_ovl3();
    if (n < 0) {
        D_8015AA60.unk4 = 9;
        q[9].unk60 = 0x63F;
        q[9].unk40 = (q[9].unk64->unk0 + q[10].unk64->unk0) / 2;
        q[10].unk4A |= 1;
    } else {
        D_8015AA60.unk4 = 0;
        q[9].unk60 = 0x642;
        q[9].unk40 = q[9].unk64->unk0;
        q[10].unk4A &= 0xFFF0;
    }
    for (i = 0, p = m->unk14; i < 9; i++, p++) {
        if (n < 0) {
            p->unk4A |= 8;
        } else {
            p->unk4A &= 0xFFF7;
        }
    }
    return 0x20;
}
