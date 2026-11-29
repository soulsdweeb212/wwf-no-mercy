#include "common.h"

typedef struct {
    s32 unk0;
    u8 *unk4;
    s32 unk8;
    s32 unkC;
} Entry;

extern Entry D_80105EA8[];
extern u8 *D_80106140;

u8 *func_800DF42C_ovl1(s32 arg0, s32 arg1) {
    if (arg0 == -1) {
        return NULL;
    }
    if (D_80105EA8[arg1].unk0 != arg0) {
        D_80105EA8[arg1].unk0 = arg0;
        D_80105EA8[arg1].unkC |= 1;
        return NULL;
    }
    D_80105EA8[arg1].unk4 = D_80106140;
    if (arg1 != 0) {
        D_80105EA8[arg1].unk4 = D_80106140 + ((arg1-1)*0x3C0+0x3E0);
    }
    return D_80105EA8[arg1].unk4;
}
