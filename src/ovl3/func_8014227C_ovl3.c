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
    u8 pad4[0xA];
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
    u8 pad78[0x10];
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

void func_801420F0_ovl3(void);
s16 func_80107968_ovl3(Part *, s32);
s32 func_80140590_ovl3(void);
#ifdef TARGET_PC
/* PC: D_8015AB98 is no variable of its own: it is screen 33 of D_80158360. */
#define D_8015AB98 (D_80158360[33])
#else
extern Menu D_8015AB98;
#endif

void func_8014227C_ovl3(void) {
    Menu *m = &D_8015AB98;
    Part *p = m->unk14;
    Part *q;
    s32 i;

    func_801420F0_ovl3();
    p[14].unk62 = 0;
    p[11].unk4A &= 0xFFF0;
    p[12].unk4A &= 0xFFF0;
    p[13].unk4A &= 0xFFF0;
    p[14].unk4A &= 0xFFF0;
    p[15].unk4A &= 0xFFF0;
    p[9].unk4A |= 1;
    p[10].unk4A |= 1;
    p = m->unk14;
    for (i = 0; i < 8; i++, p++) {
        p->unk4A |= 1;
    }
    q = m->unk14;
    q[11].unk4E = q[11].unk4D = q[11].unk4C;
    q[11].unk50 = func_80107968_ovl3(&q[11], q[11].unk4C);
    p = m->unk14;
    if (func_80140590_ovl3() < 0) {
        p[14].unk60 = 0x63F;
        p[15].unk4A |= 1;
        p[14].unk40 = p[15].unk40 = (p[14].unk64->unk0 + p[15].unk64->unk0) / 2;
        D_8015AB98.unk4 = 0xE;
    } else {
        p[14].unk60 = 0x642;
        p[15].unk4A &= 0xFFF0;
        p[14].unk40 = p[14].unk64->unk0;
        p[15].unk40 = p[15].unk64->unk0;
        D_8015AB98.unk4 = 0xB;
    }
}
