#include "common.h"

extern s32 D_8016D8D4;
extern s32 D_8016D8E4;

void func_80145994_ovl5(void);
void func_80145DA8_ovl5(void);
void func_80146154_ovl5(void);
void func_801463FC_ovl5(void);
void func_801466BC_ovl5(void);
s32 func_801467F8_ovl5(void);
void func_80146844_ovl5(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80108548_ovl5 (group A) */
void func_80108548_ovl5(s32, s32);
#endif

s32 func_801458A0_ovl5(s32 cmd) {
    s32 old;

    if ((u32)(cmd - 4) >= 2 && D_8016D8E4 != 0) {
        return D_8016D8D4;
    }
    old = D_8016D8D4;
    switch (cmd) {
        case 0:
        case 4:
            func_80145DA8_ovl5();
            break;
        case 1:
        case 5:
            func_80145994_ovl5();
            break;
        case 2:
            func_80146154_ovl5();
            break;
        case 3:
            func_801463FC_ovl5();
            break;
        case 7:
            func_801466BC_ovl5();
            break;
        case 9:
            return D_8016D8E4;
        case 8:
            return func_801467F8_ovl5();
        case 6:
            break;
    }
    if (old != D_8016D8D4) {
        func_80108548_ovl5(0x401, 0x80);
        func_80146844_ovl5();
    }
    return D_8016D8D4;
}
