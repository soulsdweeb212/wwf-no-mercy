#include "common.h"

typedef struct S800A9478 {
    char pad0[0x104];
    s32 unk104;
} S800A9478;

extern S800A9478 D_800A9478;
extern s32 D_80106370;
#ifndef TARGET_PC /* on PC, these are entries of D_80106450[4] and D_80106620[4] (port_decls.h) */
extern s32 D_80106454;
extern s32 D_80106620;
extern s32 D_80106624;
#else
#define D_80106454 D_80106450[1]
#define D_80106624 D_80106620[1]
#endif
extern s32 D_801066DC;
extern s32 D_80133B94;
extern s32 D_8015CD60[];

void func_800E61FC_ovl1(s32, s32, s32, s32, s32, s32);
void func_801089E8_ovl2(s32);
void func_80108E0C_ovl2(s32, s32, s32);

void func_80108E28_ovl2(s32 flags) {
    s32 n;

    if ((D_800A9478.unk104 & 2) || (flags & 1)) {
        n = D_80133B94 + 1;
    } else {
        n = D_80133B94 + 2;
    }
    if (D_80106370 > 0) {
        func_80108E0C_ovl2(0, D_80133B94, flags | D_8015CD60[D_80133B94]);
        func_80108E0C_ovl2(1, n, flags | D_8015CD60[n]);
        if (!(D_80106454 & 0x100)) {
            func_801089E8_ovl2(0x10);
#ifdef TARGET_PC
            /* PC: D_80106620 is the array's first entry (port_decls.h). */
            if (D_80106624 < D_80106620[0]) {
                D_801066DC = D_80106620[0];
            } else {
                D_801066DC = D_80106624;
            }
#else
            if (D_80106624 < D_80106620) {
                D_801066DC = D_80106620;
            } else {
                D_801066DC = D_80106624;
            }
#endif
        } else {
            func_801089E8_ovl2(0);
#ifdef TARGET_PC
            /* PC: as above. */
            D_801066DC = D_80106620[0];
#else
            D_801066DC = D_80106620;
#endif
        }
    } else {
        func_80108E0C_ovl2(0, D_80133B94, (flags & ~3) | D_8015CD60[D_80133B94]);
        if (D_80106370 != 0) {
            func_80108E0C_ovl2(1, n, flags);
        }
        func_801089E8_ovl2(0);
#ifdef TARGET_PC
        /* PC: as above. */
        D_801066DC = D_80106620[0];
#else
        D_801066DC = D_80106620;
#endif
    }
    func_800E61FC_ovl1(-1, 0, 0x3E8, 0, 0xFF, 0x80);
}
