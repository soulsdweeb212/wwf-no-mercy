#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C00C */
extern void func_8012C00C(void *, f32);
#endif
extern s32 func_80130170(void *);

void func_8013A63C(char *arg0, s32 arg1) {
    f32 f;

    if (arg1 != 0) {
        f = (f32)*(s16 *)(arg0 + 0xA2) / (f32)*(u8 *)(arg0 + 0x2EC) * 8.0 + 6.0;
    } else if (*(s16 *)(arg0 + 0xA4) > *(u8 *)(arg0 + 0x2F1)) {
        f = (f32)*(s16 *)(arg0 + 0xA2) / (f32)(*(u8 *)(arg0 + 0x2EC) - *(u8 *)(arg0 + 0x2F1)) * 8.0 + 6.0;
        arg1 = 1;
    }
    if (arg1 != 0) {
        func_8012C00C(arg0, f);
        if (func_80130170(arg0) != 0) {
            *(u16 *)(arg0 + 0x8A) |= 0x6000;
        }
    }
}
