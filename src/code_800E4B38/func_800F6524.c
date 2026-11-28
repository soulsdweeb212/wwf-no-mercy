#include "common.h"

typedef struct { s32 a, b, c; } V12;
s32 func_800FCEB4(s32);
s32 func_8012E040(s32);
f32 func_8012EA74(void *, void *);
extern s32 D_80097EC0;
extern V12 D_8014D1A8[];
extern f64 D_8014F070;
extern f64 D_8014F0A0;
extern u8 *D_80159618;
extern u8 *D_8015A6F0;
extern u8 D_80162A80;
extern s32 D_8016B594;
extern u8 *D_8016B8E8;
extern u8 *D_8016B92C;
extern u8 D_8016B9C0[];
extern f32 D_8016B9C8;
#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))

s32 func_800F6524(void) {
    f32 r;
    u8 *p;

    if (F(D_8016B8E8, u16, 0x82) & 4) {
        func_800FCEB4(0);
        return 0;
    }
    if (F(D_8016B8E8, u8, 0xE9) & 0x10 && (F(D_80159618, u16, 0x82) & 4) && (D_80162A80 & 1)) {
        if (D_8016B594 < 4) return 0;
    }
    if (D_8016B9C8 > D_8014F070) return 0;
    if (D_80097EC0 & 0x2000) {
        switch (F(D_8016B92C, s32, 0x14)) {
        case 0x42:
        case 0x43:
        case 0x44:
        case 0x46:
        case 0x47:
        case 0x4A:
            return 0;
        case 0x45:
        case 0x48:
        case 0x49:
            break;
        }
    }
    r = func_8012EA74(D_8016B9C0, &D_8014D1A8[F(D_8015A6F0, s16, 0x52)]);
    p = D_8015A6F0;
    if (!(r < (f64)F(F(p, u8 *, 0x8C), f32, 0x58) + D_8014F0A0)) return 0;
    if (F(p, s16, 0x50) >= 0x3D || func_8012E040(0x64)) {
        func_800FCEB4(0x41);
        return 1;
    }
    return 0;
}
