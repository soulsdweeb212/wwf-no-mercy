#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens and entries are port_decls.h's MenuScreen and MenuEntry, an entry's definition MenuEntryDef. */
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

typedef struct {
    u8 pad0[0x10C];
    s16 unk10C;
    s16 unk10E;
    s16 unk110;
} S800A9478;

void func_80137468_ovl3(s32);
s32 func_8013765C_ovl3(s32, Menu *);
extern S800A9478 D_800A9478;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80158360 */
extern Menu D_80158360[];
#endif
extern s32 D_8015B80C;

void func_80137714_ovl3(s32 arg0) {
    Menu *m = &D_80158360[arg0];
    Part *p;
    u16 n;

    D_800A9478.unk110 = 0;
    if (D_800A9478.unk10C < 0 && D_8015B80C == 0x80) {
        m->unk4 = 12;
        D_800A9478.unk10C = 0;
    } else {
        m->unk4 = D_800A9478.unk10C;
    }
    func_80137468_ovl3(arg0);
    p = m->unk14;
    switch (D_8015B80C) {
    case 1:
        p[9].unk4A &= 0xFFF7;
        p[12].unk4A &= 0xFFF0;
        p[12].unk62 = 0x4000;
        p[12].unk74 = 0;
        break;
    case 0x80:
        p[9].unk4A |= 8;
        p[12].unk4A &= 0xFFF7;
        m->unk14[12].unk4A &= 0xFFF0;
        p[12].unk62 = 0x8000;
        p[12].unk74 = 0;
        break;
    default:
        p[9].unk4A |= 8;
        p[12].unk4A |= 9;
        break;
    }
    m->unk4 = func_8013765C_ovl3(m->unk4, m);
    p = m->unk14;
    p[9].unk60 = D_800A9478.unk10E + 0x3200;
    p[9].unk62 = m->unk14[m->unk4].unk62;
    p = &m->unk14[m->unk4];
    n = p->unk60;
    if ((n & 0xFF00) == 0x3000) {
        D_800A9478.unk110 = n & 3;
    }
}
