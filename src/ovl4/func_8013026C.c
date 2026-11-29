#include "common.h"

s32 func_8012F848(void *, s32, s32);
s32 func_8012FFF0(void *);
s32 func_80130180(void *);
s32 func_801301F4(void *, s32);
extern s16 D_8014DA98[];
void func_8013026C(u8 *arg0) {
    if (func_801301F4(arg0, 0) != 0) {
        *(u16 *)(arg0 + 0x88) |= 1;
        return;
    }
    func_8012FFF0(arg0);
    if (func_80130180(arg0) != 0) {
        func_8012F848(arg0, D_8014DA98[arg0[0x2EF]], 1);
    }
}
s32 func_8012ECA0(void *, s32, void *);
f32 func_8012ECD4(void *);
f32 func_8012EEE4(void *, void *);
