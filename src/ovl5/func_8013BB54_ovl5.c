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

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define GW(pkt, a, b) \
    { \
        Gfx *_g = (Gfx *)(pkt); \
        _g->w0 = (u32)(a); \
        _g->w1 = (u32)(b); \
    }
#define gSPEndDisplayList(pkt) GW(pkt, 0xDF000000, 0)
#define gDPNoParam(pkt, c) GW(pkt, _SHIFTL(c, 24, 8), 0)
#define gDPPipeSync(pkt) gDPNoParam(pkt, 0xE7)
#ifdef TARGET_PC
/* PC: the vertices' address goes into the command whole (port_dl_write_addr); the calls pass a pointer. */
#define gSPVertex(pkt, v, n, v0) \
    port_dl_write_addr((Gfx *)(pkt), _SHIFTL(0x01, 24, 8) | _SHIFTL(n, 12, 8) | _SHIFTL((v0) + (n), 1, 7), v)
#else
#define gSPVertex(pkt, v, n, v0) GW(pkt, _SHIFTL(0x01, 24, 8) | _SHIFTL(n, 12, 8) | _SHIFTL((v0) + (n), 1, 7), v)
#endif
#define TRI(a, b, c) (_SHIFTL((a) * 2, 16, 8) | _SHIFTL((b) * 2, 8, 8) | _SHIFTL((c) * 2, 0, 8))
#define gSP2Triangles(pkt, a, b, c, d, e, f) GW(pkt, _SHIFTL(0x06, 24, 8) | TRI(a, b, c), TRI(d, e, f))

