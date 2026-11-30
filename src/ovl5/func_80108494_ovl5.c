#include "common.h"

typedef struct {
    char pad0[0x308];
    s32 unk308;
    char pad30C[0xC];
} Ent318;

extern Ent318 *D_8014E5BC;
extern s32 D_8014E5C4[];

void func_80108494_ovl5(s32 arg0) {
    D_8014E5BC[arg0].unk308 = D_8014E5C4[arg0];
}
