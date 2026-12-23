#include "common.h"

typedef struct {
    u8 pad0[0x38];
    s8 unk38;
} S800AA050;

typedef struct {
    u8 pad0[0x2C];
    u8 unk2C;
    u8 pad2D[3];
    u16 unk30;
    u8 pad32[4];
} Career;

typedef struct {
    u16 unk0;
    u8 pad2[0xA];
} Row;

extern S800AA050 D_800AA050;
extern Career D_80158170[];
extern s32 D_80158164;
extern s8 D_801503D8[];
#ifdef TARGET_PC
/* PC: as below, D_8015039C holds the rows that the N64 names D_801503A6 here */
extern u16 D_8015039C[][6];
#else
extern Row D_801503A6[];
#endif

void func_801396C8_ovl3(void) {
    Career *c = &D_80158170[D_800AA050.unk38];
    s32 max;

    if (D_80158164 >= 0) {
#ifdef TARGET_PC
        /* PC: D_801503A6 is the u16 +0xA of each 12-byte row of the table D_8015039C, the one variable there
         * (pc_rules 3.8): row r's D_801503A6 is D_8015039C[r][5]. */
        max = D_8015039C[c->unk2C][5];
#else
        max = D_801503A6[c->unk2C].unk0;
#endif
        c->unk30 += D_801503D8[D_80158164] * max / 100;
        if (c->unk30 == 0) {
            c->unk30 = 1;
        } else if (c->unk30 > max) {
            c->unk30 = max;
        }
    }
}
