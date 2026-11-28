#include "common.h"

s32 func_8000367C(s16, s32, s32, s32, s32);
s16 func_80003734(s32);
void func_8001749C();
void func_80027884(s32, s32);
extern s16 D_80048238[];
extern s32 D_800484E8;
extern s16 D_800484F4;
extern s32 D_80076280[];
extern s32 D_80076558[];
extern s16 D_800A8968;

void func_80017568(s16 arg0) {
    s16 temp_s0;
    s32 temp_v0;
    s32 var_s1;

    if (D_800A8968 < 0x14) {
        var_s1 = 0x80;
    } else {
        var_s1 = (-(D_800A8968 == 0x14) & 0x70) | 0x50;
    }
    if (arg0 > 0) {
        temp_s0 = D_80048238[arg0];
        if (temp_s0 >= 0) {
            if (temp_s0 == 0x46) {
                if (D_800484E8 < 0) {
                    D_80076558[D_800484F4] = func_8000367C(0x46, 0x80, 0x80, 0, -1);
                    func_80027884(D_80076558[D_800484F4], var_s1);
                    D_800484E8 = 0x14;
                    D_800484F4 = (s16)(D_800484F4 + 1) % 3;
                }
            } else {
                if (func_80003734(D_80076280[temp_s0]) != 1) {
                    temp_v0 = func_8000367C(temp_s0, 0x80, 0x80, 0, -1);
                    D_80076280[temp_s0] = temp_v0;
                    func_80027884(temp_v0, var_s1);
                }
            }
        }
    } else {
        func_8001749C();
    }
}
