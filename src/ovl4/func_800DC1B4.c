#include "common.h"

typedef struct { u32 w0, w1; } Gfx_;

void func_800DC1B4(u8 *arg0) {
    Gfx_ *g = *(Gfx_ **)(arg0 + 0x18);
    Gfx_ *p0, *p1, *p2, *p3, *p4;
    *(s16 *)(arg0 + 8) = 1;
    *(s16 *)(arg0 + 0xA) = 1;
    p0 = g++;
    p1 = g++;
    p0->w0 = 0xE200001C; p0->w1 = 0x0F0A4000;
    p2 = g++;
    p1->w0 = 0xFCFFFFFF; p1->w1 = 0xFFFE793C;
    p2->w0 = 0xE3000A01; p2->w1 = 0;
    if (*(s32 *)(arg0 + 0x1C) != 0) {
        p3 = g++;
        p3->w0 = 0xDE010000;
        p3->w1 = *(s32 *)(arg0 + 0x1C) - 0x80000000;
    } else {
        p4 = g++;
        p4->w0 = 0xDF000000;
        p4->w1 = 0;
    }
}
