#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3, D_8015832C_ovl3 and D_8015B9E0_ovl3 (they lie
 * where overlay 2 has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_8015832C D_8015832C_ovl3
#define D_8015B9E0 D_8015B9E0_ovl3
/* PC: the menus' screens, their entries and the entries' definitions are port_decls.h's MenuScreen, MenuEntry and
 * MenuEntryDef, whose fields have the names of this file's views. This file only stores into unk5C. */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else

typedef struct {
    s16 unk0;
    s16 unk2;
    u16 unk4;
    u8 pad6[8];
    u8 unkE;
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
    u8 pad50[6];
    u8 unk56;
    u8 pad57[5];
    u16 unk5C;
    u8 pad5E[2];
    u16 unk60;
    u16 unk62;
    ItemDef *unk64;
    s32 unk68;
    u8 pad6C[8];
    s16 unk74;
    s16 unk76;
    s16 unk78;
    u8 pad7A[0xE];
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
    u8 unk0;
    u8 pad1[3];
} E800F6708;

#ifdef TARGET_PC
/* PC: D_8015ACD0 and D_8015AF40 are no variables of their own: screens 34 and 36 of D_80158360. */
#define D_8015ACD0 (D_80158360[34])
#define D_8015AF40 (D_80158360[36])
#else
extern Menu D_8015ACD0;
extern Menu D_8015AF40;
#endif
extern E800F6708 D_800F6708[];
extern u8 D_801056B8[];
extern u8 *D_80105B64;
extern u16 *D_801064A8;
extern u16 D_80106740;
extern u16 D_80106746;
extern s16 D_8015832C;
extern s32 D_8015B9E0;

void func_8010791C_ovl3(Part *, s32);
void func_8012D2A0_ovl3(Part *, s32, s32, s32);
s32 func_800E801C_ovl1(s32);
s16 func_800E7F70_ovl1(s32);
s32 func_800E867C_ovl1(s32);
s32 func_800E834C_ovl1(s32);
s32 func_80140590_ovl3(void);
void func_80141284_ovl3(Part *, s32, s32);

