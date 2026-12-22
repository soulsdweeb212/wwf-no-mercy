#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3, D_801581E8_ovl3 and D_8015B9E0_ovl3 (they lie
 * where overlay 2 has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_801581E8 D_801581E8_ovl3
#define D_8015B9E0 D_8015B9E0_ovl3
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
    s8 unk0;
    s16 unk2[4];
    u8 unkA[4];
    u8 unkE;
    u8 padF[0xF];
    u8 unk1E;
    u8 pad1F[3];
} Team;

typedef struct {
    u8 pad0[0xD0];
    u8 unkD0;
    s8 unkD1;
    u8 padD2[6];
    Team unkD8[15];
} S800BD4D0;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
    s8 unk38;
} S800AA050;

typedef struct {
    u8 unk0;
    u8 pad1[0x35];
} Career;

void bzero(void *, s32);
void func_800E430C_ovl1(Career *);
s32 func_801391B0_ovl3(s32);
void func_8012EC60_ovl3(s32);
void func_80139C28_ovl3(s32);
void func_8010791C_ovl3(Part *, s32);
#ifdef TARGET_PC
/* PC: the fields of D_800BD4D0 that this file uses lie behind its 0xD0 bytes: D_800BD5A8 (+0xD8, the 15 teams) is a variable of its own. */
extern Team D_800BD5A8[15];
#else
extern S800BD4D0 D_800BD4D0;
#endif
extern S800AA050 D_800AA050;
extern Career D_80158170[];
#ifdef TARGET_PC
/* PC: D_801595A8 is a place inside the screens D_80158360 (port_decls.h). */
#define D_801595A8 (D_80158360[15])
#else
extern Menu D_801595A8;
#endif
extern s8 D_800A5710;
extern u8 D_80156C48[15];
extern s32 D_8015B9E0;
extern s8 D_801581E8;

s32 func_801392F0_ovl3(void) {
    Menu *m = &D_801595A8;
    Part *p;
    Part *r;
    s32 i;

    D_800A5710 = 0;
    D_800AA050.unk38 = 0;
    m->unkA = 0;
    for (i = 0; i < 15; i++) {
        D_80156C48[i] = 0;
    }
#ifdef TARGET_PC
    /* PC: the fields behind D_800BD4D0's 0xD0 bytes are variables of their own (see above). */
    bzero(D_800BD5A8, sizeof(D_800BD5A8));
#else
    bzero(D_800BD4D0.unkD8, sizeof(D_800BD4D0.unkD8));
#endif
    func_800E430C_ovl1(D_80158170);
    p = m->unk14;
    if (D_80158170[D_800AA050.unk38].unk0 != 0) {
        m->unkA = 2;
        func_801391B0_ovl3(-2);
        for (i = 0; i < 9; i++, p++) {
            if (i != 6) {
                p->unk4A |= 1;
            }
        }
#ifdef TARGET_PC
        /* PC: as above. */
        func_8012EC60_ovl3((D_800BD5A8[D_800A5710].unk1E != 0) ? 0x102 : 0x101);
#else
        func_8012EC60_ovl3((D_800BD4D0.unkD8[D_800A5710].unk1E != 0) ? 0x102 : 0x101);
#endif
        p = &m->unk14[6];
        p->unk4A &= 0xFFF0;
        p->unk4C = 0;
        D_800A5710 = 0;
        p->unk56 = 0xFF;
        D_8015B9E0 = 0x401;
        D_801595A8.unk4 = 9;
    } else {
        func_80139C28_ovl3(0);
        r = &m->unk14[6];
        for (i = 6; i < 9; r++, i++) {
            func_8010791C_ovl3(r, 1);
            r->unk4A |= 2;
        }
        func_8012EC60_ovl3(0x104);
        D_801595A8.unk4 = 0;
    }
    D_801581E8 = 1;
    return 0xF;
}
