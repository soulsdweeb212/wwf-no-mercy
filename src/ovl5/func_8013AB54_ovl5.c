#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
    s16 x, y, z;
    s16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

#ifdef TARGET_PC
/* PC: the objects are port_decls.h's LayerObjects, and their pictures port.h's SpritePairs. */
typedef SpritePair Image;
typedef LayerObject Obj;
#else
typedef struct {
    s32 unk0;
    s32 unk4;
} Image;

/* A 2D object (0x13C bytes) of the menus' scene. */
typedef struct Obj {
    struct Obj *unk0;
    struct Obj *unk4;
    u8 unk8[0xC];
    Vtx *unk14;
    Gfx *unk18;
    u8 *unk1C;
    u8 unk20;
    u8 unk21;
    u8 unk22;
    s8 unk23;
    u8 pad24[0x80];
    f32 unkA4[4][4];
    Image unkE4;
    f32 unkEC;
    f32 unkF0;
    f32 unkF4;
    f32 unkF8;
    f32 unkFC;
    f32 unk100;
    s32 unk104;
    u8 pad108[0x30];
    u8 unk138;
    u8 pad139[3];
} Obj;
#endif

#define GW(pkt, a, b) \
    { \
        Gfx *_g = (Gfx *)(pkt); \
        _g->w0 = (u32)(a); \
        _g->w1 = (u32)(b); \
    }
#define gSPEndDisplayList(pkt) GW(pkt, 0xDF000000, 0)

