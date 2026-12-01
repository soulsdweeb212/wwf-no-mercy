#include "common.h"

typedef struct {
    u8 pad0[0x112];
    s16 unk112;
} Game;

typedef struct {
    u8 pad0[0x1C];
    s32 unk1C;
} Bracket;

typedef struct {
    u8 pad0[0x14];
    Bracket unk14;
} S800A10E4;

extern Game D_800A9478;
extern S800A10E4 D_800A10E4;
extern s32 D_80158344;
s32 func_80147A20_ovl3(Bracket *, s8, s16 (*)[2]);

s32 func_8010FBE4_ovl3(s16 (*arg0)[2]) {
    s16 pos[3][2];
    s32 r;

    if (D_800A10E4.unk14.unk1C == D_800A9478.unk112 - 2 && D_800A9478.unk112 >= 9) {
        s32 side = D_80158344;

        arg0[1][1] = 0x18;
        arg0[1][0] = 0;
        if (side == 1) {
            func_80147A20_ovl3(&D_800A10E4.unk14, D_800A9478.unk112 - 4, pos);
            r = 1;
        } else {
            func_80147A20_ovl3(&D_800A10E4.unk14, D_800A9478.unk112 - 3, pos);
            r = 0;
        }
        arg0[0][0] = pos[2][0];
        arg0[0][1] = pos[2][1];
    } else {
        func_80147A20_ovl3(&D_800A10E4.unk14, D_800A10E4.unk14.unk1C, pos);
        arg0[1][0] = pos[2][0];
        arg0[1][1] = pos[2][1];
        if (pos[0][0] != pos[1][0]) {
            if ((pos[0][0] < 0 && pos[0][0] < pos[1][0]) || (pos[0][0] > 0 && pos[1][0] < pos[0][0])) {
                pos[0][0] = pos[1][0];
            } else {
                pos[1][0] = pos[0][0];
            }
        }
        if (D_80158344 == 1) {
            arg0[0][0] = pos[0][0];
            arg0[0][1] = pos[0][1];
            r = 1;
        } else {
            arg0[0][0] = pos[1][0];
            arg0[0][1] = pos[1][1];
            r = 0;
        }
    }
    return r;
}
