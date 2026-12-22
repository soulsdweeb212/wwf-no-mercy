#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_8015832C_ovl3 and D_8015B9E0_ovl3 (they lie where overlay 2
 * has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_8015832C D_8015832C_ovl3
#define D_8015B9E0 D_8015B9E0_ovl3
#endif

extern s16 D_8015832C;
extern s32 D_8015B9E0;
#ifdef TARGET_PC
/* PC: the menu record and its entry are addresses, which the N64 code keeps in s32 parameters (port_decls.h).
 * func_8010DAF8_ovl3's definition takes them as pointers. */
s32 func_8010DAF8_ovl3(void *menu, s32 code, void *entry);

s32 func_8010F0A8_ovl3(s32 next, void *menu, void *entry) {
    if (next < 0x2B) {
        return next;
    }
    switch (next & 0x7F00) {
    case 0x400:
        do {
            next = func_8010DAF8_ovl3(menu, next, entry);
        } while (next & 0x400);
        return next;
    case 0x200:
        if (D_8015832C > 0) {
            D_8015832C--;
            D_8015B9E0 = 0x403;
            next = 0x200;
        } else {
            next = -1;
        }
        break;
    case 0:
        next = -1;
        break;
    default:
        next = 0x2A;
        break;
    }
    return next;
}
#else
s32 func_8010DAF8_ovl3(s32, s32, s32);

s32 func_8010F0A8_ovl3(s32 arg0, s32 arg1, s32 arg2) {
    if (arg0 < 0x2B) {
        return arg0;
    }
    switch (arg0 & 0x7F00) {
    case 0x400:
        do {
            arg0 = func_8010DAF8_ovl3(arg1, arg0, arg2);
        } while (arg0 & 0x400);
        return arg0;
    case 0x200:
        if (D_8015832C > 0) {
            D_8015832C--;
            D_8015B9E0 = 0x403;
            arg0 = 0x200;
        } else {
            arg0 = -1;
        }
        break;
    case 0:
        arg0 = -1;
        break;
    default:
        arg0 = 0x2A;
        break;
    }
    return arg0;
}
#endif
