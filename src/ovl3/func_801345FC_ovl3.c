#include "common.h"

typedef struct {
    u8 pad0[0x70];
    s32 unk70[4];
} Unk800A5FB8;

typedef struct {
    u8 pad0[0xF8];
    u8 unkF8[4][8];
} Unk80097EC0;

extern s32 D_800A4038[];
extern s32 D_800A8958[];
extern Unk800A5FB8 D_800A5FB8;
extern Unk80097EC0 D_80097EC0;
void func_80109238_ovl3(u8 *);

void func_801345FC_ovl3(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800A4038[i] = -1;
        D_800A8958[i] = -1;
        D_800A5FB8.unk70[i] = -1;
        func_80109238_ovl3(D_80097EC0.unkF8[i]);
    }
}
