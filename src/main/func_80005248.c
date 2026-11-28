#include "common.h"

extern u8 D_80063270[];
extern s32 D_80063328;
extern u8 D_8006332C;
s32 func_80005034(s32);
void func_8000512C(void);
s32 func_8000516C(s32, s32);
s32 func_800051A8(void);
s32 func_80038DD0(u8 *, u8 *);
s32 func_80039010(u8 *, s32, s32, s32, s32);

s32 func_80005248(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 ret = 0;
    s32 i;

    if ((arg1 != 0 & arg0 >= 0) && arg0 < 4 && func_8000516C(arg2, arg3) == 1) {
        ret = func_80005034(arg0);
        if (ret == 0) {
            if ((D_80063328 = func_800051A8()) != 0 ||
                (D_80063328 = func_80039010(D_80063270, 0, arg2 & 0xFFFF, arg1, arg3 & 0xFFFF)) != 0 ||
                (D_80063328 = func_80038DD0(D_80063270, &D_8006332C)) != 0 ||
                !(D_8006332C & 1)) {
                if (D_80063328 != 0) {
                    ret |= 8;
                } else {
                    ret = 0x10;
                }
            }
        }
        func_8000512C();
        for (i = 0; i < arg3; i++) ;
    } else {
        ret |= 0x80;
    }
    return ret;
}
