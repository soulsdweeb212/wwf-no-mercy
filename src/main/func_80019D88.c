#include "common.h"

#ifdef TARGET_PC
/* PC: port_decls.h declares D_800A4050, whose records are larger than on the N64. D_800A4460 is its entry [0][20],
 * and 0x374 bytes before that is entry [0][3]. */
extern u8 D_800A9458[];
#else
extern u8 D_800A4050[], D_800A4460[], D_800A9458[];
#endif
extern u8 D_8004FD94[], D_8004FD50[], D_8004FD70[], D_8004FDC0[], D_8004FDBC[], D_8004FDD0[], D_8004FDE0[];
extern u8 D_8004FDF8[][8];
extern u8 D_8004FDB4[], D_8004FDB8[], D_8004FDC4[], D_8004FDC8[], D_8004FDAC[], D_8004FD7C[], D_8004FDD8[], D_8004FD90[], D_8004FD28[];
#ifdef TARGET_PC
/* PC: these names are inside the object at D_80077120. Variables of their own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_80077120[];
extern u8 D_800771C8[];
#define D_80077121 (D_80077120 + 0x1)
#define D_80077122 (D_80077120 + 0x2)
#define D_80077123 (D_80077120 + 0x3)
#define D_80077124 (D_80077120 + 0x4)
#define D_80077125 (D_80077120 + 0x5)
#define D_80077126 (D_80077120 + 0x6)
#define D_80077127 (D_80077120 + 0x7)
#define D_80077128 (D_80077120 + 0x8)
#define D_80077129 (D_80077120 + 0x9)
#define D_8007712A (D_80077120 + 0xA)
#define D_8007712C (D_80077120 + 0xC)
#define D_8007713C (D_80077120 + 0x1C)
#define D_80077134 (D_80077120 + 0x14)
#else
extern u8 D_80077120[], D_80077121[], D_80077122[], D_80077123[], D_80077124[], D_80077125[], D_80077126[];
extern u8 D_80077127[], D_80077128[], D_80077129[], D_8007712A[];
extern u8 D_8007712C[], D_8007713C[], D_800771C8[];
extern u8 D_80077134[];
#endif
void func_8000CAF8(void *, s32, s32, s32, s32, s32, s32);
u8 func_80019890(s32, void *, void *, void *, s32);
void func_800199CC(s32, void *, void *, s32, s32);
void func_80019B38(s32, void *, void *, s32);
void func_80019C54(s32, void *, void *, s32);
#define B8(o) (*(s8 *)(b + (o)))
#define BU8(o) (*(u8 *)(b + (o)))
#define BS16(o) (*(s16 *)(b + (o)))

void func_80019D88(s16 arg0, u8 *b) {
    s32 s0, a2, t;
    u32 s2;
    u8 *s4;
#ifdef TARGET_PC
    ModelPart *s6;
#else
    u8 *s6;
#endif

    s0 = (s16)arg0;
#ifdef TARGET_PC
    s6 = D_800A4050[s0];
#else
    s6 = D_800A4050 + s0 * 0x5B0;
#endif
    if (BS16(0x250) > 0) {
#ifdef TARGET_PC
        func_8000CAF8(&s6[20], BS16(0x250), BS16(0x252), 0x60, 0x20, B8(0x26C), 0);
#else
        func_8000CAF8(s6 + 0x410, BS16(0x250), BS16(0x252), 0x60, 0x20, B8(0x26C), 0);
#endif
    }
    func_80019C54(s0, b + 0x1E0, D_8004FD94, BU8(0x255));
    s2 = 0;
    s4 = b + 0x1DC;
    for (; s2 < 8; s2++) {
        switch (D_8004FDF8[BU8(0x257) & 0x7F][s2]) {
        case 0:
            func_800199CC((s16)arg0, b + 0xE0, D_8004FD50, 0x40, 0);
            break;
        case 1:
            func_800199CC((s16)arg0, b + 0x124, D_8004FD70, 0x60, 0);
            break;
        case 2:
            func_800199CC(s0, s4, D_8004FDC0, 0x80, 0);
            func_800199CC(s0, s4, D_8004FDBC, 0x80, 0);
            break;
        case 3:
            func_800199CC((s16)arg0, b + 0x1CC, D_8004FDD0, 0x80, 0);
            break;
        case 4:
            func_800199CC((s16)arg0, b + 0x22C, D_8004FDE0, 0xA0, B8(0x26D));
            break;
        case 5:
            func_800199CC(s0, b + 0x1AC, D_8004FDB4, 0xA0, 0);
            func_800199CC(s0, b + 0x1B4, D_8004FDB8, 0xA0, 0);
            break;
        case 6:
            func_800199CC(s0, b + 0x1BC, D_8004FDC4, 0xA0, 0);
            func_800199CC(s0, b + 0x1C4, D_8004FDC8, 0xA0, 0);
            break;
        case 7:
            func_800199CC((s16)arg0, b + 0x194, D_8004FDAC, 0xC0, 0);
            break;
        }
    }
    if (BU8(0x254) & 0x20) {
#ifndef TARGET_PC /* on PC, the code below indexes the parts */
        s32 off;
