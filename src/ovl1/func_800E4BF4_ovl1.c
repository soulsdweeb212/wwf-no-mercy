#include "common.h"

extern u8 D_800F6140[];

u8 *func_800E4BF4_ovl1(u8 *arg0, u8 *arg1, s32 arg2) {
    s32 i;
    s32 pad[1];

    for (i = 0; i < arg2; i++) {
        u8 c = D_800F6140[*arg0];

        *arg1 = c;
        switch (c) {
            case 0x23:
            case 0x24:
            case 0x25:
            case 0x40:
                arg1[1] = c;
                arg1++;
                break;
        }
        arg0++;
        arg1++;
    }
    return arg1;
}
