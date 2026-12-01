#include "common.h"

typedef struct {
    s32 min;
    s32 max;
} Range;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Box;

s32 func_800DF3BC_ovl1(s32, s32);
void func_8000A3B8(s32 *);
s32 func_8011CD58_ovl3(s32, Range *, s32);
s32 func_8011CDF8_ovl3(s32, Range *, s32);
void func_800DAC40_ovl1(s32, Range *, Range *);
void func_8011CE80_ovl3(s32 *, s32, Range *, Range *, s32, s32);

void func_80122978_ovl3(s32 *arg0, s32 arg1, Box *arg2, s32 arg3, s32 arg4, s32 arg5) {
    Range x;
    Range y;
    s32 g;
    s32 tex;
    s32 w;

    g = *arg0;
    tex = func_800DF3BC_ovl1(arg3, arg4 & 0xFFF0);
    if (tex != 0) {
        func_8000A3B8(&g);
        x.min = arg2->unk0;
        y.min = arg2->unk2;
        x.max = arg2->unk8;
        y.max = arg2->unkA;
        w = arg2->unkC;
        if (w == 0) {
            w = arg2->unk4;
        }
        if ((arg4 & 0x8004) == 4) {
            w *= 14;
            w /= 24;
        }
        if (arg4 & 1) {
            w = func_8011CD58_ovl3(tex, &x, w);
        } else if (arg4 & 2) {
            w = func_8011CDF8_ovl3(tex, &x, w);
        }
        func_800DAC40_ovl1(arg5, &x, &y);
        func_8011CE80_ovl3(&g, tex, &x, &y, 0, w);
    }
    *arg0 = g;
}
