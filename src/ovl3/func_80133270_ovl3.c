#include "common.h"

typedef struct Row {
    u8 unk0[9];
} Row;
typedef struct Game {
    char pad0[0x104];
    s32 unk104;
} Game;

extern Game D_800A9478;

s32 func_80133270_ovl3(Row *row) {
    s32 ret;

    ret = 0;
    if (row->unk0[3] == 1 && row->unk0[4] == row->unk0[3] && row->unk0[5] == row->unk0[4] && row->unk0[7] == row->unk0[5] &&
        row->unk0[8] != row->unk0[7] && !(D_800A9478.unk104 & 0x50)) {
        if (!(D_800A9478.unk104 & 0x200) ? (row->unk0[1] == 5 && row->unk0[2] >= 2) : row->unk0[2] != 0) {
            ret = -1;
        }
    }
    return ret;
}
