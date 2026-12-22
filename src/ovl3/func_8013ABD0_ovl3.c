#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3 and D_8015832C_ovl3 (they lie where overlay 2
 * has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_8015832C D_8015832C_ovl3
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
    s16 unk52;
    s16 unk54;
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

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 pad3[9];
} Slot;

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[0x20];
    Slot unk128[50];
} Game;

typedef struct {
    s8 unk0;
    s16 unk2[4];
    u8 unkA[4];
    u8 unkE;
    u8 unkF[0x13];
} Team;

typedef struct {
    u8 pad0[0xD8];
    Team unkD8[15];
} S800BD4D0;

#ifdef TARGET_PC
/* PC: the twelve bytes at +0x70 of D_800A9FD4 are port_decls.h's D_800AA044 (u8 [12]), a variable of its own;
 * this view of them keeps the N64 names of the fields (below). */
typedef struct {
    u8 unk70[12];
} S800AA044;
#else
typedef struct {
    u8 pad0[0x70];
    u8 unk70[12];
} S800A9FD4;
#endif

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
    s8 unk38;
} S800AA050;

typedef struct {
    u8 pad0[0x2C];
    u8 unk2C;
    u8 unk2D;
    u8 pad2E[8];
} Career;

void bcopy(void *, void *, s32);
s32 func_801391B0_ovl3(s32);
void func_8012EC60_ovl3(s32);
extern Game D_800A9478;
#ifdef TARGET_PC
/* PC: the fields of D_800BD4D0 that this file uses lie behind its 0xD0 bytes: D_800BD5A8 (+0xD8, the 15 teams) is a variable of its own. */
extern Team D_800BD5A8[15];
#else
extern S800BD4D0 D_800BD4D0;
#endif
#ifdef TARGET_PC
/* PC: the view of D_800AA044's twelve bytes (above). */
#define D_800A9FD4 (*(S800AA044 *)D_800AA044)
#else
extern S800A9FD4 D_800A9FD4;
#endif
extern S800AA050 D_800AA050;
extern Career D_80158170[];
#ifdef TARGET_PC
/* PC: D_801595A8 is a place inside the screens D_80158360 (port_decls.h). */
#define D_801595A8 (D_80158360[15])
#else
extern Menu D_801595A8;
#endif
extern s8 D_80156C48[];
extern s8 D_800A5710;
extern s16 D_8015832C;
extern s16 D_801581B4;

s32 func_8013ABD0_ovl3(void) {
    Part *p = &D_801595A8.unk14[6];
#ifdef TARGET_PC
    /* PC: the fields behind D_800BD4D0's 0xD0 bytes are variables of their own (see above). */
    Team *t = &D_800BD5A8[D_800A5710];
#else
    Team *t = &D_800BD4D0.unkD8[D_800A5710];
#endif
    s32 count;
    s32 i;

    bcopy(D_800A9FD4.unk70, t->unkF, 12);
    for (i = 0; i < 4; i++) {
        if (D_800A9478.unk128[i].unk0 < 0) {
            t->unk2[i] = 0;
            t->unkA[i] = 0;
        } else {
            t->unk2[i] = D_800A9478.unk128[i].unk0;
            t->unkA[i] = D_800A9478.unk128[i].unk2;
        }
    }
    t->unk0 = D_800AA050.unk34;
    if (D_800A9478.unk104 & 1) {
        if (D_800A9478.unk104 & 0x40) {
            t->unkE = 6;
        } else if (D_800A9478.unk104 & 0x80) {
            t->unkE = 10;
        } else if (D_800A9478.unk104 & 0x100) {
            t->unkE = 13;
        } else {
            t->unkE = 0;
        }
    } else if (D_800A9478.unk104 & 2) {
        if (D_800A9478.unk104 & 0x40) {
            t->unkE = 7;
        } else if (D_800A9478.unk104 & 0x100) {
            t->unkE = 14;
        } else {
            t->unkE = 1;
        }
    } else if (D_800A9478.unk104 & 4) {
        if (D_800A9478.unk104 & 0x40) {
            t->unkE = 8;
        } else if (D_800A9478.unk104 & 0x80) {
            t->unkE = 11;
        } else if (D_800A9478.unk104 & 0x100) {
            t->unkE = 15;
        } else {
            t->unkE = 3;
        }
    } else if (D_800A9478.unk104 & 8) {
        if (D_800A9478.unk104 & 0x40) {
            t->unkE = 9;
        } else if (D_800A9478.unk104 & 0x80) {
            t->unkE = 12;
        } else if (D_800A9478.unk104 & 0x100) {
            t->unkE = 16;
        } else {
            t->unkE = 4;
        }
    } else if (D_800A9478.unk104 & 0x10) {
        t->unkE = 5;
    } else {
        t->unkE = 2;
    }
    D_80156C48[D_800A5710] = 1;
    func_801391B0_ovl3(p->unk74);
    count = 0;
    for (i = 0; i < D_80158170[D_800AA050.unk38].unk2D; i++) {
        count += D_80156C48[i] != 0;
    }
    if (count >= D_80158170[D_800AA050.unk38].unk2D) {
        func_8012EC60_ovl3(0x505);
        D_801595A8.unk4 = 9;
    } else {
        func_8012EC60_ovl3(0x104);
    }
    D_8015832C = D_801581B4 - 1;
    return 0xF;
}
