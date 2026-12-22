#include "common.h"

s32 func_8010B254_ovl3(s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8010B428_ovl3 */
s32 func_8010B428_ovl3(s32, u16, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_801056A8[4] */
extern s32 D_801056A8;
#endif
extern s32 D_801056E0;
#ifdef TARGET_PC
/* PC: port_decls.h declares D_801056A8[4], D_80106450[4] and D_801064B0[4] (one entry for each wrestler); the N64's
 * names of entries 1 to 3 reach them through the arrays (pc_rules 3.8), and entry 0 is written [0] below. */
#define D_801064B4 D_801064B0[1]
#define D_801064B8 D_801064B0[2]
#define D_801064BC D_801064B0[3]
#else
extern s32 D_80106450;
extern s32 D_801064B0;
extern s32 D_801064B4;
extern s32 D_801064B8;
extern s32 D_801064BC;
#endif
extern s32 D_801066DC;
#ifdef TARGET_PC
/* PC: overlay 2 uses 0x8015A932 for memory of its own (inside its frame bank D_8015A750); this file means overlay 3's
 * memory, which it reaches only beside overlay 3, the menus, whose function it calls: +0xA of overlay 3's menu screen
 * 31 (D_80158360_ovl3, MenuScreen; pc_rules 3.8 and 3.9). */
#define D_8015A932 (D_80158360_ovl3[31].unkA)
#else
extern u16 D_8015A932;
#endif

/* func_800E9CA0_ovl1 - name: placeScreenWrestlers()
 *
 * Sets the wrestlers of the screen's four slots (D_801064B0 to D_801064BC) and D_801056E0 to -13; then, when
 * D_801056A8 is set, puts into slot 0 the wrestler of entry D_8015A932 of the table at D_800A9478 + 0x128
 * (func_8010B428_ovl3), and, when D_80106450 is set, the wrestler 0xA01 into slot 1 with costume 3 and, with bit
 * 0x800 of D_801066DC, into slot 2 with costume 2 (func_8010B254_ovl3).
 *
 * Worth knowing:
 *   - The C names each of the four slots on its own; func_800E6EBC_ovl1 steps through D_801064B0 as an array.
 *   - func_8010B254_ovl3 writes a slot's wrestler (D_801064B0) and costume and flags (D_80106660); it is reached
 *     only while overlay 3 is loaded.
 *   - What -13 stands for is not known; placeEntrantsOnScreen (func_800E9D48_ovl1) uses -7 the same way.
 */
void func_800E9CA0_ovl1(void) {
    D_801064BC = -0xD;
    D_801064B8 = -0xD;
    D_801064B4 = -0xD;
#ifdef TARGET_PC /* PC: D_801064B0, D_801056A8 and D_80106450 are arrays of 4: their entry 0 by index */
    D_801064B0[0] = -0xD;
    D_801056E0 = -0xD;
    if (D_801056A8[0] != 0) {
        func_8010B428_ovl3(0, D_8015A932, 0, 6);
        if (D_80106450[0] != 0) {
            func_8010B254_ovl3(1, 0xA01, 3, 6);
            if (D_801066DC & 0x800) {
                func_8010B254_ovl3(2, 0xA01, 2, 6);
            }
        }
    }
#else
    D_801064B0 = -0xD;
    D_801056E0 = -0xD;
    if (D_801056A8 != 0) {
        func_8010B428_ovl3(0, D_8015A932, 0, 6);
        if (D_80106450 != 0) {
            func_8010B254_ovl3(1, 0xA01, 3, 6);
            if (D_801066DC & 0x800) {
                func_8010B254_ovl3(2, 0xA01, 2, 6);
            }
        }
    }
#endif
}
