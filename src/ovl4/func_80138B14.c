#include "common.h"

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))
extern s32 D_80097EC0;
extern s32 D_800A9950;
extern char D_80159990[];
s32 func_80137D90(void *);
s32 func_80138C54(void *);
s32 func_80138B14(s32 arg0) {
    u8 *p = D_80159990 + arg0 * 0x358;
    u16 h;
    if (D_80097EC0 & 0x2000) {
        if (!(D_800A9950 & 0x40) && !(F(p, u8, 0xE9) & 0x10) && F(p, s32, 0xC) != F(p, s16, 0x9E)) {
            h = F(p, u16, 0x96);
            if (h & 0xC0) {
                if (!(h & 0x400)) return 1;
            } else if (func_80137D90(p) || func_80138C54(p)) {
                return 1;
            }
        }
    }
    return 0;
}
