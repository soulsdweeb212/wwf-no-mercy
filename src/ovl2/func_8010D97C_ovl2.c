#include "common.h"

typedef struct {
    u16 unk0;
    u16 unk2;
} Unk8012588C;

extern u16 D_8012588E[];
extern s16 D_80125980[];

s16 func_8010D97C_ovl2(s32 arg0) {
    return D_80125980[(D_8012588E[arg0 * 2] >> 12) & 3];
}
