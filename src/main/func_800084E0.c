#include "common.h"

extern s32 func_80007E40(u8);
extern u8 D_80045880[], D_800458C0[], D_80064260[], D_80065060[], D_80065E60[];

s32 func_80008630(s32 c);

u8 *func_800084E0(u8 *a, s32 f) {
    s32 i = func_80007E40(*a);
    if (f & 0x8000) {
        if (i >= 0) return D_80065E60 + i * 0x45;
        return D_800458C0;
    }
    if (f & 0x2000) {
        if (i < 0) goto neg;
        return D_80065060 + i * 0x1E;
    }
    if (i < 0) {
neg:
        return D_80045880;
    }
    return D_80064260 + i * 0x1E;
}
