#include "common.h"

u8 *func_8010CC10_ovl2(s32, s32);
extern s16 D_80106630;
extern u16 D_80125CC4[];
extern u8 D_80125CF4[];

u8 *func_8010CC38_ovl2(s32 arg0) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (arg0 >= D_80125CC4[i * 3] && arg0 <= D_80125CC4[i * 3 + 1]) {
            if (i != D_80106630) {
                break;
            }
            return func_8010CC10_ovl2(D_80125CC4[i * 3 + 2], arg0 - D_80125CC4[i * 3]);
        }
    }
    return D_80125CF4;
}
