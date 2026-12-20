#include "common.h"

void func_800E61FC_ovl1(s32, s32, s32, s32, s32, s32);
void func_80108FB0_ovl2(s32, s32, s32, s32);
s32 func_801098E0_ovl2(s32);
s32 func_80109A34_ovl2(s32);
#ifdef TARGET_PC
/* PC: D_800A957C is the field +0x104 of the record D_800A9478 (port_decls.h, MatchRules), the only variable there. */
extern MatchRules D_800A9478;
#define D_800A957C D_800A9478.unk104
#else
extern s32 D_800A957C;
#endif
extern s32 D_80106620[];
extern s32 D_80106688[];
extern s32 D_801066DC;
extern s32 D_8015CD60[];

void func_80108FF4_ovl2(s32 arg0) {
    s32 i;

    for (i = 0; i < D_801066DC; i++) {
        if (arg0 != 0) {
            D_80106620[i] = -3;
        }
        if (D_80106620[i] >= -2) {
            D_80106688[i] = func_801098E0_ovl2(i + 12);
        } else {
            D_80106688[i] = func_801098E0_ovl2(i);
        }
        func_80108FB0_ovl2(i, i, 0xE2, D_8015CD60[i] | 0xF8);
    }
    if (D_800A957C & 1) {
        for (i = 0; i < 2; i++) {
            if (func_80109A34_ovl2(i) != 0) {
                D_80106688[i + 2] = func_801098E0_ovl2(i + 2);
                D_80106620[i + 2] = -10;
                func_80108FB0_ovl2(i + 2, i + 2, -5, 0);
            }
        }
    }
    func_800E61FC_ovl1(-1, 0, 0x3E8, 0, 0xFF, 0x80);
}
