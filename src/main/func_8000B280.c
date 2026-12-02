#include "common.h"

s32 *func_800007D4(s32);
s32 func_8000B004();
s32 func_8000B1FC();
s32 func_8000B250();
s32 bzero(s32 *, s32);
extern s32 *D_80047E90;
extern s32 *D_80047E94;
extern s32 D_80069670;
extern s32 D_800696C0;

void func_8000B280(void) {
    s32 *temp_v0;
    s32 *temp_v0_2;

    bzero(&D_80069670, 0x4E);
    bzero(&D_800696C0, 0xD8);
    if (D_80047E90 == NULL) {
        temp_v0 = func_800007D4(0x46E0);
        D_80047E94 = temp_v0;
        bzero(temp_v0, 0xD8);
        temp_v0_2 = func_800007D4(0x6660);
        D_80047E90 = temp_v0_2;
        bzero(temp_v0_2, 0x4E);
    }
    func_8000B1FC();
    func_8000B004();
    func_8000B250();
}
