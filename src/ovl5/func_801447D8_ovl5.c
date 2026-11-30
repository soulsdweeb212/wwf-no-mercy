#include "common.h"

typedef struct {
    s16 ob[3];
    u16 flag;
    s16 tc[2];
    u8 cn[4];
} Vtx;

typedef struct {
    s32 row;
    s32 col;
} Pos;

typedef struct {
    s16 v[4][2];
} Corners;

extern Corners D_8014E098;

/* Four vertices for a glyph quad at (arg2, arg3), arg4 wide and arg5 high, with colour arg6 (0x00RRGGBB). */
void func_801447D8_ovl5(Pos arg0, Vtx *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, u32 arg6) {
    Corners c = D_8014E098;
    s32 i = 0;
    s32 t = 0;
    s32 r = (arg6 >> 16) & 0xFF;
    s32 g = (arg6 >> 8) & 0xFF;
    s32 s = arg0.col * 0x18;

    for (; i < 4; arg1++, i++) {
        arg1->ob[0] = arg2 + arg4 * c.v[i][0];
        arg1->ob[1] = arg3 + arg5 * c.v[i][1];
        arg1->ob[2] = 0;
        arg1->flag = 0;
        arg1->tc[0] = (s + c.v[i][0] * 0x17) << 5;
        arg1->tc[1] = (t + c.v[i][1] * 0x17) << 5;
        arg1->cn[0] = r;
        arg1->cn[1] = g;
        arg1->cn[2] = arg6;
        arg1->cn[3] = 0;
    }
}
