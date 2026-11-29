#include "common.h"

s32 func_800E52A0_ovl1(void);
s32 func_800E543C_ovl1(s32);
void func_800E883C_ovl1(s32);
s32 func_800E88AC_ovl1(s32, s32);
s32 func_800E8A14_ovl1(s32);
s32 func_800E8A60_ovl1(void);
s32 func_800E8B14_ovl1(void);
s32 func_800E8BA0_ovl1(void);
extern s32 D_800A872C;
extern s32 D_800A93C4;
extern s32 D_800A9418;
extern s32 D_80104BF0;
extern s32 D_80104BF8;
extern s32 D_80104BFC;

s32 func_800E8BBC_ovl1(void) {
    s32 res = 0;
    s32 r;

    if (D_800A93C4 & 0x200) {
        D_80104BFC = 1;
    } else {
        D_80104BFC = 0;
    }
    switch (D_800A93C4) {
    case 0x140:
    case 0x240:
        func_800E883C_ovl1(3);
    case 0x101:
    case 0x201:
        func_800E883C_ovl1(4);
        if (D_800A872C == 0x47) {
            res = func_800E8B14_ovl1();
        }
        break;
    case 0x105:
    case 0x205:
        func_800E883C_ovl1(5);
        switch (D_800A872C) {
        case 0x47:
            res = func_800E8A60_ovl1();
            break;
        case 0x48:
            if (D_80104BFC != 0) {
                res = func_800E8BA0_ovl1();
            } else {
                res = func_800E8B14_ovl1();
            }
            break;
        }
        break;
    case 0x107:
    case 0x108:
    case 0x207:
    case 0x208:
        if ((D_800A93C4 & 0xFF) == 7) {
            res = func_800E8A14_ovl1(6);
        } else {
            res = func_800E8A14_ovl1(7);
        }
        break;
    case 0x103:
    case 0x104:
    case 0x10A:
    case 0x10B:
    case 0x203:
    case 0x204:
    case 0x20A:
    case 0x20B:
        switch (D_800A872C) {
        case 0x47:
            if ((D_800A93C4 & 0xFF) == 0xB) {
                func_800E883C_ovl1(0xC);
            } else {
                func_800E883C_ovl1(8);
            }
            r = func_800E88AC_ovl1(0xF5F3, 6);
            switch (r) {
            case 1:
                res = func_800E52A0_ovl1();
                if (res == 0) {
                    D_800A872C = 0x48;
                } else {
                    D_800A93C4 = func_800E543C_ovl1(D_80104BF8) | (D_800A93C4 & 0xF00);
                    switch (D_800A93C4 & 0xFF) {
                    case 3:
                    case 4:
                    case 10:
                    case 11:
                        D_800A872C = 0x49;
                        break;
                    default:
                        D_800A872C = 0x47;
                        break;
                    }
                    D_80104BF0 = 1;
                    res = 0;
                }
                break;
            case -1:
                D_800A9418 = 0;
                res = 1;
                break;
            }
            break;
        case 0x48:
            res = func_800E8A14_ovl1(9);
            break;
        case 0x49:
            res = func_800E8A14_ovl1(10);
            break;
        }
        break;
    case 0x401:
    case 0x402:
        if (D_800A93C4 == 0x401) {
            res = func_800E8A14_ovl1(0x18);
        } else {
            res = func_800E8A14_ovl1(0x19);
        }
        break;
    case 0x403:
        func_800E883C_ovl1(0x17);
        res = D_800A9418 = func_800E88AC_ovl1(0xF5C2, 7);
        break;
    case 0x404:
        func_800E883C_ovl1(0x15);
        res = D_800A9418 = func_800E88AC_ovl1(0xF5C2, 7);
        break;
    case 0x407:
    case 0x408:
    case 0x409:
    case 0x40A:
        func_800E883C_ovl1(0x13);
        res = D_800A9418 = func_800E88AC_ovl1(0xF5C2, 7);
        break;
    case 0x406:
        func_800E883C_ovl1(0x16);
        res = D_800A9418 = func_800E88AC_ovl1(0xF5C2, 7);
        break;
    case 0x109:
    default:
        res = 1;
        break;
    }
    return res;
}
