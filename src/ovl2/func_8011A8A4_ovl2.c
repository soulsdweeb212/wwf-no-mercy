#include "common.h"

typedef struct {
    u8 pad0[0x16];
    u16 unk16;
} Unk80130360;

void func_801190D4_ovl2(s32);
extern Unk80130360 *D_80130360[];
extern s32 D_8015CCF8;
extern s32 D_8015CD3C;

s32 func_8011A8A4_ovl2(s32 arg0) {
    s32 max = D_80130360[D_8015CCF8]->unk16;

    if (arg0 < 0) {
        arg0 = 0;
    }
    if (max != 0) {
        if (arg0 >= max) {
            arg0 = max;
        }
    }
    func_801190D4_ovl2(arg0);
    D_8015CD3C = D_8015CCF8;
    return arg0;
}
