#include "common.h"

typedef struct { s8 unk0; s8 unk1; s8 unk2[4]; s16 unk6; } Slot;
typedef struct { u8 pad0[0x40]; s32 unk40; s32 unk44; u8 pad48[0x18]; u16 unk60; u8 pad62[0x26]; } El;
extern El *D_8015B2FC;

void func_8010C8D4_ovl3(Slot *arg0, s32 arg1) {
    El *el = &D_8015B2FC[arg1];
    s32 i;

    el->unk60 = 0xFFFF;
    el->unk40 = 0;
    el->unk44 = 0;
    arg0->unk0 = 0;
    arg0->unk1 = 0;
    arg0->unk6 = 0;
    for (i = 0; i < 4; i++) {
        arg0->unk2[i] = 0;
    }
}
