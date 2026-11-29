#include "common.h"

extern u8 D_80159A30[], D_801599A4[], D_801599A8[];
#define F16(o) (*(s16 *)(D_80159A30 + (o)))
#define F32(a, o) (*(s32 *)((a) + (o)))

u16 func_800EE130(void) {
    s32 i;
    u16 r = 0;
    for (i = 3; i >= 0; i--) {
        s32 off = i * 0x358;
        r <<= 1;
        if (F16(off) != -1) {
            if (F32(D_801599A4, off) == 0xC4) r |= 1;
        }
    }
    for (i = 3; i >= 0; i--) {
        s32 off = i * 0x358;
        r <<= 1;
        if (F16(off) != -1) {
            if (F32(D_801599A4, off) == 0xBD && F32(D_801599A8, off) == 3) r |= 1;
        }
    }
    return r;
}
