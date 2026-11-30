#include "common.h"

s32 func_8000AB64(s32, s32);
s32 func_80036110(void);
void func_8011E304_ovl2(s32, s32, s32, s32);
void func_8011E33C_ovl2(s32, s32, s32);
extern s32 D_8009ED18;
extern s32 D_800A4038[];
extern s32 D_800A8958[];
extern s32 D_80133B94;

#define SET(a, b, c, d) r = a; g = b; bl = c; n = d

void func_80109418_ovl2(void) {
    s32 r;
    s32 g;
    s32 bl;
    s32 n;

    switch (func_8000AB64(D_800A4038[D_80133B94], D_800A8958[D_80133B94]) & 0xF00) {
    case 0x100:
        switch (D_8009ED18 / 15 % 4) {
        case 0:
        case 1:
            SET(0x20, 0x40, 0x80, 2);
            break;
        default:
            SET(0x80, 0x80, 0x80, 2);
            break;
        }
        break;
    case 0x200:
        switch (D_8009ED18 / 15 % 5) {
        case 0:
            SET(0x80, 0x40, 0x40, 0x100);
            break;
        case 1:
            SET(0x80, 0x80, 0x40, 0x100);
            break;
        case 2:
            SET(0x80, 0x40, 0x80, 0x100);
            break;
        case 3:
            SET(0x40, 0x80, 0x40, 0x100);
            break;
        default:
            SET(0x40, 0x40, 0x80, 0x100);
            break;
        }
        break;
    case 0x300:
        switch (D_8009ED18 / 9 % 3) {
        case 0:
            SET(0x80, 0x40, 0x40, 0x100);
            break;
        case 1:
            SET(0x40, 0x80, 0x40, 0x100);
            break;
        default:
            SET(0x40, 0x40, 0x80, 0x100);
            break;
        }
        break;
    case 0x400:
        SET(0x80, 0x80, 0x80, 0x10);
        if (func_80036110() % 10 == 0) {
            func_8011E33C_ovl2(0x20, 0x20, 0x20);
        }
        break;
    case 0x500:
        SET(0x60, 0x20, 0x20, 0x10);
        break;
    case 0x600:
        SET(0x80, 0x40, 0x20, 0x10);
        break;
    case 0x700:
        if (D_8009ED18 & 0x1F) {
            SET(0x20, 0x40, 0x80, 8);
        } else {
            SET(0xC0, 0xC0, 0xC0, 8);
        }
        break;
    case 0x800:
        SET(0x40, 0x80, 0x40, 8);
        break;
    case 0x900:
        SET(0x50, 0x50, 0x50, 8);
        break;
    case 0xA00:
        SET(0x60, 0x60, 0x80, 8);
        break;
    case 0xB00:
        SET(0x60, 0x40, 0x80, 8);
        break;
    case 0xC00:
        if (D_8009ED18 & 0x20) {
            SET(0x80, 0x40, 0x80, 8);
        } else {
            SET(0x40, 0x40, 0x80, 8);
        }
        break;
    case 0xD00:
        SET(0x80, 0x60, 0x60, 8);
        break;
    case 0xE00:
        if (D_8009ED18 & 0x1F) {
            SET(0x40, 0x60, 0x80, 8);
        } else {
            SET(0x80, 0xC0, 0xA0, 8);
        }
        break;
    case 0xF00:
        switch (D_8009ED18 / 15 % 4) {
        case 0:
        case 1:
            SET(0x80, 0x40, 0x40, 8);
            break;
        default:
            SET(0x80, 0x80, 0x80, 2);
            break;
        }
        break;
    default:
        SET(0x80, 0x80, 0x80, 0x10);
        break;
    }
    if (n > 0) {
        func_8011E304_ovl2(r, g, bl, n);
    }
}
