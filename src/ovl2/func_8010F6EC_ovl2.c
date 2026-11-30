#include "common.h"

void func_8010F0A4_ovl2(s32, s32);
void func_8010F5C0_ovl2(s32, s32);
extern s32 D_80104CD8[];
extern s32 D_801056E0;
extern s32 D_801064B0[];
extern s32 D_80106620[];

void func_8010F6EC_ovl2(s32 arg0) {
    s32 pad[0x14];
    s32 v = D_801056E0;

    if (D_801064B0[arg0] >= 0) {
        switch (v) {
        case -10:
        case -4:
            func_8010F0A4_ovl2(arg0, v);
            break;
        case -11:
            if (D_80106620[arg0] < 3) {
                func_8010F5C0_ovl2(arg0, v);
            }
            break;
        case -14:
            if (D_80104CD8[arg0] >= 0) {
                func_8010F5C0_ovl2(arg0, v);
            }
            break;
        case -9:
        case -8:
        case -5:
        case -3:
            func_8010F5C0_ovl2(arg0, v);
            break;
        }
    }
}
