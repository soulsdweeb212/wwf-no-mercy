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

/* func_80108FF4_ovl2 - name: setUpSlotWrestlers(reset)
 *
 * For each i below D_801066DC: with reset, sets wrestler i's walk step D_80106620[i] to -3; then sets D_80106688[i]
 * by the kind of match (pointForRules, func_801098E0_ovl2, of i + 12 when the walk step is -2 or more, else of i)
 * and puts entrant i into slot i with animation 0xE2 and the flags D_8015CD60[i] | 0xF8 (func_80108FB0_ovl2). With
 * the rules' flag 1 (D_800A957C), for i 0 and 1 whose entrant i + 2 is entrant i's partner (func_80109A34_ovl2),
 * D_80106688[i + 2] gets pointForRules(i + 2), the walk step becomes -10, and entrant i + 2 goes into slot i + 2
 * with animation -5 and no flags. Ends with func_800E61FC_ovl1(-1, 0, 1000, 0, 0xFF, 0x80).
 *
 * Worth knowing:
 *   - func_80108FB0_ovl2 is setSlotFromEntrant (func_80108970_ovl2) plus the animation into D_80104CD8[slot].
 *   - func_80109A34_ovl2 compares entrant i + 2's id and costume with func_8000AD94 of entrant i's id (fields 0x22
 *     and 0x26); "partner" is inferred.
 *   - What D_80106688 holds is not known; that D_801066DC is here a count of wrestlers is inferred.
 */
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
