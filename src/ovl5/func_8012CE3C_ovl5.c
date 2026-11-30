#include "common.h"

typedef struct {
    u8 pad0[0x2FE];
    s16 unk2FE;
    s16 unk300;
    u8 pad302[0x16];
} Man;
typedef struct {
    u8 pad0[0x4BC];
    Man *unk4BC;
} Scene;
extern u16 D_80150716;

void func_8012CE3C_ovl5(Scene *arg0, u32 arg1) {
    arg0->unk4BC[arg1].unk2FE = D_80150716 + (arg1 + 0x3322);
    arg0->unk4BC[arg1].unk300 = 1;
}
