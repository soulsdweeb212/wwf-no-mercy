#include "common.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Item;

typedef struct {
    Item *unk0;
    u16 unk4;
    u16 unk6;
} ItemList;

Item *func_801288B4_ovl3(ItemList *arg0, s32 arg1) {
    s32 i;

    for (i = 0; i < arg0->unk6; i++) {
        if (arg0->unk0[i].unk0 == arg1) {
            return &arg0->unk0[i];
        }
    }
    return arg0->unk0;
}
