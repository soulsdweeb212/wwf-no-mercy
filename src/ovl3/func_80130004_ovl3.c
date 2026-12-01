#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Row;

extern u8 D_801500F8[];
extern Row D_8015010C[];

Row *func_80130004_ovl3(s32 arg0, s32 arg1) {
    return &D_8015010C[D_801500F8[arg0] + arg1];
}
