#include "common.h"

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
    s8 unk38;
} S800AA050;

typedef struct {
    u8 unk0[0x16];
    u8 unk16[0x16];
    u8 unk2C;
    u8 unk2D;
    u8 unk2E;
    u16 unk30;
    u8 pad32[4];
} Rec;

extern S800AA050 D_800AA050;
extern Rec D_80158170[];
extern u16 D_8015039C[][6];

s32 func_80139E1C_ovl3(void) {
    Rec *r = &D_80158170[D_800AA050.unk38];
    u16 *q = D_8015039C[r->unk2C];
    s32 i;

    for (i = 0; i < 4; i++) {
        if (r->unk30 < q[i + 1]) {
            break;
        }
    }
    return i * 2;
}
