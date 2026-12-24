#include "common.h"

#ifdef TARGET_PC
/* PC: these functions take an s32 and return a text's address, as their definitions do, so that 64-bit Windows
 * passes every bit of the u8 or u16 values (the N64 loads them with lbu and lhu, as unsigned numbers); port_decls.h
 * declares the fifth, func_8000BBF0, the same way. D_80158170 is the career record (port_decls.h's CareerRecord), the
 * one variable there; the N64 names its fields D_80158186 (+0x16, a text), D_8015819C, D_8015819D, D_801581A0,
 * D_801581A2 and D_801581A4. */
u8 *func_800DDAE4_ovl1(s32 id, s32 arg1);
u8 *func_800DDC50_ovl1(s32 id, s32 arg1);
u8 *func_800DDE18_ovl1(s32 id, s32 arg1);
u8 *func_80127108_ovl3(s32 index);
extern CareerRecord D_80158170[];
#define D_80158186 (D_80158170[0].unk16)
#define D_8015819C (D_80158170[0].unk2C)
#define D_8015819D (D_80158170[0].unk2D)
#define D_801581A0 (D_80158170[0].unk30)
#define D_801581A2 (D_80158170[0].unk32)
#define D_801581A4 (D_80158170[0].unk34)
#else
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
#endif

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
#ifdef TARGET_PC
/* PC: the result is the address of a text, a u8 pointer (the N64 C says s32 *; its callers read it as a text); the
 * career record's first text is its unk0. */
u8 *func_80127120_ovl3(s32 id) {
    u8 *text;

    text = NULL;
    switch (id) {
    case 0x8800:
    case 0x510D:
        text = D_80158170[0].unk0;
        break;
    case 0x8802:
    case 0x510F:
        text = D_80158186;
        break;
    case 0x8801:
    case 0x510E:
        if ((u8) D_8015819C < 0xAU) {
            text = func_8000BBF0(D_8015819C);
        }
        break;
    case 0x8803:
    case 0x5110:
        if (D_8015819D != 0) {
            text = func_80127108_ovl3(D_8015819D);
        }
        break;
    case 0x5111:
        text = func_800DDAE4_ovl1(D_801581A2, 0);
        break;
    case 0x5113:
        text = func_800DDE18_ovl1(D_801581A0, 0);
        break;
    default:
        text = func_800DDC50_ovl1(D_801581A4, 0);
        break;
    }
    return text;
}
#else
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
#endif
