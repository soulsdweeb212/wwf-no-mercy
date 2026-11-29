#include "common.h"

extern u8 D_80159990[];
extern s32 D_80097EC0;
extern s32 D_800A9950;
s32 func_800EBBF4();

s32 func_800ED924(u8 *arg0) {
    if (*(u16 *)(arg0 + 0x8A) & 0x800) {
        func_800EBBF4(arg0, arg0 + 0xFC);
        return 1;
    }
    return 0;
}


