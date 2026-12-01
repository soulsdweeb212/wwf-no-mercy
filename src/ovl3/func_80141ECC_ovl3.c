#include "common.h"

s32 func_80141B58_ovl3(s32, u8 *);
void func_80141D50_ovl3(s32, s32, u8 *);

void func_80141ECC_ovl3(s32 arg0) {
    u8 colours[2];

    func_80141B58_ovl3(arg0, colours);
    func_80141D50_ovl3(arg0, 0xF, colours);
}