Obj *func_80141D34_ovl5(s32, s32);
void func_80141E30_ovl5(Obj *, Obj *);
void func_80141E64_ovl5(Obj *, Obj *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001E08 */
void func_80001E08(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
#endif
void func_80141E98_ovl5(f32 (*)[4], f32, f32, f32, f32, f32);
void func_80140918_ovl5(Image *);
s32 func_8003D7C0(u8 *);
s32 func_80143628_ovl5(void *, s32, s32, u8 *, s32);
s32 func_80143070_ovl5(void *, s32, s32, u8 *, s32);
extern f32 D_8016CA38[4][4];

#ifdef TARGET_PC
/* PC: a whole version: the object is a LayerObject (port_decls.h), its fields by name. */
s32 func_8013AB54_ovl5(s32 layer, s32 index, s32 x, s32 y, s32 width, s32 height, u8 *text, u32 flags, s32 parent, s32 brother) {
    f32 m[4][4];
    s32 i, w, total, n;
    s32 dy;
    s32 mode;
    f32 scale;
    Vtx *v;
    Obj *object;
    Obj *relative;

    object = func_80141D34_ovl5(layer, index);
    if (object == NULL) {
        return -1;
    }
    if (parent != -1) {
        relative = func_80141D34_ovl5(layer, parent);
        if (relative == NULL) {
            return -1;
        }
        func_80141E30_ovl5(relative, object);
    } else if (brother != -1) {
        relative = func_80141D34_ovl5(layer, brother);
        if (relative == NULL) {
            return -1;
        }
        func_80141E64_ovl5(relative, object);
    }
    object->node.unk18 = 0x80;
    object->unk104 = 0;
    if (object->node.work != NULL) {
        object->node.work->unk24 = 0.0f;
    }
    gSPEndDisplayList(object->node.dl);
    object->node.unk19 = 1;
    object->x = x;
    object->y = y;
    object->angle = 0.0f;
    object->scaleX = 1.0f;
    object->scaleY = 1.0f;
    func_80141E98_ovl5(m, object->x, object->y, object->angle, object->scaleX, object->scaleY);
    func_80001E08(m, D_8016CA38, object->node.unk9C);
    func_80140918_ovl5(&object->picture);
    n = func_8003D7C0(text);
    if (n == 0) {
        return -1;
    }
    if (flags & 2) {
        width /= n;
    }
    mode = (flags & 0x2000) == 0;
    if (flags & 0x1000) {
        w = func_80143628_ovl5(&object->node, width, height, text, mode);
    } else {
        w = func_80143070_ovl5(&object->node, width, height, text, mode);
    }
    if (w == -1) {
        return -1;
    }
    total = w;
    if ((flags & 0x80) && w > 140) {
        scale = 140.0f / w;
        v = object->node.vtx;
        for (i = 0; i < object->node.unk1B; i++, v++) {
            v->x *= scale;
        }
        w = 140;
    }
    if ((flags & 0x20) && w > 100) {
        scale = 100.0f / w;
        v = object->node.vtx;
        for (i = 0; i < object->node.unk1B; i++, v++) {
            v->x *= scale;
        }
        w = 100;
    }
    if ((flags & 0x40) && w > 64) {
        scale = 64.0f / w;
        v = object->node.vtx;
        for (i = 0; i < object->node.unk1B; i++, v++) {
            v->x *= scale;
        }
        w = 64;
    }
    w >>= 1;
    dy = height >> 1;
    if (flags & 4) {
        v = object->node.vtx;
        if ((flags & 0x10) && w > 40) {
            w = 40;
        }
        for (i = 0; i < object->node.unk1B; i++, v++) {
            v->x -= w;
            v->y -= dy;
        }
    }
    return total + width;
}
#else
/* Makes object arg1 of a layer a line of text; returns where it ends, -1 if there is none. */
s32 func_8013AB54_ovl5(s32 arg0, s32 arg1, s32 x, s32 y, s32 width, s32 height, u8 *text, u32 flags, s32 parent, s32 brother) {
    f32 m[4][4];
    s32 i, w, total, n;
    s32 dy;
    s32 mode;
    f32 scale;
    Vtx *v;
    Obj *p;
    Obj *q;

    p = func_80141D34_ovl5(arg0, arg1);
    if (p == NULL) {
        return -1;
    }
    if (parent != -1) {
        q = func_80141D34_ovl5(arg0, parent);
        if (q == NULL) {
            return -1;
        }
        func_80141E30_ovl5(q, p);
    } else if (brother != -1) {
        q = func_80141D34_ovl5(arg0, brother);
        if (q == NULL) {
            return -1;
        }
        func_80141E64_ovl5(q, p);
    }
    p->unk20 = 0x80;
    p->unk104 = 0;
    if (p->unk1C != NULL) {
        *(s32 *)(p->unk1C + 0x24) = 0;
    }
    gSPEndDisplayList(p->unk18);
    p->unk21 = 1;
    p->unkEC = x;
    p->unkF0 = y;
    p->unkF4 = 0.0f;
    p->unkF8 = 1.0f;
    p->unkFC = 1.0f;
    func_80141E98_ovl5(m, p->unkEC, p->unkF0, p->unkF4, p->unkF8, p->unkFC);
    func_80001E08(m, D_8016CA38, p->unkA4);
    func_80140918_ovl5(&p->unkE4);
    n = func_8003D7C0(text);
    if (n == 0) {
        return -1;
    }
    if (flags & 2) {
        width /= n;
    }
    mode = (flags & 0x2000) == 0;
    if (flags & 0x1000) {
        w = func_80143628_ovl5(p->unk8, width, height, text, mode);
    } else {
        w = func_80143070_ovl5(p->unk8, width, height, text, mode);
    }
    if (w == -1) {
        return -1;
    }
    total = w;
    if ((flags & 0x80) && w > 140) {
        scale = 140.0f / w;
        v = p->unk14;
        for (i = 0; i < p->unk23; i++, v++) {
            v->x *= scale;
        }
        w = 140;
    }
    if ((flags & 0x20) && w > 100) {
        scale = 100.0f / w;
        v = p->unk14;
        for (i = 0; i < p->unk23; i++, v++) {
            v->x *= scale;
        }
        w = 100;
    }
    if ((flags & 0x40) && w > 64) {
        scale = 64.0f / w;
        v = p->unk14;
        for (i = 0; i < p->unk23; i++, v++) {
            v->x *= scale;
        }
        w = 64;
    }
    w >>= 1;
    dy = height >> 1;
    if (flags & 4) {
        v = p->unk14;
        if ((flags & 0x10) && w > 40) {
            w = 40;
        }
        for (i = 0; i < p->unk23; i++, v++) {
            v->x -= w;
            v->y -= dy;
        }
    }
    return total + width;
}
#endif
