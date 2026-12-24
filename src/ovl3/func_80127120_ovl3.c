#include "common.h"

s32 *func_8000BBF0(u8);
s32 *func_800DDAE4_ovl1(u16, s32);
s32 *func_800DDC50_ovl1(u8, s32);
s32 *func_800DDE18_ovl1(u16, s32);
s32 *func_80127108_ovl3(u8);
extern s32 D_80158170;
extern s32 D_80158186;
extern u8 D_8015819C;
extern u8 D_8015819D;
extern u16 D_801581A0;
extern u16 D_801581A2;
extern u8 D_801581A4;

/* func_80127120_ovl3 - name: careerFieldText(id)
 *
 * The text that a career screen's field shows (inferred): 0x510D and 0x8800 the first career record's name
 * (D_80158170), 0x510F and 0x8802 its second text (D_80158186), 0x510E and 0x8801 name func_8000BBF0(D_8015819C)
 * when that is below 10, 0x5110 and 0x8803 func_80127108_ovl3(D_8015819D), 0x5111 and 0x5113 overlay 1's texts of
 * D_801581A2 and D_801581A0, any other func_800DDC50_ovl1(D_801581A4). NULL when there is none.
 *
 * Worth knowing:
 *   - The N64 C returns it as an s32 pointer; every caller uses it as a text.
 */
s32 *func_80127120_ovl3(s32 arg0) {
    s32 *ptr;

    ptr = NULL;
    switch (arg0) {                                 /* irregular */
    case 0x8800:
    case 0x510D:
        ptr = &D_80158170;
        break;
    case 0x8802:
    case 0x510F:
        ptr = &D_80158186;
        break;
    case 0x8801:
    case 0x510E:
        if ((u8) D_8015819C < 0xAU) {
            ptr = func_8000BBF0(D_8015819C);
        }
        break;
    case 0x8803:
    case 0x5110:
        if (D_8015819D != 0) {
            ptr = func_80127108_ovl3(D_8015819D);
        }
        break;
    case 0x5111:
        ptr = func_800DDAE4_ovl1(D_801581A2, 0);
        break;
    case 0x5113:
        ptr = func_800DDE18_ovl1(D_801581A0, 0);
        break;
    default:
        ptr = func_800DDC50_ovl1(D_801581A4, 0);
        break;
    }
    return ptr;
}
