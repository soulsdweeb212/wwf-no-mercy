#include "common.h"

extern u8 D_8014E1D0[];
extern u8 D_8014E1D4[];
extern u8 D_8014E1D8[];

typedef struct {
    s32 unk0;
    s32 unk4;
} Arg;

u8 *func_801293BC_ovl3(Arg *arg0) {
    if (arg0->unk4 & 0x80) {
        return D_8014E1D0;
    }
    if (arg0->unk4 & 0x200) {
        return D_8014E1D4;
    }
    return D_8014E1D8;
}
