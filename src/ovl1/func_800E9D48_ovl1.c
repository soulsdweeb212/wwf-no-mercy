#include "common.h"

void func_800E61FC_ovl1(s32, s32, s32, s32, s32, s32);
void func_8010B468_ovl3(s32, s32, s32, s32);
#ifdef TARGET_PC
/* PC: D_800A957C is the field +0x104 of the record D_800A9478 (port_decls.h, MatchRules), the only variable there. */
extern MatchRules D_800A9478;
#define D_800A957C D_800A9478.unk104
#else
extern s32 D_800A957C;
#endif
extern s32 D_801056E0;
extern s32 D_80106460;
#ifdef TARGET_PC
/* PC: port_decls.h declares D_801064B0[4] (one entry for each wrestler); the N64's names of its entries 1 to 3 reach
 * them through it (pc_rules 3.8), and entry 0 is written [0] below. */
#define D_801064B4 D_801064B0[1]
#define D_801064B8 D_801064B0[2]
#define D_801064BC D_801064B0[3]
#else
extern s32 D_801064B0;
extern s32 D_801064B4;
extern s32 D_801064B8;
extern s32 D_801064BC;
#endif

/* func_800E9D48_ovl1 - name: placeEntrantsOnScreen()
 *
 * Sets the wrestlers of the screen's four slots (D_801064B0 to D_801064BC) and D_801056E0 to -7, calls
 * func_800E61FC_ovl1(-1, 0, 1000, 1000, 0xFF, 0x20), puts the match's entrants 0 and 1 into slots 0 and 1
 * (func_8010B468_ovl3: D_800A4038[i] with costume D_800A8958[i]), and, by the rule flags D_800A957C, entrants 2 and
 * 3 into slots 2 and 3, and sets D_80106460:
 *   - flag 0x80 with 1: entrant 2, 0xC; flag 0x80 without 1: entrants 2 and 3, 0xF with flag 4, else 0x13;
 *   - flag 0x01 or 0x10: none, 0;
 *   - flag 4 or 8: entrant 2, 2 with flag 4, else 5;
 *   - otherwise entrants 2 and 3, 8.
 *
 * Worth knowing:
 *   - D_800A957C is +0x104 of D_800A9478 (the match rules).
 *   - What D_80106460 selects is not known.
 */
void func_800E9D48_ovl1(void) {
    s32 flags;

    D_801064BC = -7;
    D_801064B8 = -7;
    D_801064B4 = -7;
#ifdef TARGET_PC /* PC: D_801064B0 is an array of 4: its entry 0 by index */
    D_801064B0[0] = -7;
#else
    D_801064B0 = -7;
#endif
    D_801056E0 = -7;
    func_800E61FC_ovl1(-1, 0, 0x3E8, 0x3E8, 0xFF, 0x20);
    func_8010B468_ovl3(0, 0, 0, 6);
    func_8010B468_ovl3(1, 1, 0, 6);
    flags = D_800A957C;
    if (flags & 0x80) {
        if (flags & 1) {
            func_8010B468_ovl3(2, 2, 0, 6);
            D_80106460 = 0xC;
        } else {
            func_8010B468_ovl3(2, 2, 0, 6);
            func_8010B468_ovl3(3, 3, 0, 6);
            if (flags & 4) {
                D_80106460 = 0xF;
            } else {
                D_80106460 = 0x13;
            }
        }
    } else if (flags & 0x11) {
        D_80106460 = 0;
    } else if (flags & 0xC) {
        func_8010B468_ovl3(2, 2, 0, 6);
        if (flags & 4) {
            D_80106460 = 2;
        } else {
            D_80106460 = 5;
        }
    } else {
        func_8010B468_ovl3(2, 2, 0, 6);
        func_8010B468_ovl3(3, 3, 0, 6);
        D_80106460 = 8;
    }
}
