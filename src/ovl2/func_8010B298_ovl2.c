#include "common.h"

s32 func_8000BBF0(s32);
void func_800173C0(s16);
void func_800DD5A4_ovl1(s32, s32, s32, s32, s32);
s32 func_800E8A14_ovl1(s32);
void func_8010B130_ovl2(s32, s32);
void func_8011E304_ovl2(s32, s32, s32, s32);
extern s32 D_8009ED18;
extern s32 D_800A9418;
extern s32 D_80133BA0;
extern u8 D_80133BE8[];
extern u8 D_80133BFE[];
extern u8 D_80133C14;

/* func_8010B298_ovl2 - name: runTitleTexts()
 *
 * Shows the texts of the part of the screen that D_800A9418 names, by the frame count: part 3 a name
 * (func_8000BBF0) and the texts D_80133BE8 and D_80133BFE, part 4 overlay 1's text 0xF5E3, part 0 the names
 * (func_8010B130_ovl2). Returns 1 when the part is over, else 0 (part 0: func_800E8A14_ovl1's answer).
 */
s32 func_8010B298_ovl2(void) {
    s32 r = 0;

    switch (D_800A9418) {
    case 3:
        if (D_8009ED18 < 0x21C) {
            if (D_8009ED18 >= 0x6A) {
                func_800DD5A4_ovl1(func_8000BBF0(D_80133C14), 0xF0, 0x96, 0x8030, 0x800);
            }
            if (D_8009ED18 >= 0x7A) {
                func_800DD5A4_ovl1((s32)D_80133BE8, 0xF0, 0x46, 0x8030, 0x1C02);
            }
            if (D_8009ED18 >= 0x8A) {
                func_800DD5A4_ovl1((s32)D_80133BFE, 0xF0, 0x6E, 0x8030, 0x1C02);
            }
        }
        func_8011E304_ovl2(0x80, 0x80, 0x80, 0x10);
        if (D_8009ED18 >= 0x226) {
            r = 1;
        }
        break;
    case 4:
        if (D_8009ED18 >= 0x200) {
            r = 1;
        } else if (D_8009ED18 < 0xF1) {
            if (D_8009ED18 >= 0x10) {
                func_800DD5A4_ovl1(0xF5E3, 0xF0, 0x50, 0x8030, 0x800);
            }
        }
        break;
    case 0:
        if (D_8009ED18 == 0x78) {
            func_800173C0(0x7D);
        }
        func_8010B130_ovl2(D_80133BA0, 0);
        r = func_800E8A14_ovl1(0);
        break;
    default:
        r = 1;
        break;
    }
    return r;
}
