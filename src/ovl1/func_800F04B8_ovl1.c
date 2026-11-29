#include "common.h"

typedef struct {
    s16 unk0;
    u8 unk2;
    s8 unk3;
    u8 unk4;
    u8 unk5;
} Key;

typedef struct {
    s32 unk0;
    Key *unk4;
} Track;

typedef struct {
    s16 frame;
    s16 index;
} Cursor;

void bcopy(void *, void *, s32);

void func_800F04B8_ovl1(Key *arg0, Track *arg1, Cursor *arg2) {
    Key *k = &arg1->unk4[arg2->index];

    if (k->unk5 == 0) {
        bcopy(k, arg0, 6);
        return;
    }
    arg0->unk0 = k[0].unk0 + (k[1].unk0 - k[0].unk0) * arg2->frame / k->unk5;
    arg0->unk2 = k[0].unk2 + (k[1].unk2 - k[0].unk2) * arg2->frame / k->unk5;
    arg0->unk3 = k[0].unk3 + (k[1].unk3 - k[0].unk3) * arg2->frame / k->unk5;
    arg0->unk4 = k[0].unk4 + (k[1].unk4 - k[0].unk4) * arg2->frame / k->unk5;
    arg2->frame++;
    if (arg2->frame >= k->unk5) {
        arg2->frame = 0;
        arg2->index++;
    }
}