#endif
        switch (D_800A9458[(s16)arg0]) {
        case 0: a2 = 0xE; t = 0xF; break;
        case 1: a2 = 0x10; t = 0x11; break;
        case 2: a2 = 0x12; t = 0x13; break;
        case 3: a2 = 0x14; t = 0x15; break;
        case 4: a2 = 0x16; t = 0x17; break;
        case 5: a2 = 0x18; t = 0x19; break;
        case 6: a2 = 0xC; t = 0xD; break;
        case 7:
        default: a2 = 0xA; t = 0xB; break;
        }
#ifndef TARGET_PC /* on PC, the code below indexes the parts */
        off = (s16)arg0 * 0x5B0;
#endif
#ifdef TARGET_PC
        func_8000CAF8(&s6[20], 0x1A, a2, 0xC0, 0x20, 0, 0);
        func_8000CAF8(&s6[3], 0x1B, t, 0xC0, 0x20, 0, 0);
#else
        func_8000CAF8(off + D_800A4460, 0x1A, a2, 0xC0, 0x20, 0, 0);
        func_8000CAF8(off + D_800A4460 - 0x374, 0x1B, t, 0xC0, 0x20, 0, 0);
#endif
    }
    if (BU8(0x257) & 0x80) {
        s32 i1 = (s16)arg0;
        func_800199CC(i1, b + 0x150, D_8004FD7C, 0xE0, 0);
        if (BS16(0x24C) > 0) {
#ifdef TARGET_PC
            func_8000CAF8(&s6[20], BS16(0x24C), BS16(0x24E), 0x80, 0x20, 0, 0);
#else
            func_8000CAF8(s6 + 0x410, BS16(0x24C), BS16(0x24E), 0x80, 0x20, 0, 0);
#endif
        }
        func_80019B38(i1, b + 0x218, D_8004FDD8, B8(0x256));
    } else {
        s32 i1;
        if (BS16(0x24C) > 0) {
#ifdef TARGET_PC
            func_8000CAF8(&s6[20], BS16(0x24C), BS16(0x24E), 0x80, 0x20, 0, 0);
#else
            func_8000CAF8(s6 + 0x410, BS16(0x24C), BS16(0x24E), 0x80, 0x20, 0, 0);
#endif
        }
        i1 = (s16)arg0;
        func_80019B38(i1, b + 0x218, D_8004FDD8, B8(0x256));
        func_800199CC(i1, b + 0x150, D_8004FD7C, 0xE0, 0);
    }
    if (BU8(0x254) & 0x40) {
        func_800199CC((s16)arg0, b + 0x240, D_8004FD90, 0x20, 0);
    }
    {
        s32 i2 = (s16)arg0;
        s32 s1 = i2 * 42;
        u8 *p8;
        D_80077120[s1] = func_80019890(i2, b + 0xE0, D_8004FD50, D_8007712C + s1, 2);
        D_80077121[s1] = func_80019890(i2, b + 0x124, D_8004FD70, D_8007712C + 4 + s1, 2);
        D_80077123[s1] = func_80019890(i2, b + 0x1CC, D_8004FDD0, D_8007712C + 0xC + s1, 2);
        p8 = D_8007712C + 8 + s1;
        D_80077122[s1] = func_80019890(i2, b + 0x150, D_8004FD28, p8, 2);
        if (!(BU8(0x254) & 0x40)) {
            if (*(u16 *)(D_80077134 + s1)) {
                D_80077122[s1] |= func_80019890(i2, b + 0x240, D_8004FD90, D_800771C8, 2);
            } else {
                D_80077122[s1] |= func_80019890(i2, b + 0x240, D_8004FD90, p8, 2);
            }
        }
    }
    {
        s32 i3 = (s16)arg0;
        s32 s0b = i3 * 42;
        D_80077124[s0b] = func_80019890(i3, b + 0x194, D_8004FDAC, D_8007713C + s0b, 1);
        D_80077128[s0b] = func_80019890(i3, b + 0x1BC, D_8004FDC4, D_8007713C + 8 + s0b, 1);
        D_80077129[s0b] = func_80019890(i3, b + 0x1C4, D_8004FDC8, D_8007713C + 0xA + s0b, 1);
        D_80077127[s0b] = func_80019890(i3, b + 0x1DC, D_8004FDBC, D_8007713C + 6 + s0b, 1);
        D_80077125[s0b] = func_80019890(i3, b + 0x1AC, D_8004FDB4, D_8007713C + 2 + s0b, 1);
        D_80077126[s0b] = func_80019890(i3, b + 0x1B4, D_8004FDB8, D_8007713C + 4 + s0b, 1);
        if (BU8(0x254) & 0x40) {
            D_8007712A[s0b] = func_80019890(i3, b + 0x240, D_8004FD90, D_8007713C + 0xC + s0b, 1);
        }
    }
}
