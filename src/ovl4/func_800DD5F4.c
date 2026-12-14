#include "common.h"

#ifdef TARGET_PC /* on PC, port.h's records: their addresses take 8 bytes each */
typedef ModelPart Sprite;
typedef SceneNode Spr;
#else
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
#endif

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

typedef struct S800A945C {
    u8 pad0[6];
    s8 unk6;
} S800A945C;

extern S800A945C D_800A945C;

void func_800DC85C(Spr *out, Sprite *spr, SprParam *p);

s32 func_800DD5F4(SprPair *arg0, f32 x, s16 t, s16 k) {
    SprParam p;
    Spr *a = arg0[0].spr;
    Spr *b = arg0[1].spr;
    Sprite *at = arg0[0].tex;
    Sprite *bt = arg0[1].tex;
    s32 cr = 0;
    s32 cg = 0xFF;
    s32 cb = 0xAF;
    s32 r = 1;
    s32 dur;
    f32 step;
    f32 y = 16.0f;

    x -= 160.0f;
    if (D_800A945C.unk6 == 2) {
        if (k >= 0x13) {
            cr = 0xFF;
            cg = 0;
            cb = 0;
        } else if (k >= 0x10) {
            cr = 0xFF;
            cg = 0xFF;
            cb = 0;
        }
        if (k < 0xF || k == 0x14) {
            dur = 0x1C;
        } else if (k < 0x12) {
            dur = 0x3A;
        } else {
            dur = 0x58;
        }
    } else {
        if (k >= 9) {
            cr = 0xFF;
            cg = 0;
            cb = 0;
        } else if (k >= 6) {
            cr = 0xFF;
            cg = 0xFF;
            cb = 0;
        }
        if (k < 5 || k == 0xA) {
            dur = 0x1C;
        } else if (k < 8) {
            dur = 0x3A;
        } else {
            dur = 0x58;
        }
    }
#ifdef TARGET_PC
    if (!(a->work->key & 0x80)) {
#else
    if (!(*a->flags & 0x80)) {
#endif
        r = 0;
        p.x = x;
        p.y = y;
        p.ax = 0.5f;
        p.ay = 0.0f;
        p.sx = 1.5f;
        p.sy = 1.5f;
        p.r = 0xFF;
        p.g = 0xFF;
        p.b = 0xFF;
        p.a = 0xFF;
        if (t < 3) {
            p.a = 0;
            func_800DC85C(a, at, &p);
            p.a = 0xFF;
            func_800DC85C(b, bt, &p);
        } else if (t < 0x1E) {
            step = 9.0f;
            func_800DC85C(a, at, &p);
            p.r = 0xFF - (0xFF - cr) / 24 * (t - 3);
            p.g = 0xFF - (0xFF - cg) / 24 * (t - 3);
            p.b = 0xFF - (0xFF - cb) / 24 * (t - 3);
            p.a = 255.0f - (t - 3) * step;
            func_800DC85C(b, bt, &p);
        } else if (t < dur + 0x1E) {
            step = 0xFFU / dur;
            p.a = 255.0f - (t - 0x1E) * step;
            func_800DC85C(a, at, &p);
            p.r = cr;
            p.g = cg;
            p.b = cb;
            p.a = 0;
            func_800DC85C(b, bt, &p);
        } else {
            p.a = 0;
            func_800DC85C(a, at, &p);
            p.r = cr;
            p.g = cg;
            p.b = cb;
            func_800DC85C(b, bt, &p);
#ifdef TARGET_PC
            a->work->key |= 0x80;
            b->work->key |= 0x80;
#else
            *a->flags |= 0x80;
            *b->flags |= 0x80;
#endif
            r = 1;
        }
    }
    return r;
}
