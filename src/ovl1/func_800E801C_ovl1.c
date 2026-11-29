#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Unk800F6708;

s32 func_800E7F70_ovl1(s32);
extern Unk800F6708 D_800F6708[];
extern u8 D_801056B8[];
extern s32 D_80106484;

s32 func_800E801C_ovl1(s32 arg0) {
    s32 pad[1];
    s32 i;

    D_80106484 = 0;
    for (i = 0; i < D_800F6708[arg0].unk1; i++) {
        if (func_800E7F70_ovl1(D_800F6708[arg0].unk0 + i) != 0) {
            D_801056B8[D_80106484] = i;
            D_80106484++;
        }
    }
    return D_80106484;
}
