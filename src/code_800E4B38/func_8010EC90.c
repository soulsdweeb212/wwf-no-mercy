#include "common.h"

extern u8 *D_8015A6F0;
extern u8 *D_8016B8E8;
extern u32 D_8014D1F8[];
s32 func_800FCEB4(s32);
s32 func_800EBA84(void *, s32, s32, s32);
s32 func_8010EEE8(void *, s32, s32);
s32 func_8012F660(void *, s32);
s32 func_8012F848(void *, s32, s32);

void func_8010A9F4(void) {
    u8 *p = D_8015A6F0;
    if (*(s32 *)(p + 0x24) == 0xD && (*(s32 *)(D_8016B8E8 + 0x78) & 0x80)) {
        *(s16 *)(p + 0xE) = *(s32 *)p == 0x6F ? 4 : 8;
        *(s16 *)(p + 0xC) = *(s16 *)(p + 0xE);
        return;
    }
    func_800FCEB4(0);
}

void func_8010EC90(u8 *a) {
    u8 *s = *(u8 **)(a + 0x2C);
    switch (*(s32 *)(s + 0x18)) {
    case 0:
        func_8010EEE8(s, *(s16 *)(s + 0xCC), 0);
        func_8012F848(s, 0x2F17, 0);
        if (func_800EBA84(s, D_8014D1F8[*(s16 *)(s + 0xCC)], 0x155, 0) != 0) {
            *(s32 *)(s + 0x18) = *(s32 *)(s + 0x18) + 1;
        }
        break;
    case 1:
        func_8012F660(a, 0x46);
        break;
    }
}
