#include "common.h"

void func_80017568(s32);
void func_80109BAC_ovl2(void);
s32 func_80109F88_ovl2(s32, s32);
extern s32 D_8009ED18;
extern s32 D_8009ED1C;
extern s16 D_8009EDD4;
extern s32 D_800A10D4;
extern s32 D_800A872C;
extern s32 D_800A93C4;
extern s32 D_800A9418;
#ifdef TARGET_PC
/* PC: D_800AA084 is the s32 at +0x34 of overlay 4's D_800AA050, the only variable there (docs/port.md, "Names inside
 * other objects"). */
extern s32 D_800AA050[];
#define D_800AA084 D_800AA050[0x34 / 4]
#else
extern s32 D_800AA084;
#endif
extern s32 D_801056CC;
#ifdef TARGET_PC
/* PC: overlay 5 writes four s32s from D_801056E0 (its scene's unk4C0, func_80107200_ovl5), so D_801056E0 is one
 * object of 0x10 bytes and D_801056EC is its fourth (pc_rules 3.8). */
extern s32 D_801056E0[4];
#define D_801056EC (D_801056E0[3])
#else
extern s32 D_801056E0;
extern s32 D_801056EC;
#endif
extern s32 D_80105814;
extern s32 D_80106138;
extern s32 D_80106260;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_801064B0[4]; the other three are its entries 1 to 3 */
extern s32 D_801064B0;
extern s32 D_801064B4;
extern s32 D_801064B8;
extern s32 D_801064BC;
#else
#define D_801064B4 D_801064B0[1]
#define D_801064B8 D_801064B0[2]
#define D_801064BC D_801064B0[3]
#endif
extern s32 D_80133B8C;
extern s32 D_80133B90;

/* func_8010A860_ovl2 - name: resetOpeningState()
 *
 * Clears overlay 2's screen state: no wrestlers (D_801064B0 to D_801064BC, D_801056E0 and D_80105814 = -1), the
 * screen's frame counter D_8009ED18, the dialog state (D_800A10D4, D_800A9418, D_800A93C4), D_80106138, D_80106260,
 * D_80133B8C and D_80133B90; sets D_801056CC to 0xFF and D_801056EC to -1; picks the first screen (0x2C when
 * D_800AA084 is 0 or more, else startScreen(2, 0), func_80109F88_ovl2); then calls func_80109BAC_ovl2, sets
 * D_8009EDD4 to 1, calls func_80017568(0) and sets D_8009ED1C to 1.
 */
void func_8010A860_ovl2(void) {
    D_801056CC = 0xFF;
#ifdef TARGET_PC
    /* PC: D_801064B0 is the array's first entry (port_decls.h), D_801056E0 the first s32 of its 0x10 bytes (above). */
    D_80105814 = D_801056E0[0] = D_801064B0[0] = D_801064B4 = D_801064B8 = D_801064BC = -1;
#else
    D_80105814 = D_801056E0 = D_801064B0 = D_801064B4 = D_801064B8 = D_801064BC = -1;
#endif
    D_80106138 = 0;
    D_8009ED18 = 0;
    D_800A10D4 = 0;
    D_800A9418 = 0;
    D_800A93C4 = 0;
    if (D_800AA084 >= 0) {
        D_800A872C = 0x2C;
    } else {
        D_800A872C = func_80109F88_ovl2(2, 0);
    }
    D_80106260 = 0;
    D_801056EC = -1;
    D_80133B8C = 0;
    D_80133B90 = 0;
    func_80109BAC_ovl2();
    D_8009EDD4 = 1;
    func_80017568(0);
    D_8009ED1C = 1;
}
