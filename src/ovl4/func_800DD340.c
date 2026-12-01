#include "common.h"

typedef struct Sprite {
    u8 pad0[8];
    s16 w;
    s16 h;
} Sprite;

/* scene object; flags = its first work word */
typedef struct Spr {
    u8 pad0[0x14];
    s32 *flags;
} Spr;

typedef struct SprParam {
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
} SprParam;

typedef struct SprPair {
    Spr *spr;
    Sprite *tex;
} SprPair;

void func_800DC85C(Spr *out, Sprite *spr, SprParam *p);

s32 func_800DD340(SprPair *arg0, f32 y, s16 t) {
    SprParam p;
    Spr *a = arg0[0].spr;
    Spr *b = arg0[1].spr;
    Sprite *at = arg0[0].tex;
    Sprite *bt = arg0[1].tex;
    s32 r = 1;

    if (!(*a->flags & 0x80) || !(*b->flags & 0x80)) {
        r = 0;
        p.x = 0xF0;
        p.y = y;
        p.ax = 0.5f;
        p.ay = -0.2f;
        p.sx = 2.0f;
        p.sy = 1.5f;
        p.r = 0xFF;
        p.g = 0xFF;
        p.b = 0xFF;
        p.a = 0xFF;
        if (t < 6) {
            p.a = t * 32 + 0x5F;
            p.sx = 7.0 - t;
            func_800DC85C(a, at, &p);
            p.g = 0;
            p.b = 0;
            func_800DC85C(b, bt, &p);
            *a->flags |= 0x80;
            *b->flags &= ~0x80;
        } else if (t < 9) {
            func_800DC85C(a, at, &p);
            p.g = 0;
            p.b = 0;
            func_800DC85C(b, bt, &p);
            *a->flags &= ~0x80;
            *b->flags |= 0x80;
        } else if (t < 0x12) {
            func_800DC85C(a, at, &p);
            p.g = 0;
            p.b = 0;
            p.a = 0xFF - (t - 9) * 30;
            func_800DC85C(b, bt, &p);
            *a->flags &= ~0x80;
            *b->flags |= 0x80;
        } else {
            if (t < 0x18) {
                func_800DC85C(a, at, &p);
                p.g = 0;
                p.b = 0;
                p.a = 0;
                func_800DC85C(b, bt, &p);
            } else if (t < 0x1B) {
                p.a = 0xFF - (t - 0x18) * 90;
                func_800DC85C(a, at, &p);
                p.g = 0;
                p.b = 0;
                p.a = 0;
                func_800DC85C(b, bt, &p);
            } else {
                p.a = 0;
                func_800DC85C(a, at, &p);
                p.g = 0;
                p.b = 0;
                func_800DC85C(b, bt, &p);
                r = 1;
            }
            if (r) {
                *a->flags |= 0x80;
                *b->flags |= 0x80;
            } else {
                *a->flags &= ~0x80;
                *b->flags |= 0x80;
            }
        }
    }
    return r;
}