Obj *func_80141D34_ovl5(s32, s32);
void func_80141E30_ovl5(Obj *, Obj *);
void func_80141E64_ovl5(Obj *, Obj *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 */
void *func_800007D4(s32);
#endif
void func_8000093C(void *);
u32 func_80034AE0(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001E08 */
void func_80001E08(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
#endif
void func_80141E98_ovl5(f32 (*)[4], f32, f32, f32, f32, f32);
void func_80140918_ovl5(Image *);
extern f32 D_8016CA38[4][4];

#define VTX(N, X, Y) \
    { \
        p->unk14[N].x = (X); \
        p->unk14[N].y = (Y); \
        p->unk14[N].z = 0; \
        p->unk14[N].flag = 0; \
        p->unk14[N].s = 0; \
        p->unk14[N].t = 0; \
        p->unk14[N].r = (colours[N] & 0xFF0000) >> 16; \
        p->unk14[N].g = (colours[N] & 0xFF00) >> 8; \
        p->unk14[N].b = colours[N] % 256; \
        p->unk14[N].a = (colours[N] & 0xFF000000) >> 24; \
    }

#ifdef TARGET_PC
static void set_coloured_corner(Vtx *corner, s32 x, s32 y, u32 colour) {
    corner->x = x;
    corner->y = y;
    corner->z = 0;
    corner->flag = 0;
    corner->s = 0;
    corner->t = 0;
    corner->r = (colour & 0xFF0000) >> 16;
    corner->g = (colour & 0xFF00) >> 8;
    corner->b = colour % 256;
    corner->a = (colour & 0xFF000000) >> 24;
}

/* PC: a whole version: the object is a LayerObject (port_decls.h), its fields by name, and gSPVertex takes the
 * vertices' address whole (above). */
void func_8013BB54_ovl5(s32 layer, s32 index, s32 x, s32 y, s32 w, s32 h, u32 *colours, s32 parent, s32 brother) {
    f32 m[4][4];
    Gfx *dl;
    Vtx *corners;
    Obj *object;
    Obj *relative;

    object = func_80141D34_ovl5(layer, index);
    if (object == NULL) {
        return;
    }
    if (parent != -1) {
        relative = func_80141D34_ovl5(layer, parent);
        if (relative == NULL) {
            return;
        }
        func_80141E30_ovl5(relative, object);
    } else if (brother != -1) {
        relative = func_80141D34_ovl5(layer, brother);
        if (relative == NULL) {
            return;
        }
        func_80141E64_ovl5(relative, object);
    }
    object->node.unk18 = 0x80;
    object->unk104 = 0;
    if (object->node.work != NULL) {
        object->node.work->unk24 = 0.0f;
    }
    dl = object->node.dl;
    gSPEndDisplayList(dl++);
    if (object->node.unk1B < 4) {
        if (object->node.vtx != NULL) {
            func_8000093C(object->node.vtx);
            object->node.vtx = NULL;
        }
        object->node.unk1B = 4;
        object->node.vtx = func_800007D4(object->node.unk1B * sizeof(Vtx));
    }
    object->node.unk19 = 1;
    object->x = x;
    object->y = y;
    object->angle = 0.0f;
    object->scaleX = 1.0f;
    object->scaleY = 1.0f;
    func_80141E98_ovl5(m, object->x, object->y, object->angle, object->scaleX, object->scaleY);
    func_80001E08(m, D_8016CA38, object->node.unk9C);
    func_80140918_ovl5(&object->picture);
    corners = object->node.vtx;
    if (w == 1 && h == 1) {
        set_coloured_corner(&corners[0], 0, 0, colours[0]);
        set_coloured_corner(&corners[1], 1, 0, colours[1]);
        set_coloured_corner(&corners[2], 0, 1, colours[2]);
        set_coloured_corner(&corners[3], 1, 1, colours[3]);
    } else if (w == 1) {
        set_coloured_corner(&corners[0], 0, -(h >> 1), colours[0]);
        set_coloured_corner(&corners[1], 1, -(h >> 1), colours[1]);
        set_coloured_corner(&corners[2], 0, h >> 1, colours[2]);
        set_coloured_corner(&corners[3], 1, h >> 1, colours[3]);
    } else if (h == 1) {
        set_coloured_corner(&corners[0], -(w >> 1), 0, colours[0]);
        set_coloured_corner(&corners[1], w >> 1, 0, colours[1]);
        set_coloured_corner(&corners[2], -(w >> 1), 1, colours[2]);
        set_coloured_corner(&corners[3], w >> 1, 1, colours[3]);
    } else {
        set_coloured_corner(&corners[0], -(w >> 1), -(h >> 1), colours[0]);
        set_coloured_corner(&corners[1], w >> 1, -(h >> 1), colours[1]);
        set_coloured_corner(&corners[2], -(w >> 1), h >> 1, colours[2]);
        set_coloured_corner(&corners[3], w >> 1, h >> 1, colours[3]);
    }
    dl = object->node.dl;
    GW(dl++, 0xE3000A01, 0);
    GW(dl++, 0xFCFFFFFF, 0xFFFE793C);
    GW(dl++, 0xE200001C, 0x00504240);
    gSPVertex(dl++, object->node.vtx, 4, 0);
    gSP2Triangles(dl++, 0, 2, 1, 1, 2, 3);
    gDPPipeSync(dl++);
    gSPEndDisplayList(dl++);
}
#else
/* Makes object arg1 of a layer a rectangle of w x h with a colour at each corner. */
void func_8013BB54_ovl5(s32 arg0, s32 arg1, s32 x, s32 y, s32 w, s32 h, u32 *colours, s32 parent, s32 brother) {
    f32 m[4][4];
    Gfx *dl;
    Obj *p;
    Obj *q;

    p = func_80141D34_ovl5(arg0, arg1);
    if (p == NULL) {
        return;
    }
    if (parent != -1) {
        q = func_80141D34_ovl5(arg0, parent);
        if (q == NULL) {
            return;
        }
        func_80141E30_ovl5(q, p);
    } else if (brother != -1) {
        q = func_80141D34_ovl5(arg0, brother);
        if (q == NULL) {
            return;
        }
        func_80141E64_ovl5(q, p);
    }
    p->unk20 = 0x80;
    p->unk104 = 0;
    if (p->unk1C != NULL) {
        *(s32 *)(p->unk1C + 0x24) = 0;
    }
    dl = p->unk18;
    gSPEndDisplayList(dl++);
    if (p->unk23 < 4) {
        if (p->unk14 != NULL) {
            func_8000093C(p->unk14);
            p->unk14 = NULL;
        }
        p->unk23 = 4;
        p->unk14 = func_800007D4(p->unk23 * sizeof(Vtx));
    }
    p->unk21 = 1;
    p->unkEC = x;
    p->unkF0 = y;
    p->unkF4 = 0.0f;
    p->unkF8 = 1.0f;
    p->unkFC = 1.0f;
    func_80141E98_ovl5(m, p->unkEC, p->unkF0, p->unkF4, p->unkF8, p->unkFC);
    func_80001E08(m, D_8016CA38, p->unkA4);
    func_80140918_ovl5(&p->unkE4);
    if (w == 1 && h == 1) {
        VTX(0, 0, 0);
        VTX(1, 1, 0);
        VTX(2, 0, 1);
        VTX(3, 1, 1);
    } else if (w == 1) {
        VTX(0, 0, -(h >> 1));
        VTX(1, 1, -(h >> 1));
        VTX(2, 0, h >> 1);
        VTX(3, 1, h >> 1);
    } else if (h == 1) {
        VTX(0, -(w >> 1), 0);
        VTX(1, w >> 1, 0);
        VTX(2, -(w >> 1), 1);
        VTX(3, w >> 1, 1);
    } else {
        VTX(0, -(w >> 1), -(h >> 1));
        VTX(1, w >> 1, -(h >> 1));
        VTX(2, -(w >> 1), h >> 1);
        VTX(3, w >> 1, h >> 1);
    }
    dl = p->unk18;
    GW(dl++, 0xE3000A01, 0);
    GW(dl++, 0xFCFFFFFF, 0xFFFE793C);
    GW(dl++, 0xE200001C, 0x00504240);
    gSPVertex(dl++, func_80034AE0(p->unk14), 4, 0);
    gSP2Triangles(dl++, 0, 2, 1, 1, 2, 3);
    gDPPipeSync(dl++);
    gSPEndDisplayList(dl++);
}
#endif
