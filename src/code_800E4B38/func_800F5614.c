#include "common.h"

typedef struct T { u8 p0[0x9E]; s16 sel; s16 id; u8 p1[0xE9-0xA2]; u8 fa; u8 p2[7]; u8 fb; u8 p3[0x358-0xF2]; } T;
extern s32 D_80097EC0;
extern s32 D_800A9950;
extern T *D_8016B8E8;
extern T *D_8016B8EC;

s32 func_800F5614(void) {
    s32 i;
    T *t;

    if ((D_80097EC0 & 0x2000) && (D_800A9950 & 0x40 || !(D_8016B8E8->fa & 0x10)))
        return 1;
    if (!(D_80097EC0 & 0x1000))
        return 0;
    if (D_8016B8E8->fa & 1) {
        t = D_8016B8EC;
        for (i = 0; i < 4; i++, t++) {
            if (i != D_8016B8E8->sel && t->id != -1 &&
                (t->fa & 2) && (t->fb & 2))
                return 1;
        }
    }
    if (!(D_8016B8E8->fa & 2))
        return 0;
    if (D_8016B8E8->fb & 2)
        return 1;
    t = D_8016B8EC;
    for (i = 0; i < 4; i++, t++) {
        if (i != D_8016B8E8->sel && t->id != -1 &&
            (t->fa & 2) && (t->fb & 2))
            return 1;
    }
    return 0;
}
