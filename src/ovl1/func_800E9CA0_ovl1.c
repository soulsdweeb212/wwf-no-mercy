#include "common.h"

s32 func_8010B254_ovl3(s32, s32, s32, s32);
s32 func_8010B428_ovl3(s32, u16, s32, s32);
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
extern u16 D_8015A932;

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
