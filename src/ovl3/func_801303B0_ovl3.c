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
    u16 unk0;
    u8 unk2;
    u8 unk3;
    u8 pad4[8];
} Slot;

typedef struct {
    u8 pad0[0x100];
    s8 unk100;
    u8 pad101[3];
    s32 unk104;
    s16 unk108;
    s16 unk10A;
    s16 unk10C;
    s16 unk10E;
    s16 unk110;
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
    s16 unk11A;
    s16 unk11C;
    s16 unk11E;
    s16 unk120;
    u8 pad122[6];
    Slot unk128[50];
    u8 unk380[16];
    u8 unk390[16];
} Game;

extern Game D_800A9478;

#ifdef TARGET_PC
/* PC: D_80158F90 is a place inside the screens D_80158360 (port_decls.h). */
#define D_80158F90 (D_80158360[10])
#else
extern Menu D_80158F90;
#endif

void func_8010791C_ovl3(Part *, s32);

void func_801303B0_ovl3(void) {
    Menu *m = &D_80158F90;
    Part *p = m->unk14;
    s32 i;
    s32 j;
    s32 k;
    s32 n;

    D_800A9478.unk11A = D_800A9478.unk11C = 0;
    p->unk60 = 0x1100;
    p->unk40 = 0;
    p->unk44 = 0;
    p[17].unk4A |= 1;
    p[18].unk4A |= 1;
    p[19].unk4A |= 1;
    p = &m->unk14[1];
    for (i = 0; i < 2; i++) {
        if (i != 0) {
            j = 5;
            n = D_800A9478.unk114 + 5;
        } else {
            k = 1;
            n = D_800A9478.unk112;
            j = 0;
        }
        for (; j < n; k++, p++, j++) {
            p->unk5A = 0;
            p->unk5C = 0x400;
            p->unk4A &= 0xFFF0;
            func_8010791C_ovl3(p, 0);
            if (i == 0) {
                p->unk60 = j + 0x1320;
            } else {
                p->unk60 = j + 0x13A0;
            }
            p->unk40 = (i * 3 - 1.5) * 52.0;
            p->unk44 = (j % 5 - 0.5) * 21.0;
        }
        if (i != 0) {
            n = 17;
        } else {
            n = 6;
        }
        for (; k < n; k++, p++) {
            p->unk4A |= 1;
            p->unk60 = 0;
        }
    }
}
