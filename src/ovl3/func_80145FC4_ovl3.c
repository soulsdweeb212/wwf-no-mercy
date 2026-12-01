#include "common.h"

typedef struct {
    u8 pad0[0x112];
    s16 unk112;
} Game;

typedef struct {
    u8 place;
    u8 player;
} Standing;

extern Game D_800A9478;
void func_80145504_ovl3(s32 *, s32 *, s32);

void func_80145FC4_ovl3(Standing *arg0) {
    s32 points[12];
    s32 ids[12];
    s32 i;
    s32 last;
    s32 place;

    func_80145504_ovl3(ids, points, D_800A9478.unk112);
    place = 1;
    last = points[0];
    for (i = 0; i < D_800A9478.unk112; i++) {
        if (points[i] < last) {
            last = points[i];
            place = i + 1;
        }
        arg0[i].place = place;
        arg0[i].player = ids[i];
    }
}
