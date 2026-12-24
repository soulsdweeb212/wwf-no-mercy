#include "common.h"

typedef struct {
    s16 x, y, z;
    u16 flag;
} Pos;

typedef struct {
    s32 unk0;
    Pos *unk4;
} Sub;

typedef struct {
    u8 pad0[0x68];
    Sub *unk68;
} Obj;

extern u16 D_800F670A[][2];

s32 func_800DD740_ovl1(s32);
void func_80129144_ovl3(s32 *, Pos *, s32, s32, s32, s32, s32);

/* func_80129320_ovl3 - name: drawMoveName(gfx, part, index, row, offsetY, flags)
 *
 * Draws the move name character D_800F670A[row][0] + index in the box's cell from point 14.
 */
void func_80129320_ovl3(s32 *arg0, Obj *arg1, s32 arg2, u8 arg3, s32 arg4, s32 arg5) {
    s32 g;
    Pos *p;

    g = *arg0;
    p = arg1->unk68->unk4;
    func_80129144_ovl3(&g, p + 14, 1, func_800DD740_ovl1(D_800F670A[arg3][0] + arg2), 0x90, arg4, arg5 | 0x8030);
    *arg0 = g;
}
