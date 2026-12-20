#include "common.h"

typedef struct {
    u8 pad0[0x39];
    s8 unk39;
    u8 pad3A[6];
} Buf;

void func_80017444(s32);
void func_80017C64(s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8001AC44 */
void func_8001AC44(s32, Buf *);
#endif
void func_8001E7A4(s32);
void func_8002173C(s32);
s32 func_80036110(void);
s32 func_8000AB64(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000B530 and func_8000BBD0 (it returns a u8) */
s32 func_8000B530(s32, s32);
s32 func_8000BBD0(s32, s32);
#endif
void func_800E1D7C_ovl1(void);
s32 func_800E1DA8_ovl1(s32, s32);
void func_80108954_ovl2(void);
void func_801089E8_ovl2(s32);
void func_80108D8C_ovl2(void);
void func_8010990C_ovl2(void);
void func_801099A8_ovl2(void);
s32 func_80109A34_ovl2(s32);
void func_80109B84_ovl2(s32);
void func_80109F08_ovl2(void);
#ifdef TARGET_PC
/* PC: func_8010C998_ovl2 returns an address (its definition's type), which this file only tests against 0. */
s16 *func_8010C998_ovl2(s32 arg0);
#else
s32 func_8010C998_ovl2(s32);
#endif
void func_8011B674_ovl2(void);
void func_8011D2F8_ovl2(s32, s32, s32);
void func_8011DC30_ovl2(s32);
void func_8011E304_ovl2(s32, s32, s32, s32);
void func_8011E3AC_ovl2(s32, s32);
extern s32 D_800A4038[];
#ifndef TARGET_PC /* on PC, D_800A6028 is the four s32 at +0x70 of D_800A5FB8 (group B's decision) */
extern s32 D_800A6028[];
#else
extern s32 D_800A5FB8[];
#define D_800A6028 (&D_800A5FB8[0x70 / 4])
#endif
extern s32 D_800A8958[];
#ifdef TARGET_PC
/* PC: D_800A957C is the field +0x104 of the record D_800A9478 (port_decls.h, MatchRules), the only variable there. */
extern MatchRules D_800A9478;
#define D_800A957C D_800A9478.unk104
#else
extern s32 D_800A957C;
#endif
extern u8 D_800BD5A0;
extern s32 D_800F295C;
extern s32 D_800F5510;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_801056A8[4]; D_801056AC is its entry 1 */
extern s32 D_801056A8;
extern s32 D_801056AC;
#else
#define D_801056AC D_801056A8[1]
#endif
extern s32 D_80106138;
extern s32 D_80106370;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80106438[4]; the other three are its entries 1 to 3 */
extern s32 D_80106438;
extern s32 D_8010643C;
extern s32 D_80106440;
extern s32 D_80106444;
#else
#define D_8010643C D_80106438[1]
#define D_80106440 D_80106438[2]
#define D_80106444 D_80106438[3]
#endif
extern s32 D_80106470;
extern s32 D_80106518;
extern s32 D_80106614;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80106620[4]; D_80106624 is its entry 1 */
extern s32 D_80106620;
extern s32 D_80106624;
#else
#define D_80106624 D_80106620[1]
#endif
extern s32 D_801066DC;
extern u8 D_801257B8[];
extern u8 D_801257D8[];
extern s32 D_80125820;
extern s32 D_80125824;
extern s32 D_80125828;
extern s32 D_80133B88;
extern s32 D_80133B94;
extern s32 D_80133B98;
extern s32 D_80133BBC;
extern s32 D_80133C20;
extern s32 D_80133C24;
extern u32 D_80133C2C;
extern s32 D_80133C30;

/* func_80109F88_ovl2 - name: startScreen(screen, arg1)
 *
 * Moves on from screen to the first screen number below 0x1A that applies to this match (skipping, among others, the
 * ones that the mode in D_800A957C or the wrestlers' records rule out), resets overlay 2's state and sets that screen
 * up by its place in a group of six ((screen - 2) % 6). Returns the screen number; 0x1A becomes 0x1D.
 *
 * Worth knowing:
 *   - func_8010C998_ovl2 returns the address of a table of picture pairs; this function only tests it against 0.
 */
s32 func_80109F88_ovl2(s32 arg0, s32 arg1) {
    Buf buf;
    s32 a;
    s32 b;
    s32 t;

    a = (arg0 - 2) % 6;
    b = (arg0 - 2) / 6;
    D_80133B94 = b;
    while (arg0 < 0x1A) {
        if (a == 5
            || (a == 0 && func_8000BBD0(D_800A4038[D_80133B94], D_800A8958[D_80133B94]) != 0x16)
            || (a == 2 && func_8010C998_ovl2(func_8000BBD0(D_800A4038[D_80133B94], D_800A8958[D_80133B94])) == 0)
            || (arg0 == 6 || arg0 == 0xC || arg0 == 0x12 || arg0 == 0x18)
            || ((D_800A957C & 0x10) && arg0 >= 0xE)
            || ((D_800A957C & 0x81) == 0x81 && arg0 >= 0x14)
            || ((D_800A957C & 0x81) == 1 && arg0 >= 0xE)
            || (!(D_800A957C & 0x80) && ((D_800A957C & 0xC) && arg0 >= 0x14))) {
            arg0++;
            a = (arg0 - 2) % 6;
            b = (arg0 - 2) / 6;
            D_80133B94 = b;
        } else {
            break;
        }
    }
#ifdef TARGET_PC
    /* PC: D_80106438 is the array's first entry (port_decls.h). */
    D_80106438[0] = -1;
#else
    D_80106438 = -1;
#endif
    D_8010643C = -1;
    D_80106440 = -1;
    D_80106444 = -1;
    D_80106470 = 0;
    D_800F5510 = 0;
    D_800F295C = 0;
    D_80133BBC = 0;
    D_80106614 = 0;
    D_801066DC = 0;
#ifdef TARGET_PC
    /* PC: D_801056A8 and D_80106620 are the first entries of their arrays (port_decls.h). */
    D_801056A8[0] = 0;
    D_801056AC = 0;
    D_80106620[0] = 0;
    D_80106624 = 0;
#else
    D_801056A8 = 0;
    D_801056AC = 0;
    D_80106620 = 0;
    D_80106624 = 0;
#endif
    if (arg0 < 0x1A && D_800A6028[D_80133B94] >= 0) {
        if ((D_800A957C & 2) && !(D_80133B94 & 1) && arg1 != 0) {
            D_80106370 = 1;
        } else if ((D_800A957C & 1) && func_80109A34_ovl2(D_80133B94) != 0 && arg1 == 0) {
            D_80106370 = -1;
        } else {
            D_80106370 = 0;
        }
        func_80109F08_ovl2();
        func_8011DC30_ovl2(-1);
        func_800E1D7C_ovl1();
        switch (a) {
        case 0:
            D_80106518 = 0;
            func_8001E7A4(0);
            func_8002173C(0);
            func_8011E3AC_ovl2(0, 0);
            D_80125824 = 0;
            D_80133C20 = 0;
            D_80133C24 = 0;
            func_8010C998_ovl2(0x25);
            break;
        case 1:
            D_80133C2C = func_8000AB64(D_800A4038[b], D_800A8958[b]);
            if (func_8000BBD0(D_800A4038[D_80133B94], D_800A8958[D_80133B94]) == 0x16) {
                D_80133C2C = 0x40;
            }
            switch (D_80133C2C & 0x70) {
            case 0x10:
                D_80133C30 = 0x7D;
                t = 0;
                break;
            case 0x20:
                D_80133C30 = 0x159;
                t = 1;
                break;
            case 0x30:
                D_80133C30 = 0xB4;
                t = 3;
                break;
            case 0x40:
                D_80133C30 = 0xBE;
                t = 4;
                break;
            case 0x50:
                D_80133C30 = 0xF0;
                t = 2;
                break;
            case 0x60:
                D_80133C30 = 0x168;
                t = 2;
                break;
            default:
                D_80133C30 = 0x5A;
                t = -1;
                break;
            }
            func_8011D2F8_ovl2(D_800BD5A0, -1, t);
            D_80106518 = 0;
            func_8001E7A4(1);
            func_8002173C(0);
            if ((D_80133C2C & 0x70) == 0x40) {
                func_8011E304_ovl2(0xA0, 0xA0, 0xA0, 0x10);
            } else {
                func_8011E3AC_ovl2(-1, 0);
            }
            func_80017C64(0, 0, 0);
            switch (D_80133C2C & 0x70) {
            case 0x10:
            case 0x20:
            case 0x30:
            case 0x40:
            case 0x50:
            case 0x60:
                func_800E1DA8_ovl1(4, 0x30);
                break;
            default:
                {
                    s32 r = func_80036110() % 2;

                    func_800E1DA8_ovl1(1, D_801257D8[r]);
                }
                break;
            }
            D_80106138 = 0;
            func_80109B84_ovl2(b);
            if (D_80125820 >= 0) {
                func_80017444(D_80125820);
                D_80125820 = -1;
            }
            D_80133B88 = 0;
            break;
        case 2:
            D_80106518 = 0;
            func_8001E7A4(0);
            func_8002173C(0);
            func_8011E3AC_ovl2(0, 0);
            t = func_8000BBD0(D_800A4038[D_80133B94], D_800A8958[D_80133B94]);
            D_80125824 = 0;
            D_80133C20 = 0;
            D_80133C24 = 0;
            if (func_8010C998_ovl2(t) == 0) {
                arg0++;
            }
            break;
        case 3:
            func_8001AC44(func_8000B530(D_800A4038[b], D_800A8958[b]) + 0x31, &buf);
            if (buf.unk39 - 1 == 0x1B) {
                D_80125828 = 0xB;
            } else {
                D_80125828 = -1;
            }
            func_8011D2F8_ovl2(D_800BD5A0 + 0xA, func_8000AB64(D_800A4038[b], D_800A8958[b]) & 0xF, D_80125828);
            D_80106518 = D_801257B8[D_800BD5A0 * 3];
            func_8001E7A4(0);
            func_8002173C(1);
            func_80108954_ovl2();
            D_800F5510 = 0;
            func_8011E3AC_ovl2(0, 0);
            func_8010990C_ovl2();
            func_80108D8C_ovl2();
            D_80106138 = 0;
            break;
        case 4:
            func_8001E7A4(1);
            func_8002173C(0);
            D_80106518 = 0;
            func_80108954_ovl2();
            func_800E1DA8_ovl1(4, 0xE);
            D_80106138 = 0x100;
            func_801099A8_ovl2();
            D_80133B98 = 0;
            func_80109B84_ovl2(b);
            break;
        case 5:
            D_80106518 = 0;
            func_8001E7A4(1);
            func_8002173C(0);
            func_80109B84_ovl2(0);
            break;
        }
        func_8011B674_ovl2();
        func_801089E8_ovl2(0xFF);
    } else {
        arg0 = 0x1A;
    }
    if (arg0 == 0x1A) {
        arg0 = 0x1D;
    }
    return arg0;
}
