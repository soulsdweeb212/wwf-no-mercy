#include "common.h"

void func_8010DC70_ovl2(s32);
void func_8011AB30_ovl2(s32);
void func_8011ABC8_ovl2(s32);
extern s32 D_80097EC0;
extern s32 D_800A10B0;
extern s32 D_80106614;
extern u16 D_80130410[];
extern s8 D_80130468[];
extern u32 D_8014B6AC;
extern s32 D_8014B6B0;

void func_8011ABF0_ovl2(u32 arg0) {
    u16 v = D_80130410[arg0 & 0x7F];

    if (D_8014B6B0 != v) {
        D_8014B6B0 = v;
        if (v != 0) {
            if (v & 0x80) {
                D_80097EC0 = 0x10000;
            } else {
                D_80097EC0 = 0;
            }
        }
        func_8010DC70_ovl2(v & 0x7F);
    }
    D_8014B6AC = arg0;
    if (!(arg0 & 0x8000)) {
        func_8011AB30_ovl2((arg0 >> 8) & 3);
        func_8011ABC8_ovl2(D_80130468[(arg0 >> 12) & 3]);
        if (!(D_800A10B0 & 4)) {
            D_80106614 = 0;
        }
    }
}
