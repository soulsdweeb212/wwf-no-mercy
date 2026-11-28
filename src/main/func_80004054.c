#include "common.h"

extern s32 func_8000401C(void *);
extern s32 func_80004148(s16);
extern s32 func_80030370(void *, s32, void *, void *);
extern s32 func_80030410(s16);
extern void func_80034440(void *, s32);
extern s32 func_80036600(void *, void *, s32);
extern void func_80036CD0(void *, void *, s32);
extern char D_80062DA8[], D_80062EA8[], D_80062FA8[], D_80062FC8[], D_80062FE0[];
extern s32 D_80062EAC;

s32 func_80004054(s16 arg0) {
    s32 ret = -1;
    if ((u32)(arg0 & 0xFFFF) < 0x3FE) {
        D_80062EAC = func_8000401C(D_80062EA8);
        func_80034440(D_80062EA8, 0x80);
        while (func_80030370(D_80062FA8, 0, D_80062EA8, D_80062FC8) != 0) {
        }
        func_80036CD0(D_80062FC8, D_80062FE0, 1);
        if (func_80030410(arg0) != 0) return ret;
        if (func_80004148(arg0) != 0) return ret;
        ret &= -(func_80036600(D_80062EA8, D_80062DA8, 0x80) != 0);
    }
    return ret;
}
