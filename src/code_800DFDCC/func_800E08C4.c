#include "common.h"

typedef struct SP {
    s16 x;
    u16 y;
    f32 ax;
    f32 ay;
    f32 sx;
    f32 sy;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} SP;
void func_800DC85C();
extern s8 D_80144C30;
extern char D_80157D30[];
extern char D_80157E10[];
extern char D_80157E48[];
extern char D_80157F28[];
extern s32 *D_80157D44;
extern s32 *D_80157E5C;
extern s8 D_80157F5C;
extern s8 D_80157F5D;

void func_800E08C4(void) {
    SP sp;

    if (D_80157F5C < 0) {
        if (D_80157F5D < 0x6E) {
            D_80157F5D += (0x6E - D_80157F5D) / 4 + 1;
        } else {
            *D_80157D44 |= 0x80;
            {
                s32 *p = D_80157E5C;
                s32 w = *p;
                D_80157F5D = 0x6E;
                *p = w | 0x80;
            }
        }
    } else if (D_80157F5D > 0) {
        D_80157F5D -= D_80157F5D / 4 - 1;
    }
    if (D_80157F5D != D_80144C30) {
        D_80144C30 = D_80157F5D;
        sp.x = D_80157F5D + 0x172;
        sp.y = 0xBE;
        sp.ax = 0.0f;
        sp.ay = 1.0f;
        sp.sx = 1.0f;
        sp.sy = 1.0f;
        sp.r = 0xFF;
        sp.g = 0xFF;
        sp.b = 0xFF;
        sp.a = 0xFF;
        func_800DC85C(D_80157E48, D_80157F28, &sp, D_80157F5D);
        sp.y -= 4;
        func_800DC85C(D_80157D30, D_80157E10, &sp);
    }
}
