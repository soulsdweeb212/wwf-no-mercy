#include "common.h"

typedef struct SP {
    s16 x;
    s16 y;
    f32 ax;
    f32 ay;
    f32 sx;
    f32 sy;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} SP;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800173C0 */
extern int func_800173C0(short);
#endif
extern void func_800DC85C(void *, void *, SP *);
extern short D_80144C1E[];
extern char D_80153788[];
extern char D_80153868[];
extern char D_80153914[];
extern char D_801539B4[];
extern int *D_8015379C;
extern short D_80153A84;
extern short D_80153A86;
extern short D_801594D0;

void func_800E01A4(short arg0) {
    SP p;

    if (D_801594D0 == 0 && (unsigned short)(arg0 - 1) < 3) {
        if (*D_8015379C & 0x80) {
            D_80153A84 = 0;
        }
        if (D_80153A84 != arg0) {
            func_800173C0(D_80144C1E[arg0]);
            D_80153A84 = arg0;
            D_80153A86 = 0;
            p.x = 0xF0;
            p.y = 0xA;
            p.ax = 0.5f;
            p.ay = 0.0f;
            p.sx = 1.0f;
            p.sy = 1.0f;
            p.r = 0xFF;
            p.g = 0xFF;
            p.b = 0xFF;
            p.a = 0xF;
            func_800DC85C(D_80153788, D_80153914 + arg0 * 0x34, &p);
            p.g = 0;
            p.b = 0;
            p.a = 0;
            func_800DC85C(D_80153868, D_801539B4 + D_80153A84 * 0x34, &p);
        }
    }
}
