#include "common.h"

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

typedef struct {
    u8 pad0[0x2C];
    u8 unk2C;
    u8 pad2D[3];
    u16 unk30;
    u8 pad32[2];
    u8 unk34;
    u8 unk35;
} Career;

void bzero(void *, s32);
void func_800E4218_ovl1(Career *);
#ifdef TARGET_PC
/* PC: the fields of D_800BD4D0 that this file uses lie behind its 0xD0 bytes: D_800BD5A8 (+0xD8, the 15 teams) is a variable of its own. */
extern Team D_800BD5A8[15];
#else
extern S800BD4D0 D_800BD4D0;
#endif
extern Career D_80158170[];

void func_8013922C_ovl3(s32 arg0) {
    Team *t;
    s32 i;

    bzero(&D_80158170[arg0], sizeof(Career));
#ifdef TARGET_PC
    /* PC: the fields behind D_800BD4D0's 0xD0 bytes are variables of their own (see above). */
    t = D_800BD5A8;
    D_80158170[arg0].unk2C = 0xFF;
    D_80158170[arg0].unk34 = 0xFF;
    bzero(t, sizeof(D_800BD5A8));
#else
    t = D_800BD4D0.unkD8;
    D_80158170[arg0].unk2C = 0xFF;
    D_80158170[arg0].unk34 = 0xFF;
    bzero(t, sizeof(D_800BD4D0.unkD8));
#endif
    for (i = 0; i < 15; i++, t++) {
        t->unk0 = -1;
    }
    func_800E4218_ovl1(&D_80158170[arg0]);
}
