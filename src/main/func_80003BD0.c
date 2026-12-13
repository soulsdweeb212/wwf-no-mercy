#include "common.h"

typedef struct { s32 a, b, c, d; } S80003BD0;
extern u32 *D_80062C10;
extern u32 *D_80062C14;
extern char D_1BD150[];

/* func_80003BD0: fills the descriptor of the resource arg1 (the tables are func_80003AB0's). Suggested name:
 * getResourceInfo(info, id).
 * a is the ROM address of its data, b the ROM address where the next resource starts, c its size in RAM once loaded
 * (unpacked), and d its size in the ROM (b - a) when it is compressed, else 0. An id of 0 or above 0x4C02 hangs the
 * game in an endless loop.
 *
 *     e = D_80062C10[id - 1];  a = (e & ~1) + D_1BD150;  b = (D_80062C10[id] & ~1) + D_1BD150;
 *     c = D_80062C14[id - 1];  d = (e & 1) ? b - a : 0;
 *
 * So entry n of the offset table D_80062C10 is resource n + 1's offset from D_1BD150, the ROM address where the
 * resources start, with bit 0 set when it is compressed; D_80062C14 holds the unpacked sizes. 24 functions call it,
 * func_80003C94 (the loader) among them, 16 in main and the rest in overlays 1, 2, 4 and 5. */
void func_80003BD0(S80003BD0 *arg0, u16 arg1) {
    u32 *p;
    u32 f;
    if (arg1 == 0 || arg1 > 0x4C02) {
        for (;;) {}
    }
    arg1 = arg1 - 1;
    p = D_80062C10 + arg1;
    f = p[0];
    arg0->a = f;
    arg0->b = p[1];
    arg0->a &= ~1;
    arg0->b &= ~1;
    arg0->a += (s32)D_1BD150;
    arg0->b += (s32)D_1BD150;
    arg0->c = D_80062C14[arg1];
    if (f & 1) {
        arg0->d = arg0->b - arg0->a;
    } else {
        arg0->d = 0;
    }
}
