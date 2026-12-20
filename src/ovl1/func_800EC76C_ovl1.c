#include "common.h"

extern u8 D_80105530;
extern s16 D_801056C8;
extern u8 D_801059F0;
extern s16 D_80105A20;
extern s16 D_80105B58;
extern s16 D_80106144;
extern s16 D_80106434;
extern s16 D_801064D8;
#ifdef TARGET_PC
/* PC: D_8010663C is a field of overlay 1's controller record D_80106638 (port_decls.h's PadRecord; docs/port.md,
 * "Names inside other objects"). */
#define D_8010663C D_80106638.held
#else
extern u16 D_8010663C;
#endif

/* func_800EC76C_ovl1 - name: scrollRunGrid()
 *
 * Scrolls the view of the grid of the run's matches (buildRunGrid, func_800EC9EC_ovl1) by the C buttons held. When
 * the view stands still, C-up and C-down move its target D_80106144 by 0x10 between 0 and D_801059F0 * 0x20 - 0x90
 * (D_801059F0: the rows that are not empty), and, when the longest row (D_80105530) has 7 or more cells, C-left and
 * C-right move the target D_80105B58 by 0x10 within -(D_80105530 - 6) * 0x10 and +(D_80105530 - 6) * 0x10. Each
 * frame the view D_801064D8 follows D_80106144 and D_80106434 follows D_80105B58, by a step that grows by one each
 * frame (D_80105A20, D_801056C8) and stops on the target.
 *
 * Worth knowing:
 *   - The C buttons are bits 8, 4, 2 and 1 of the buttons held D_8010663C (C-up, C-down, C-left, C-right).
 */
void func_800EC76C_ovl1(void) {
    if (D_801064D8 == D_80106144 && D_80106434 == D_80105B58) {
        D_80105A20 = 0;
        D_801056C8 = 0;
        if ((D_8010663C & 8) && D_80106144 > 0) {
            D_80106144 -= 0x10;
        }
        if ((D_8010663C & 4) && D_80106144 < D_801059F0 * 0x20 - 0x90) {
            D_80106144 += 0x10;
        }
        if (D_80105530 >= 7) {
            if ((D_8010663C & 2) && D_80105B58 > -((D_80105530 - 6) * 0x10)) {
                D_80105B58 -= 0x10;
            }
            if ((D_8010663C & 1) && D_80105B58 < (D_80105530 - 6) * 0x10) {
                D_80105B58 += 0x10;
            }
        }
    }
    if (D_801064D8 != D_80106144) {
        D_80105A20++;
        if (D_801064D8 < D_80106144) {
            D_801064D8 += D_80105A20;
            if (D_801064D8 >= D_80106144) {
                D_801064D8 = D_80106144;
            }
        } else {
            D_801064D8 -= D_80105A20;
            if (D_801064D8 <= D_80106144) {
                D_801064D8 = D_80106144;
            }
        }
        if (D_801064D8 == D_80106144) {
            D_80105A20 = 0;
        }
    }
    if (D_80106434 != D_80105B58) {
        D_801056C8++;
        if (D_80106434 < D_80105B58) {
            D_80106434 += D_801056C8;
            if (D_80106434 >= D_80105B58) {
                D_80106434 = D_80105B58;
            }
        } else {
            D_80106434 -= D_801056C8;
            if (D_80106434 <= D_80105B58) {
                D_80106434 = D_80105B58;
            }
        }
        if (D_80106434 == D_80105B58) {
            D_801056C8 = 0;
        }
    }
}
