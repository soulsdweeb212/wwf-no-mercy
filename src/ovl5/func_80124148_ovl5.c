#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    s16 count;
    u16 ids[9];
} Team; /* 0x16 bytes */

typedef struct {
    u8 pad0[0x4DC];
    s32 unk4DC;
    s16 unk4E0[1];
} Scene;

s32 func_800D9DE8_ovl1(s32, s32, s16 *);
s32 func_801214C8_ovl5(Team *, s32, s32);
extern s32 D_8016D9D4;
extern s32 D_80150504;
extern Team D_80150508[];

void func_80124148_ovl5(Scene *arg0, s8 *arg1) {
    Team *p;
    s32 i;
    s32 save = D_8016D9D4;

    D_8016D9D4 = 0;
    arg0->unk4DC = func_800D9DE8_ovl1(0, 0, arg0->unk4E0);
    D_80150504 = func_801214C8_ovl5(D_80150508, 0, 0);
    for (i = 0; i < D_80150504; i++) {
        p = &D_80150508[i];
        *arg1++ = p->unk0;
    }
    for (i = D_80150504; i < 12; i++) {
        *arg1++ = -1;
    }
    D_8016D9D4 = save;
}
