#include "common.h"

extern u16 D_80133CA0[];

u8 *func_8010CC10_ovl2(s32 arg0, s32 arg1) {
    return D_80133CA0[arg1] + (u8 *)D_80133CA0;
}
