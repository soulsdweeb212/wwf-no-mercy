#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens and entries are port_decls.h's MenuScreen and MenuEntry. */
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    s8 unk4C;
    u8 pad4D[0x13];
    u16 unk60;
    u16 unk62;
    u8 pad64[0x24];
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
    u8 pad0[0x1290];
    s8 unk1290;
} S800A4480;

typedef struct {
    s8 unk0;
    s16 unk2[4];
    u8 unkA[0x14];
    u8 unk1E;
    u8 unk1F;
    u16 unk20;
} Team;

typedef struct {
    u8 pad0[0xD8];
    Team unkD8[15];
} S800BD4D0;

s32 func_801391B0_ovl3(s32);
void func_8012EC60_ovl3(s32);
#ifdef TARGET_PC
/* PC: D_801595A8 is a place inside the screens D_80158360 (port_decls.h). */
#define D_801595A8 (D_80158360[15])
#else
extern Menu D_801595A8;
#endif
#ifdef TARGET_PC
/* PC: the only field of D_800A4480 that this file uses, the s8 at +0x1290, is D_800A5710, a variable of its own. */
extern s8 D_800A5710;
#else
extern S800A4480 D_800A4480;
#endif
#ifdef TARGET_PC
/* PC: the fields of D_800BD4D0 that this file uses lie behind its 0xD0 bytes: D_800BD5A8 (+0xD8, the 15 teams) is a variable of its own. */
extern Team D_800BD5A8[15];
#else
extern S800BD4D0 D_800BD4D0;
#endif
typedef struct {
    u8 pad0[0x2D];
    u8 unk2D;
    u8 pad2E[8];
} Career;

extern Career D_80158170[];

void func_80139608_ovl3(void) {
    Part *p = &D_801595A8.unk14[6];
    s32 n = func_801391B0_ovl3(-2);

#ifdef TARGET_PC
    /* PC: the fields behind D_800BD4D0's 0xD0 bytes are variables of their own (see above). */
    if (D_800BD5A8[n].unk1E != 0) {
#else
    if (D_800BD4D0.unkD8[n].unk1E != 0) {
#endif
        func_8012EC60_ovl3(0xB);
        p->unk4C = -1;
        p->unk4A |= 8;
        D_801595A8.unk4 = 9;
#ifdef TARGET_PC
        /* PC: the s8 at +0x1290 of D_800A4480 is D_800A5710, a variable of its own. */
        D_800A5710 = D_80158170[0].unk2D - 1;
#else
        D_800A4480.unk1290 = D_80158170[0].unk2D - 1;
#endif
#ifdef TARGET_PC
    /* PC: as above. */
    } else if (D_800BD5A8[n].unk0 >= 0) {
#else
    } else if (D_800BD4D0.unkD8[n].unk0 >= 0) {
#endif
        func_8012EC60_ovl3(0xE);
        D_801595A8.unk4 = 9;
    } else {
        func_8012EC60_ovl3(0xC);
    }
}
