#include "common.h"

extern s16 D_80076264[];
extern s8 D_80076588[];
extern u16 D_80047B8C[];
extern s32 D_800484E4;
extern s32 D_80076280[];
extern s32 D_80076558[];
extern s32 func_8000367C(s32, s32, s32, s32, s32);
extern void func_80027778(s32, s32);

void func_80017148(s16 a, s16 b);

void func_80017160(s16 a, s16 b) {
    if (b < 0x14) {
        D_80076588[a] = b;
    }
}


