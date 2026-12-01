#include "common.h"

typedef struct {
    u16 unk0;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u16 unk6;
} Item;

typedef struct {
    Item unk0[6];
    u16 unk30;
    u16 unk32;
} Src;

typedef struct {
    u8 pad0[0x68];
    Src unk68[7];
} S800A3E48;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
    s8 unk38;
} S800AA050;

extern S800A3E48 D_800A3E48;
extern S800AA050 D_800AA050;
extern Item D_8015B9E8;

Item *func_800E35A8_ovl1(Src *, s32);

s32 func_8013C174_ovl3(s32 arg0) {
    s32 kind;
    Item *p = func_800E35A8_ovl1(&D_800A3E48.unk68[D_800AA050.unk34], arg0 - 1);

    if (kind == 0xC) {
        D_8015B9E8.unk6 = p->unk6;
        if (D_8015B9E8.unk6 < 0x63) {
            D_8015B9E8.unk6++;
        }
        return -1;
    }
    D_8015B9E8.unk6 = 0;
    return 0;
}
