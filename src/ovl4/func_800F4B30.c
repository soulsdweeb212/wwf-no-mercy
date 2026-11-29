#include "common.h"

extern s32 D_80097EC0;
extern s32 func_800F4BAC(void);
extern s32 func_800F51E4(void);
extern s32 func_800F5614(void);
extern s32 func_800F5770(void);
extern s32 func_800F5E5C(void);

s32 func_800F4B30(void) {
    if (func_800F4BAC()) return 1;
    if (func_800F51E4()) return 1;
    if (func_800F5614() && func_800F5770()) return 1;
    if (D_80097EC0 & 0x8000) {
        if (func_800F5E5C()) return 1;
        goto no;
    }
no:
    return 0;
}
