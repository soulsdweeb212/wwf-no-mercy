#include "common.h"

typedef struct {
    u8 pad0[0x16];
    u16 unk16;
} S80097EC0;

void func_800EBB68_ovl1(s32);
void func_800EC76C_ovl1(void);
s32 func_800EF190_ovl1(void);
void func_800F2860_ovl1(s32);
extern S80097EC0 D_80097EC0;
extern s32 D_800A872C;
extern s32 D_80102B38;
#ifdef TARGET_PC
/* PC: D_80106640 is a field of overlay 1's controller record D_80106638 (port_decls.h's PadRecord; docs/port.md,
 * "Names inside other objects"). */
#define D_80106640 D_80106638.unk8
#else
extern u16 D_80106640;
#endif
extern u16 D_801066D8;

/* func_800EF258_ovl1 - name: stepRunScreen()
 *
 * One frame of the run's screen by the run's step (run record +0x16): sets D_8010660C (func_800F2860_ovl1) to 1, 2,
 * 3, 5, 8, 9, 6 or 11 by the step (inferred: the part of the screen to draw), scrolls the grid in steps 0 and 2
 * (scrollRunGrid, func_800EC76C_ovl1), switches D_801066D8 between 0 and 1 on up or down (control pad, repeating) in
 * steps 1 and 6, and counts the score up in steps 7 and 11 (countScoreUp, func_800EF190_ovl1); when that is done it
 * goes to step 8 (setRunStep, func_800EBB68_ovl1) or to screen 0x6D. Sets D_80102B38 to 15 in step 0, else 8.
 *
 * Worth knowing:
 *   - Step 2 goes on into step 3's case and step 7 into step 8's (there is no break between them in the ROM).
 *   - func_800EA774_ovl1 calls it on screens 0x29 and 0x2C, and so does overlay 3's func_80111158_ovl3; overlay 2
 *     runs those screens itself (runSceneScreen, func_8010E648_ovl2).
 */
void func_800EF258_ovl1(void) {
    D_80102B38 = 8;
    switch (D_80097EC0.unk16) {
    case 0:
        D_80102B38 = 15;
        func_800F2860_ovl1(1);
        func_800EC76C_ovl1();
        break;
    case 1:
        func_800F2860_ovl1(2);
        if (D_80106640 & 0xC00) {
            D_801066D8 ^= 1;
        }
        break;
    case 2:
        func_800EC76C_ovl1();
    case 3:
        func_800F2860_ovl1(3);
        break;
    case 4:
    case 5:
        func_800F2860_ovl1(5);
        break;
    case 6:
        func_800F2860_ovl1(8);
        if (D_80106640 & 0xC00) {
            D_801066D8 ^= 1;
        }
        break;
    case 10:
        func_800F2860_ovl1(9);
        break;
    case 7:
        if (func_800EF190_ovl1() != 0) {
            func_800EBB68_ovl1(8);
        }
    case 8:
        func_800F2860_ovl1(6);
        break;
    case 11:
        func_800F2860_ovl1(11);
        if (func_800EF190_ovl1() != 0) {
            D_800A872C = 0x6D;
        }
        break;
    }
}
