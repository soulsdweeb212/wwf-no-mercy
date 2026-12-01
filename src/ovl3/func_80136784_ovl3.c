#include "common.h"

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
} S800A9478;

typedef struct {
    u8 pad0[0xF8];
    u8 unkF8[4][8];
} S80097EC0;

void func_801345FC_ovl3(void);
void func_80134698_ovl3(s32, s32, s32);
void func_8013486C_ovl3(void);
void func_80134C74_ovl3(void);
void func_8010A158_ovl3(void);
void func_80109238_ovl3(u8 *);
s32 func_80135178_ovl3(void);
void func_80135EE8_ovl3(void);
extern S800A9478 D_800A9478;
extern S80097EC0 D_80097EC0;

s32 func_80136784_ovl3(s32 arg0) {
    s32 i;
    s32 r;

    if (arg0 <= 0) {
        func_801345FC_ovl3();
        if (D_800A9478.unk104 & 0x80) {
            if (D_800A9478.unk104 & 0xC) {
                func_80134698_ovl3(3, 0, 0);
                func_80134698_ovl3(0, 1, 0);
                func_80134698_ovl3(1, 2, 0);
                func_80134698_ovl3(2, 3, 0);
            } else {
                func_80134698_ovl3(2, 0, 0);
                func_80134698_ovl3(0, 1, 0);
                func_80134698_ovl3(1, 2, 0);
            }
        } else if (D_800A9478.unk104 & 0x200) {
            func_8013486C_ovl3();
        } else if (D_800A9478.unk104 & 0x20) {
            func_80134C74_ovl3();
        } else if (D_800A9478.unk104 & 2) {
            func_80134698_ovl3(0, 0, 0);
            func_80134698_ovl3(1, 1, 0);
            func_80134698_ovl3(2, 2, 0);
            func_80134698_ovl3(3, 3, 0);
        } else if (D_800A9478.unk104 & 0xC) {
            func_80134698_ovl3(0, 0, 0);
            func_80134698_ovl3(1, 1, 0);
            func_80134698_ovl3(2, 2, 0);
        } else {
            func_80134698_ovl3(0, 0, 0);
            func_80134698_ovl3(1, 1, 0);
        }
    }
    func_8010A158_ovl3();
    for (i = 0; i < 4; i++) {
        func_80109238_ovl3(D_80097EC0.unkF8[i]);
    }
    r = func_80135178_ovl3();
    func_80135EE8_ovl3();
    return r;
}
