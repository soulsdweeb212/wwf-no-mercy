#include "common.h"

void func_80018220(s16);
extern s32 D_800A957C;
extern u8 D_80125808[];

void func_8010AD20_ovl2(s32 arg0) {
    if (!(D_800A957C & 1)) {
        if (D_800A957C & 2) {
            arg0 += 2;
        } else {
            arg0 += 6;
        }
    }
    if (arg0 >= 0) {
        u8 v = D_80125808[arg0];

        if (v != 0xB3) {
            func_80018220(v);
        }
    }
}
