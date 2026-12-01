#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s32 unk8;
} Glyph;

void func_800E4504_ovl1(u8, Glyph *);

s32 func_8013B034_ovl3(s32 arg0, u8 *arg1) {
    Glyph g;
    s32 w = 0;

    while (*arg1 != 0) {
        func_800E4504_ovl1(*arg1, &g);
        w += g.unk6;
        arg1++;
    }
    return -(w >= arg0);
}
