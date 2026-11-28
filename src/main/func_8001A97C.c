#include "common.h"

struct T { s16 pad[4]; s16 v; };
extern struct T *D_8004918C[];
s32 func_8001A97C(s8 arg0) {
    return (D_8004918C[arg0]->v == 0) << 6;
}

struct U { u8 pad[0x1AC]; u8 f; u8 pad2[0x270 - 0x1AD]; };
extern u8 D_800A8BD4[];
s32 func_8001A948(s16 arg0) {
    return (D_800A8BD4[arg0 * 0x270] & 0x10) == 0;
}

extern u16 D_80047EB2;
void func_8001AEE0(s32 *g) {
    g[0] = 0xE200001C;
    g[1] = 0x504240;
    g += 2;
    if (D_80047EB2 == 0) {
        g[0] = 0xFCFFC3FF;
        g[1] = 0xFF84FE7F;
        g += 2;
        g[0] = 0xE3000A01;
        g[1] = 0;
    } else {
        g[0] = 0xFCFFC2A3;
        g[1] = 0xF00CFE3F;
        g += 2;
        g[0] = 0xE3000A01;
        g[1] = 0x100000;
    }
}

struct V { u8 pad[2]; s8 n; u8 pad2[0x11]; u8 *p; };
void func_8001AF80(u8 *arg0, s8 arg1, s32 arg2) {
    s8 i = 0;
    u8 *p;
    if (*(s8 *)(arg0 + 2) > 0) {
        p = *(u8 **)(arg0 + 0x14) + 0xF;
        do {
            s16 t = *(s16 *)(p - 0xD);
            if (t >= 0x213) {
                *(s16 *)(p - 0xD) = arg2 + 0x21C;
            } else if (t >= 0x1A5) {
                *(s16 *)(p - 0xD) = arg2 + 0x1AE;
            } else if (t >= 0x137) {
                *(s16 *)(p - 0xD) = arg2 + 0x140;
            } else if (t < 0xBF) {
                *(s16 *)(p - 0xD) = arg2 + 0x5A;
            } else {
                *(s16 *)(p - 0xD) = arg2 + 0xC8;
            }
            i++;
            *p = arg1;
            p += 0x10;
        } while (i < *(s8 *)(arg0 + 2));
    }
}
