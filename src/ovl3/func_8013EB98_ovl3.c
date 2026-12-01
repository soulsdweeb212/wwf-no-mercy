#include "common.h"

extern u8 D_8010555A[];
extern struct { s32 col; s32 row; s32 unk8; s32 pos; } D_801582A0;
void func_8013E500_ovl3(u8 *);

void func_8013EB98_ovl3(void) {
    u8 *p;

    if (D_8010555A[0] == 0) {
        D_801582A0.col = 15;
        D_801582A0.row = 5;
        return;
    }
    func_8013E500_ovl3(D_8010555A);
    if (D_8010555A[D_801582A0.pos] == 0) {
        D_801582A0.pos--;
        D_8010555A[D_801582A0.pos] = 0;
        return;
    }
    p = &D_8010555A[D_801582A0.pos];
    while (*p != 0) {
        p[0] = p[1];
        p++;
    }
}
