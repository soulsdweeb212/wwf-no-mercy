#include "common.h"

void func_800E1FE0_ovl1(s32, s32);
void func_8011DC30_ovl2(s32);
extern s32 D_8009ED18;
extern s32 D_801056A8[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_801056A8[4]; D_801056AC is its entry 1 */
extern s32 D_801056AC;
#else
#define D_801056AC D_801056A8[1]
#endif
extern s32 D_80106260;
extern s32 D_80106464;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80106620[4]; D_80106624 is its entry 1 */
extern s32 D_80106620;
extern s32 D_80106624;
#else
#define D_80106624 D_80106620[1]
#endif
extern s32 D_801066DC;
extern s32 D_80125828;
extern s32 D_8012582C;

/* func_80109174_ovl2 - name: stepVersusScreen()
 *
 * One step of a versus screen, by its step count D_801066DC:
 *   - 0: the screen's frame counter D_8009ED18 goes back to 0x40 when it reaches 0xE0;
 *   - 1: the walk steps of wrestlers 0 and 1 (D_80106620, D_80106624) become 4;
 *   - 4: the frame counter stops at 0xF0;
 *   - 5: walk steps 6 and D_8012582C cleared (bit 0x1000 of D_80106464), or walk steps 8, the camera move from
 *     point 4 to 0xD (func_800E1FE0_ovl1) and the frame counter at 0x100;
 *   - 6: keeps the frame counter within 0x100 to 0x150, moves D_80106260 on by the counter less 0x100, starts the
 *     camera move 4 to 0x28 when the counter is 0x100, counts D_8012582C, and when D_80125828 is 0xB calls
 *     setModelGroup (func_8011DC30_ovl2) with 0 at the counts 0x68, 0x78, 0x88 and with 1 at 0xB0, 0xC0, 0xD0;
 *   - 7: walk steps 8, D_80106260 moved as in 6, wrestlers 0 and 1 one point on along their paths (D_801056A8,
 *     D_801056AC), and the camera move 4 to 0xD;
 *   - 8: the frame counter at least 0x100, and D_80106260 moved as in 6.
 *
 * Worth knowing:
 *   - func_800E1FE0_ovl1(from, to) stops the camera's tracks (func_800E1D7C_ovl1) and starts the path between the
 *     two camera points (func_800E1DA8_ovl1).
 *   - D_80106624 and D_801056AC are entry 1 of D_80106620 and D_801056A8.
 */
void func_80109174_ovl2(void) {
    switch (D_801066DC) {
    case 0:
        if (D_8009ED18 >= 0xE0) {
            D_8009ED18 = 0x40;
        }
        break;
    case 1:
#ifdef TARGET_PC
        /* PC: D_80106620 is the array's first entry (port_decls.h). */
        D_80106620[0] = 4;
#else
        D_80106620 = 4;
#endif
        D_80106624 = 4;
        break;
    case 4:
        if (D_8009ED18 >= 0xF0) {
            D_8009ED18 = 0xF0;
        }
        break;
    case 5:
        if (D_80106464 & 0x1000) {
            D_8012582C = 0;
#ifdef TARGET_PC
            /* PC: as above. */
            D_80106620[0] = 6;
#else
            D_80106620 = 6;
#endif
            D_80106624 = 6;
        } else {
#ifdef TARGET_PC
            /* PC: as above. */
            D_80106620[0] = 8;
#else
            D_80106620 = 8;
#endif
            D_80106624 = 8;
            func_800E1FE0_ovl1(4, 0xD);
            D_8009ED18 = 0x100;
        }
        break;
    case 6:
        if (D_80125828 == 0xB) {
            switch (D_8012582C) {
            case 0x68:
            case 0x78:
            case 0x88:
                func_8011DC30_ovl2(0);
                break;
            case 0xB0:
            case 0xC0:
            case 0xD0:
                func_8011DC30_ovl2(1);
                break;
            }
        }
        if (D_8009ED18 < 0x100) {
            D_8009ED18 = 0x100;
        }
        if (D_8009ED18 >= 0x150) {
            D_8009ED18 = 0x150;
        }
        {
            s32 t = D_80106260 - 0x100;

            D_80106260 = t + D_8009ED18;
        }
        if (D_8009ED18 == 0x100) {
            func_800E1FE0_ovl1(4, 0x28);
        }
        D_8012582C++;
        break;
    case 7:
#ifdef TARGET_PC
        /* PC: as above. */
        D_80106620[0] = 8;
#else
        D_80106620 = 8;
#endif
        D_80106624 = 8;
        {
            s32 t = D_80106260 - 0x100;

            D_80106260 = t + D_8009ED18;
        }
        D_801056A8[0]++;
        D_801056AC++;
        func_800E1FE0_ovl1(4, 0xD);
        break;
    case 8:
        if (D_8009ED18 < 0x100) {
            D_8009ED18 = 0x100;
        }
        {
            s32 t = D_80106260 - 0x100;

            D_80106260 = t + D_8009ED18;
        }
        break;
    case 2:
    case 3:
        break;
    }
}
