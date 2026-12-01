#include "common.h"

typedef struct {
    s16 unk0;
    u16 unk2;
    s16 unk4[4];
} Row;

typedef struct {
    u8 pad0[0xE];
    u8 unkE;
    u8 unkF;
    u8 pad10[4];
    u16 unk14;
} Info;

typedef struct {
    u8 pad0[0x5E];
    u16 unk5E;
    u8 pad60[4];
    Info *unk64;
} Man;

extern Row D_8014BAA0[];

void func_8010791C_ovl3(Man *arg0, s32 arg1) {
    arg0->unk5E = D_8014BAA0[arg0->unk64->unkE].unk2;
    if (arg0->unk64->unk14 & 0x400) {
        arg0->unk5E -= 3;
    }
    arg0->unk5E += arg1;
}