s32 func_80143698_ovl3(s32 arg0) {
    s32 ret = 0x22;
    Menu *m = &D_8015ACD0;
    Part *q;
    Part *r;
    s32 i;

    switch (arg0) {
    case 0x43B: {
        Part *p;

        r = D_8015ACD0.unk14;
        r->unk62 = D_800F6708[D_8015ACD0.unk4].unk0;
        for (i = 0; i < 6; i++, r++) {
            r->unk4A |= 2;
            func_8010791C_ovl3(r, 0);
        }
        m->unk14[9].unk4A |= 2;
        m->unk14[10].unk4A |= 2;
        p = m->unk14;
        r = &p[m->unk4];
        func_8012D2A0_ovl3(r, 0, 0x30, 0xC0);
        r->unk40 = 0;
        r->unk44 = p[6].unk64->unk2;
        r->unk4A &= 0xFFFD;
        func_8010791C_ovl3(r, -4);
        p[6].unk60 = m->unk4 + 0x5900;
        p[6].unk74 = 0;
        q = &p[6];
        p[6].unk76 = func_800E801C_ovl1(m->unk4);
        p[6].unk78 = 1;
        p[6].unk4C = 0;
        p[6].unk62 = 0;
        p[6].unk56 = 0xFF;
        p[6].unk4A &= 0xFFD0;
        func_8012D2A0_ovl3(q, 3, 0x50, 0xA0);
        p[6].unk40 = r->unk64->unk0 - 0x54;
        p[6].unk44 = r->unk64->unk2;
        func_8010791C_ovl3(q, 0);
        p[6].unk5C = p[6].unk64->unk4;
        D_8015ACD0.unk4 = 6;
        break;
    }
    case 0x43C: {
        Part *p;

        p = D_8015ACD0.unk14;
        r = &p[6];
        func_8012D2A0_ovl3(r, 0, 0x30, 0xC0);
        p[6].unk5C = p[6].unk64->unk4 * 4 / 3;
        func_8010791C_ovl3(r, -4);
        p[6].unk40 = p[6].unk64->unk0;
        p[6].unk44 = p[6].unk64->unk2;
        p[6].unk4A |= 2;
        p[6].unk62 = 1;
        q = &p[7];
        p[7].unk60 = 0x5A00;
        p[7].unk62 = D_8015ACD0.unk14->unk62 + D_801056B8[p[6].unk74 + p[6].unk4C];
        p[7].unk74 = 0;
        p[7].unk76 = func_800E7F70_ovl1(p[7].unk62);
        p[7].unk4C = 0;
        p[7].unk56 = 0xFF;
        p[7].unk4A &= 0xFFD0;
        func_8012D2A0_ovl3(q, 3, 0x50, 0xA0);
        p[7].unk40 = p[6].unk64->unk0;
        p[7].unk44 = p[6].unk64->unk2;
        p[7].unk5C = p[6].unk64->unk4 * 3 / 4;
        D_8015ACD0.unk4 = 7;
        D_8015ACD0.unk14[8].unk78 = -1;
        break;
    }
    case 0x43D: {
        Part *p;

        p = D_8015ACD0.unk14;
        r = &p[7];
        q = &p[8];
        if (p[7].unk62 == 0x20) {
            i = D_80105B64[p[7].unk74 + p[7].unk4C];
            D_8015AF40.unk14[D_8015AF40.unk4].unk62 = i;
            if (func_800E867C_ovl1(i) != 0) {
                D_80106740 = 0;
                D_80106746 = i;
            } else {
                D_80106740 = i;
                D_80106746 = 0;
            }
            if (D_8015832C > 0) {
                D_8015832C--;
            }
            D_8015B9E0 = 0x402;
            ret = 0x200;
        } else if (func_80140590_ovl3() != 0) {
            if (D_8015832C > 0) {
                D_8015832C--;
            }
        } else {
            p[7].unk62 |= 0x8000;
            func_8012D2A0_ovl3(r, 0, 0x10, 0xE0);
            p[7].unk40 = p[7].unk64->unk0;
            p[7].unk44 = p[7].unk64->unk2;
            p[7].unk5C = p[7].unk64->unk4;
            p[8].unk62 = D_80105B64[p[7].unk74 + p[7].unk4C];
            func_80141284_ovl3(q, 9, func_800E834C_ovl1(D_801064A8[p[8].unk62] & 0xFFF));
            p[8].unk4D = 0;
            func_8012D2A0_ovl3(q, 3, 0x50, 0xA0);
            p[8].unk40 = p[7].unk40;
            p[8].unk44 = p[7].unk44 + p[7].unk4C * 25 + 12.0f;
            p[8].unk56 = 0xFF;
            p[8].unk4A &= 0xFFD0;
            D_8015ACD0.unk4 = 8;
        }
        break;
    }
    case -0x43D: {
        Part *p;

        p = D_8015ACD0.unk14;
        q = &p[8];
        p[7].unk62 &= 0x7FFF;
        func_8012D2A0_ovl3(&p[7], 3, 0x10, 0xE0);
        func_8012D2A0_ovl3(q, 0, 0x30, 0xC0);
        p[8].unk40 = p[7].unk40;
        p[8].unk44 = p[7].unk44 + p[7].unk4C * 25 + 12.0f;
        if (p[8].unk4D == 0) {
            p[8].unk4A |= 2;
        }
        break;
    }
    case -0x43C: {
        Part *p;

        p = D_8015ACD0.unk14;
        p[6].unk4A &= 0xFFFC;
        func_8012D2A0_ovl3(&p[6], 3, 0x50, 0xA0);
        p[6].unk40 = 0;
        p[6].unk44 = -35.0f;
        q = D_8015ACD0.unk14;
        func_8012D2A0_ovl3(&q[7], 0, 0x30, 0xC0);
        q[7].unk40 = p[6].unk64->unk0;
        q[7].unk44 = p[6].unk64->unk2;
        q[7].unk5C = p[6].unk64->unk4 * 3 / 4;
        break;
    }
    case -0x43B: {
        Part *t;

        t = D_8015ACD0.unk14;
        r = &t[6];
        for (i = 0; i < 6; i++, t++) {
            t->unk4A &= 0xFFFC;
        }
        m->unk14[9].unk4A &= 0xFFFC;
        if (func_80140590_ovl3() == 0) {
            m->unk14[10].unk4A &= 0xFFFC;
        }
        q = &m->unk14[r->unk60 & 0xFF];
        q->unk56 = 0xFF;
        func_8012D2A0_ovl3(q, 3, 0x50, 0xA0);
        q->unk40 = 0;
        q->unk44 = r->unk64->unk2;
        func_8012D2A0_ovl3(r, 0, 0x30, 0xC0);
        r->unk40 = q->unk64->unk0 - 0x54;
        r->unk44 = q->unk64->unk2;
        r->unk62 = 0;
        r->unk5C = r->unk64->unk4;
        break;
    }
    }
    return ret;
}
