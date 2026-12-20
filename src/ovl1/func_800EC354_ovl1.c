#include "common.h"

typedef struct {
    u8 pad0[0x2C];
    u16 unk2C[8];
    u8 unk3C[8];
} S80097EC0;

void func_800EBC40_ovl1(s32, s32, s32, s32);
u16 func_800EBEF8_ovl1(s32, s32);
u16 func_800EBF70_ovl1(s32);
u16 func_800EC168_ovl1(s32);
u16 func_800EC268_ovl1(s32);
extern S80097EC0 D_80097EC0;
#ifdef TARGET_PC
/* PC: D_8009ED10 is the four s16 at +4 of D_8009ED0C and D_800A6028 the four s32 at +0x70 of D_800A5FB8, the only
 * variables there (docs/port.md, "Names inside other objects"). */
extern s16 D_8009ED0C[];
extern s32 D_800A5FB8[];
#define D_8009ED10 (&D_8009ED0C[2])
#define D_800A6028 (&D_800A5FB8[0x70 / 4])
extern s32 D_800A4038[];
#else
extern s16 D_8009ED10[];
extern s32 D_800A4038[];
extern s32 D_800A6028[];
#endif
extern s32 D_800A8958[];
extern u8 D_800A9358[];
#ifdef TARGET_PC
/* PC: D_800A98E0 is the bytes at +0x18 of overlay 4's D_800A98C8, the only variable there (docs/port.md, "Names inside
 * other objects"). */
extern u8 D_800A98C8[];
#define D_800A98E0 (&D_800A98C8[0x18])
#else
extern u8 D_800A98E0[];
#endif
extern u16 D_800BD4D0[];

s32 func_800EC354_ovl1(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 r = 0;
    s32 k = -1;
    s32 a;
    s32 b;
    s32 c;

    if (!(arg1 & 0x8000)) {
        r = arg1;
    } else {
        switch (arg1 & 0x8F00) {
        case 0x8000:
            r = (D_80097EC0.unk2C[arg1 & 7] & 0xFFF) | (D_80097EC0.unk3C[arg1 & 7] << 12);
            if (arg1 <= 0x8001) {
                k = arg1 - 0x8000;
            }
            break;
        case 0x8400:
            r = func_800EBEF8_ovl1((D_800A4038[arg1 & 3] & 0xFFF) | (D_800A8958[arg1 & 3] << 12), 1);
            break;
        case 0x8100:
            r = func_800EBF70_ovl1(arg1 & 0xF);
            break;
        case 0x8200:
            r = func_800EC268_ovl1(arg1);
            break;
        case 0x8300:
            r = func_800EC168_ovl1(arg1);
            break;
        }
    }
    if (arg0 >= 0) {
        D_800BD4D0[arg0] = r & 0xFFF;
        D_800A9358[arg0] = (r >> 12) & 3;
        D_800A98E0[arg0] = arg3;
        if (arg0 < 4) {
            D_800A6028[arg0] = arg2;
            a = D_800BD4D0[arg0];
            b = D_800A9358[arg0];
            D_800A4038[arg0] = a;
            c = D_800A98E0[arg0];
            D_800A8958[arg0] = b;
            D_8009ED10[arg0] = c;

            func_800EBC40_ovl1(arg0, arg4, 0, k);
        }
    }
    return r;
}
