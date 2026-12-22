#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_8015A932_ovl3 and D_8015B9E0_ovl3 (they lie where overlay 2
 * has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_8015A932 D_8015A932_ovl3
#define D_8015B9E0 D_8015B9E0_ovl3
#endif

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

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u8 pad4[8];
} Slot;

typedef struct {
    u8 pad0[0x128];
    Slot unk128[50];
} Game;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} S800BD930;

extern Menu D_8015AE08;
extern u16 D_8015A932; /* D_8015A928.unkA */
extern u16 D_80104D08[6];
extern u16 D_80106712[];
extern s32 D_8015B9E0;
extern s32 D_8015B80C;
extern Slot D_801569A0[50];
extern Game D_800A9478;
extern S800BD930 D_800BD930;
s32 func_80140590_ovl3(void);
void func_80133478_ovl3(s32);
void func_8010791C_ovl3(Part *, s32);
void func_8012D2A0_ovl3(Part *, s32, s32, s32);
void bcopy(void *, void *, s32);

void func_801445CC_ovl3(s32 arg0) {
    Menu *m = &D_8015AE08;
    Part *p = m->unk14;
    Part *list;
    Part *q;
    s32 flags;
    s32 i;

    if (arg0 == 0x441) {
        if (func_80140590_ovl3() == 0) {
            func_80133478_ovl3(0x23);
            D_8015B9E0 = 0x413;
        }
    } else if (arg0 >= 0) {
        for (i = 0; i < 21; i++, p++) {
            p->unk4A |= 0xA;
            func_8010791C_ovl3(p, 0);
        }
        p = &m->unk14[m->unk4];
        p->unk4A &= ~2;
        func_8012D2A0_ovl3(p, 1, 0x10, 0xE0);
        p->unk40 = m->unk14[2].unk40;
        p->unk44 = m->unk14[2].unk44;
        func_8010791C_ovl3(p, -4);
        q = &m->unk14[23];
        q->unk56 = 0xFF;
        q->unk4A &= 0xFFF0;
        func_8012D2A0_ovl3(q, 4, 0x50, 0xA0);
        q->unk40 = p->unk64->unk0;
        q->unk44 = p->unk64->unk2;
        q->unk60 = 0x5C00;
        func_8010791C_ovl3(q, -2);
        q->unk62 = arg0 - 0x442;
        if (func_80140590_ovl3() != 0) {
            q->unk4C = -1;
            q->unk60++;
            q->unk4A |= 8;
            D_8015AE08.unk4 = 21;
        } else {
            q->unk4C = 0;
            q->unk4A &= ~8;
            D_8015AE08.unk4 = 23;
        }
        p = &m->unk14[21];
        p->unk62 = arg0;
        func_8012D2A0_ovl3(p, 1, 0x10, 0xE0);
        p->unk40 = -99.0f;
        func_8012D2A0_ovl3(p + 1, 1, 0x10, 0xE0);
        p[1].unk40 = -33.0f;
        for (i = 0; i < 5; i++) {
            D_80104D08[i] = D_80106712[q->unk62 * 5 + i];
        }
        if (arg0 == 0x444) {
            D_80104D08[4] = D_80106712[13];
        }
        D_80104D08[5] = 0;
    } else {
        p = NULL;
        switch (arg0) {
            case -0x442:
                p = &m->unk14[18];
                break;
            case -0x443:
                p = &m->unk14[19];
                break;
            case -0x444:
                p = &m->unk14[20];
                if (D_8015B80C != 4) {
                    D_8015B80C = 1;
                }
                break;
            case -0x440:
                p = &m->unk14[23];
                p->unk4C = p->unk62 - 2;
                p->unk62 = 2;
                bcopy(D_801569A0, D_800A9478.unk128, sizeof(D_801569A0));
                D_800BD930.unk18 = D_8015A932 + 1;
                p = NULL;
                break;
        }
        if (p != NULL) {
            func_8012D2A0_ovl3(p, 4, 0x50, 0xA0);
            list = &m->unk14[23];
            func_8012D2A0_ovl3(list, 1, 0x30, 0xC0);
            list->unk40 = p->unk64->unk0;
            list->unk44 = p->unk64->unk2;
            p = m->unk14;
            flags = (func_80140590_ovl3() == 0) ? 0xA : 2;
            for (i = 0; i < 18; i++, p++) {
                p->unk4A &= ~flags;
            }
            for (; i < 21; i++, p++) {
                p->unk4A &= ~0xA;
            }
            p->unk62 = 0;
            func_8012D2A0_ovl3(p, 4, 0x50, 0xA0);
            p++;
            func_8012D2A0_ovl3(p, 4, 0x50, 0xA0);
        }
    }
}
