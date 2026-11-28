#include "common.h"

extern u8 D_800A8BD4[];
s32 func_8001A948(s16 arg0) {
    if (D_800A8BD4[arg0 * 0x270] & 0x10) return 0;
    return 1;
}

typedef struct { u32 w0, w1; } G;
extern u16 D_80047EB2;
void func_8001AEE0(G *arg0) {
    G *g = arg0;
    G *p;
    p = g++;
    p->w0 = 0xE200001C;
    p->w1 = 0x504240;
    if (D_80047EB2 == 0) {
        p = g++;
        p->w0 = 0xFCFFC3FF;
        p->w1 = 0xFF84FE7F;
        p = g++;
        p->w0 = 0xE3000A01;
        p->w1 = 0;
    } else {
        p = g++;
        p->w0 = 0xFCFFC2A3;
        p->w1 = 0xF00CFE3F;
        p = g++;
        p->w0 = 0xE3000A01;
        p->w1 = 0x100000;
    }
}

struct E { u8 p0[2]; s16 x; u8 p1[11]; u8 y; };
struct V { u8 pad[2]; s8 n; u8 pad2[0x11]; struct E *e; };
void func_8001AF80(struct V *arg0, s8 arg1, s32 arg2) {
    s8 i = 0;
    struct E *e = arg0->e;
    if (arg0->n > 0) {
        do {
            s16 t = e->x;
            if (t >= 0x213) {
                e->x = arg2 + 0x21C;
            } else if (t >= 0x1A5) {
                e->x = arg2 + 0x1AE;
            } else if (t >= 0x137) {
                e->x = arg2 + 0x140;
            } else if (t >= 0xBF) {
                e->x = arg2 + 0xC8;
            } else {
                e->x = arg2 + 0x5A;
            }
            i++;
            e->y = arg1;
            e++;
        } while (i < arg0->n);
    }
}
