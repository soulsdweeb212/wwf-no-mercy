#include "common.h"

typedef struct {
    s16 unk0;
    u8 pad2[0xC - 2];
} Slot;

typedef struct {
    u8 pad0[0x128];
    Slot unk128[0x32];
} Game;

extern Game D_800A9478;
extern u16 D_8015A932;
void func_8013702C_ovl3(s32);

void func_80140590_ovl3(void) {
    func_8013702C_ovl3(D_800A9478.unk128[D_8015A932].unk0);
}
