#include "common.h"

typedef struct { char p0[0xC]; s32 w0C; char p10[4]; s32 kind; s32 w18; char p1c[0x66]; s16 h82; char p84[0x1A]; s16 h9E; char pa0[0x52]; u8 fF2; u8 fF3; u8 fF4; } S;
extern s32 D_80097EC0;
extern s32 D_800A9950;

void func_80137FD0(S *a) {
    s32 r;
    if ((D_80097EC0 & 0x2000) && !(D_800A9950 & 0x40) && a->w0C != a->h9E) {
        r = 0;
        switch (a->kind) {
        case 1:
            if (a->h82 & 2) r = 8;
            break;
        case 0x95:
            r = 0x10;
            if (a->w18 < 2) r = 8;
            break;
        case 0x1B:
            if (a->w18 == 1 && (a->h82 & 2)) r = 8;
            break;
        case 3:
            if ((a->h82 & 2) && a->w18 < 4) r = 8;
            break;
        case 9:
            r = 8;
            break;
        case 10:
            if (a->fF4 & 0xA) r = 0x10;
            break;
        }
        a->fF2 = (a->fF2 & 0xE7) | r;
    }
}
