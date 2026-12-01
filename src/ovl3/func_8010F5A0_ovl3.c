#include "common.h"

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
} S800A10E4;

typedef struct {
    u8 pad0[6];
    s8 unk6;
    s8 unk7;
} Arg;

extern S800A10E4 D_800A10E4;
extern s32 D_80158344;
s32 func_8010F558_ovl3(s32);
s32 func_8012FD8C_ovl3(void);
void func_80145620_ovl3(void);
s32 func_80145E38_ovl3(void);
s32 func_8010A0B4_ovl3(s32, s32, s32);

s32 func_8010F5A0_ovl3(Arg *arg0) {
    s32 r = -1;
    s32 n;

    if (D_800A10E4.unk24 == 2) {
        if (func_8010F558_ovl3(0) != 0) {
            n = func_8012FD8C_ovl3();
            if (n >= 0) {
                D_800A10E4.unk30 = n;
            }
            D_800A10E4.unk24 = 1;
            func_80145620_ovl3();
            if (func_80145E38_ovl3() & 0xFFFF) {
                if (n >= 0) {
                    r = 1;
                } else {
                    r = 0;
                }
            }
        }
    } else {
        n = D_80158344;
        if (n == 4) {
            n = 0;
        }
        func_8010A0B4_ovl3(arg0->unk6, arg0->unk7, n);
        if (n != 0) {
            D_800A10E4.unk28 = 1;
            D_800A10E4.unk2C = 1;
            D_800A10E4.unk24 = 2;
        }
    }
    return r;
}
