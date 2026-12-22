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
    u8 padF[0x13];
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
    u8 pad0[0x100];
    s8 unk100;
    s32 unk104;
    u8 pad108[0xA];
    s16 unk112;
    s16 unk114;
} S800A9478;

typedef struct {
    s32 unk0;
    u8 unk4[4];
} S8009ED20;

typedef struct {
    u8 pad0[0xD];
    u8 unkD;
} S800A10E4;

typedef struct {
    u8 pad0[0x2C];
    u8 unk2C;
    u8 unk2D;
    u8 pad2E[8];
} Career;

void func_8010ABD8_ovl3(s32, s32, s32);
void func_8013486C_ovl3(void);
void func_80135728_ovl3(s32);
s32 func_80136784_ovl3(s32);
void func_80109264_ovl3(s32);
#ifdef TARGET_PC
/* PC: the fields of D_800BD4D0 that this file uses lie behind its 0xD0 bytes: D_800BD5A0 (+0xD0), D_800BD5A8 (+0xD8, the 15 teams) are variables of its own. */
extern u8 D_800BD5A0;
extern Team D_800BD5A8[15];
#else
extern S800BD4D0 D_800BD4D0;
#endif
extern S800AA050 D_800AA050;
extern S800A9478 D_800A9478;
extern S8009ED20 D_8009ED20;
extern S800A10E4 D_800A10E4;
extern Career D_80158170[];
#ifdef TARGET_PC
/* PC: D_801595A8 is a place inside the screens D_80158360 (port_decls.h). */
#define D_801595A8 (D_80158360[15])
#else
extern Menu D_801595A8;
#endif
extern s32 D_8014FFAC[];
extern s32 D_800457AC;
extern s16 D_801581B4;
extern s16 D_8015832C;

s32 func_8013AA48_ovl3(s32 arg0) {
#ifdef TARGET_PC
    /* PC: the fields behind D_800BD4D0's 0xD0 bytes are variables of their own (see above). */
    Team *t = &D_800BD5A8[arg0];
#else
    Team *t = &D_800BD4D0.unkD8[arg0];
#endif
    s32 i;

    if (D_801595A8.unkA == 2) {
        D_800AA050.unk34 = t->unk0;
        D_800A9478.unk100 = 2;
        D_800A9478.unk104 = D_8014FFAC[t->unkE];
        if (t->unkE == 2) {
            D_800A9478.unk112 = D_800A9478.unk114 = 0x28;
            D_800457AC = 0x28;
            D_8009ED20.unk4[0] = D_8009ED20.unk4[1] = D_8009ED20.unk4[2] = D_8009ED20.unk4[3] = 0;
            for (i = 0; i < 4; i++) {
                func_8010ABD8_ovl3(i, t->unk2[i], t->unkA[i]);
            }
            func_8013486C_ovl3();
        }
        func_80135728_ovl3(1);
        func_80136784_ovl3(1);
#ifdef TARGET_PC
        /* PC: as above. */
        D_800A10E4.unkD = D_800BD5A0 = D_80158170[D_800AA050.unk38].unk2C;
#else
        D_800A10E4.unkD = D_800BD4D0.unkD0 = D_80158170[D_800AA050.unk38].unk2C;
#endif
        return 0x15;
    }
    D_800A9478.unk100 = 2;
    D_801581B4 = D_8015832C;
    func_80109264_ovl3(D_801595A8.unkA);
    D_800AA050.unk34 = -1;
    return 7;
}
