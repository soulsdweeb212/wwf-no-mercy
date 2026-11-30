#include "common.h"

typedef struct {
    u8 pad0[0x2F2];
    s16 unk2F2;
    s16 unk2F4;
    u16 unk2F6;
    s16 unk2F8;
    u16 unk2FA;
    s16 unk2FC;
    s16 unk2FE;
    s16 unk300;
    u8 pad302[0x16];
} Obj;

extern s32 D_80104CD8[];
extern Obj *D_80106128;
extern s16 D_8015CD90[];

void func_8011E91C_ovl2(s32 arg0) {
    Obj *p = &D_80106128[arg0];

    p->unk2FE = D_80104CD8[arg0];
    p->unk300 = 2;
    if (p->unk2F2 == p->unk2FE) {
        D_8015CD90[arg0] = p->unk2FA - p->unk2F6;
    } else {
        D_8015CD90[arg0] = 1;
    }
}
