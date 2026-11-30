#include "common.h"

typedef struct {
    s16 ob[3];
    u16 flag;
    s16 tc[2];
    u8 cn[4];
} Vtx;

/* Four vertices of a small picture in a line of text: arg1 mirrors or turns it, arg2 is its column and arg4 its size. */
void func_80143C00_ovl5(Vtx **arg0, u8 arg1, s32 arg2, f32 arg3, u8 arg4) {
    u16 tc[3][4][4][2] = {
        {
            { { 0, 0 }, { 16, 0 }, { 0, 16 }, { 16, 16 } },
            { { 0, 16 }, { 0, 0 }, { 16, 16 }, { 16, 0 } },
            { { 16, 16 }, { 0, 16 }, { 16, 0 }, { 0, 0 } },
            { { 0, 0 }, { 0, 16 }, { 16, 0 }, { 16, 16 } },
        },
        {
            { { 0, 0 }, { 48, 0 }, { 0, 16 }, { 48, 16 } },
            { { 0, 16 }, { 0, 0 }, { 48, 16 }, { 48, 0 } },
            { { 48, 16 }, { 0, 16 }, { 48, 0 }, { 0, 0 } },
            { { 48, 0 }, { 48, 16 }, { 0, 0 }, { 0, 16 } },
        },
        {
            { { 0, 0 }, { 32, 0 }, { 0, 16 }, { 32, 16 } },
            { { 0, 16 }, { 0, 0 }, { 32, 16 }, { 32, 0 } },
            { { 32, 16 }, { 0, 16 }, { 32, 0 }, { 0, 0 } },
            { { 32, 0 }, { 32, 16 }, { 0, 0 }, { 0, 16 } },
        },
    };
    s32 w;

    if (arg4 == 1) {
        w = 7;
    } else if (arg4 == 2) {
        w = 12;
    } else {
        w = 5;
    }
    (*arg0)->ob[0] = arg2 * 10 - w + arg3;
    (*arg0)->ob[1] = -5;
    (*arg0)->ob[2] = 0;
    (*arg0)->flag = 0;
    (*arg0)->tc[0] = tc[arg4][arg1][0][0] << 5;
    (*arg0)->tc[1] = tc[arg4][arg1][0][1] << 5;
    (*arg0)->cn[0] = 0xFF;
    (*arg0)->cn[1] = 0xFF;
    (*arg0)->cn[2] = 0xFF;
    (*arg0)->cn[3] = 0;
    (*arg0)++;
    (*arg0)->ob[0] = w + arg2 * 10 + arg3;
    (*arg0)->ob[1] = -5;
    (*arg0)->ob[2] = 0;
    (*arg0)->flag = 0;
    (*arg0)->tc[0] = tc[arg4][arg1][1][0] << 5;
    (*arg0)->tc[1] = tc[arg4][arg1][1][1] << 5;
    (*arg0)->cn[0] = 0xFF;
    (*arg0)->cn[1] = 0xFF;
    (*arg0)->cn[2] = 0xFF;
    (*arg0)->cn[3] = 0;
    (*arg0)++;
    (*arg0)->ob[0] = arg2 * 10 - w + arg3;
    (*arg0)->ob[1] = 5;
    (*arg0)->ob[2] = 0;
    (*arg0)->flag = 0;
    (*arg0)->tc[0] = tc[arg4][arg1][2][0] << 5;
    (*arg0)->tc[1] = tc[arg4][arg1][2][1] << 5;
    (*arg0)->cn[0] = 0xFF;
    (*arg0)->cn[1] = 0xFF;
    (*arg0)->cn[2] = 0xFF;
    (*arg0)->cn[3] = 0;
    (*arg0)++;
    (*arg0)->ob[0] = w + arg2 * 10 + arg3;
    (*arg0)->ob[1] = 5;
    (*arg0)->ob[2] = 0;
    (*arg0)->flag = 0;
    (*arg0)->tc[0] = tc[arg4][arg1][3][0] << 5;
    (*arg0)->tc[1] = tc[arg4][arg1][3][1] << 5;
    (*arg0)->cn[0] = 0xFF;
    (*arg0)->cn[1] = 0xFF;
    (*arg0)->cn[2] = 0xFF;
    (*arg0)->cn[3] = 0;
    (*arg0)++;
}
