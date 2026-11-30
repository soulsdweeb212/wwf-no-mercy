#include "common.h"

typedef struct {
    s16 unk0;
    u16 unk2;
    u16 unk4;
} Unk80125988;

extern s32 D_80097EC0;
extern u8 D_80097FBE[];
extern u8 D_8009FDF1;
extern s32 D_800A10D4;
extern s32 D_800A10EC;
extern s32 D_800A4038[];
extern s32 D_800A6028[];
extern s32 D_800A93C4;
extern s16 D_80125988[];
extern s16 D_80133C40;
extern s16 D_80133C88;
extern s16 D_80133C9E;

s32 func_8010CD18_ovl2(void) {
    s32 k;
    s32 i;

    if (D_80097EC0 & 0x14000) {
        return 0;
    }
    if (D_8009FDF1 >= 10) {
        return 0;
    }
    if (D_800A10EC & 1) {
        k = 0;
    } else if (D_800A10EC & 2) {
        k = 1;
    } else if (D_800A10EC & 4) {
        k = 2;
    } else if (D_800A10EC & 8) {
        k = 4;
    } else {
        return 0;
    }
    if (D_800A6028[k] != 0) {
        for (i = 0; i < 6; i++) {
            if (D_80125988[i * 3] == D_800A4038[k]) {
                break;
            }
        }
        if (i < 6) {
            D_800A93C4 = k;
            D_800A10D4 = 0;
            D_80133C40 = D_80125988[i * 3 + 1];
            D_80133C88 = D_80125988[i * 3 + 2];
            D_80133C9E = D_80097FBE[k * 8];
            return 0x2D;
        }
    }
    return 0;
}
