#include "common.h"

typedef struct {
    u8 pad0[0x11A];
    s16 unk11A;
    s16 unk11C;
    s16 unk11E;
} Game;

void func_801097E8_ovl3(s32, s32, s16 *, s16 *);
void func_80109878_ovl3(void);
extern s16 D_80147F30[];
extern Game D_800A9478;

s32 func_80109928_ovl3(s32 arg0) {
    s32 old = D_800A9478.unk11E;

    func_801097E8_ovl3(D_80147F30[arg0], D_80147F30[arg0], &D_800A9478.unk11A, &D_800A9478.unk11E);
    if (old != 0 || D_800A9478.unk11E != 0) {
        func_80109878_ovl3();
    }
    return -(D_800A9478.unk11E != 0);
}
