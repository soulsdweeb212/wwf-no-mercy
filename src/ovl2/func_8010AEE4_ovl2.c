#include "common.h"

void func_80017568(s32);
void func_8001E7A4(s32);
void func_800DA494_ovl1(void);
s32 func_800E1DA8_ovl1(s32, s32);
void func_800E430C_ovl1(void *);
void func_8011B674_ovl2(void);
void func_8011E304_ovl2(s32, s32, s32, s32);
void func_8011E3AC_ovl2(s32, s32);
extern s32 D_80097EC0;
extern s32 D_8009ED18;
extern s32 D_800A93C4;
extern s32 D_800A9418;
#ifdef TARGET_PC
/* PC: the names below are places inside larger objects, the only variables there (docs/port.md, "Names inside other
 * objects"): D_800A958A and D_800A958C are the fields +0x112 and +0x114 of the record D_800A9478 (port_decls.h,
 * MatchRules), D_800AA084 the s32 at +0x34 of overlay 4's D_800AA050. */
extern MatchRules D_800A9478;
#define D_800A958A D_800A9478.unk112
#define D_800A958C D_800A9478.unk114
extern s32 D_800AA050[];
#define D_800AA084 D_800AA050[0x34 / 4]
#else
extern s16 D_800A958A;
extern s16 D_800A958C;
extern s32 D_800AA084;
#endif
extern u8 D_800BD5A0;
extern s32 D_800F5510;
extern s32 D_80106370;
extern s32 D_80106470;
extern s32 D_80106518;
extern s32 D_80106610;
extern s32 D_80106614;
extern s32 D_80133B84;
extern s32 D_80133BA0;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80133BE8[0x36] */
extern u8 D_80133BE8[];
#endif

/* func_8010AEE4_ovl2 - name: setUpScreen23()
 *
 * Sets up screen 0x23 (runMatchScreen, func_8010B778_ovl2, calls it there) by D_800A9418: first clears D_800F5510,
 * D_80106614, the frame counter D_8009ED18, the run record's flags D_80097EC0, D_80106610, D_80133B84, D_80106470 and
 * D_80133BA0; then:
 *   - 9: D_80106614 = 0xFF, the scene's light to 0 (func_8011E3AC_ovl2(0, 0)), D_80106610 = 1;
 *   - 3 and 4: D_80133B84 = 0x29 or 8, the saved texts into D_80133BE8 (loadBlock6E60, func_800E430C_ovl1), the
 *     scene's light to 0x80 (func_8011E304_ovl2) and the camera path from point 2 to 0x24 (func_800E1DA8_ovl1);
 *   - 7 and 8: the light to 0x80 and the camera path 2 to 0xD;
 *   - 2: a camera path by the slot D_800A93C4 and by D_800A958A (slot 0) or D_800A958C (other slots): 2 to 0x24 for
 *     slot 2 and for other values, 0x24 to 0xE for 5 (also D_80106370 = 0), 0x24 to 0x13 for 4; D_80106614 = 0x1FF;
 *   - 0: D_80133B84 = 9, D_80133BA0 = 0x100 when the champion slot D_800AA084 is 0 or more, the camera path 2 to
 *     0x24, D_80106614 = 0x1FF;
 *   - 1, 5 and 6: nothing.
 * Then, for 1, 5, 6 and any other value, D_80106518 = D_800BD5A0 and func_8001E7A4(0); for the rest D_80106518 = 0
 * and func_8001E7A4(1). Calls func_80017568(0) for all but 9, and last func_8011B674_ovl2 and func_800DA494_ovl1.
 *
 * Worth knowing:
 *   - func_8011E304_ovl2 and func_8011E3AC_ovl2 reach moveLightTowards (func_8011E274_ovl2) with values of 0 or
 *     more, which set the light at once.
 */
void func_8010AEE4_ovl2(void) {
    s32 f;

    D_800F5510 = 0;
    D_80106614 = 0;
    D_8009ED18 = 0;
    D_80097EC0 = 0;
    D_80106610 = 0;
    D_80133B84 = 0;
    D_80106470 = 0;
    D_80133BA0 = 0;
    f = 0;
    switch (D_800A9418) {
    case 9:
        D_80106614 = 0xFF;
        func_8011E3AC_ovl2(0, 0);
        D_80106610 = 1;
        f = 3;
        break;
    case 3:
    case 4:
        if (D_800A9418 == 3) {
            D_80133B84 = 0x29;
        } else {
            D_80133B84 = 8;
        }
        func_800E430C_ovl1(D_80133BE8);
        f = 1;
        func_8011E304_ovl2(-0x80, -0x80, -0x80, 0x10);
        func_800E1DA8_ovl1(2, 0x24);
        break;
    case 7:
    case 8:
        f = 1;
        func_8011E304_ovl2(-0x80, -0x80, -0x80, 0x10);
        func_800E1DA8_ovl1(2, 0xD);
        break;
    case 2:
        if (D_800A93C4 == 2) {
            func_800E1DA8_ovl1(2, 0x24);
            D_80133B84 = 0;
        } else {
            switch ((D_800A93C4 != 0) ? D_800A958C : D_800A958A) {
            case 5:
                D_80106370 = 0;
                func_800E1DA8_ovl1(0x24, 0xE);
                break;
            case 4:
                func_800E1DA8_ovl1(0x24, 0x13);
                break;
            default:
                func_800E1DA8_ovl1(2, 0x24);
                break;
            }
            D_80133B84 = 0;
        }
        D_80106614 = 0x1FF;
        f = 1;
        break;
    case 0:
        D_80133B84 = 9;
        if (D_800AA084 >= 0) {
            D_80133BA0 = 0x100;
        }
        func_800E1DA8_ovl1(2, 0x24);
        D_80106614 = 0x1FF;
        f = 1;
        break;
    case 1:
    case 5:
    case 6:
        break;
    }
    if (f & 1) {
        D_80106518 = 0;
        func_8001E7A4(1);
    } else {
        D_80106518 = D_800BD5A0;
        func_8001E7A4(0);
    }
    if (!(f & 2)) {
        func_80017568(0);
    }
    func_8011B674_ovl2();
    func_800DA494_ovl1();
}
