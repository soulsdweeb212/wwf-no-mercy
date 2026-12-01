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
extern Row D_801503A6[];

void func_801396C8_ovl3(void) {
    Career *c = &D_80158170[D_800AA050.unk38];
    s32 max;

    if (D_80158164 >= 0) {
        max = D_801503A6[c->unk2C].unk0;
        c->unk30 += D_801503D8[D_80158164] * max / 100;
        if (c->unk30 == 0) {
            c->unk30 = 1;
        } else if (c->unk30 > max) {
            c->unk30 = max;
        }
    }
}
