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
#define gSP1Triangle(pkt, a, b, c) GW(pkt, _SHIFTL(0x05, 24, 8) | TRI(a, b, c), 0)
#define gSP2Triangles(pkt, a, b, c, d, e, f) GW(pkt, _SHIFTL(0x06, 24, 8) | TRI(a, b, c), TRI(d, e, f))

typedef struct {
    s32 x, y;
} Pt;

Obj *func_80141D34_ovl5(s32, s32);
void func_80141E30_ovl5(Obj *, Obj *);
void func_80141E64_ovl5(Obj *, Obj *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 */
void *func_800007D4(s32);
#endif
void func_8000093C(void *);
u32 func_80034AE0(void *);
f32 func_800055D8(f32, f32);
f32 func_80034EF0(f32);
f32 func_80036460(f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001E08 */
void func_80001E08(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
#endif
void func_80141E98_ovl5(f32 (*)[4], f32, f32, f32, f32, f32);
void func_80140918_ovl5(Image *);
extern f32 D_8016CA38[4][4];

#define VTX(V, X, Y, C, C2) \
    { \
        (V)->x = (X); \
        (V)->y = (Y); \
        (V)->z = 0; \
        (V)->flag = 0; \
        (V)->s = 0; \
        (V)->t = 0; \
        (V)->r = ((C) & 0xFF0000) >> 16; \
        (V)->g = ((C) & 0xFF00) >> 8; \
        (V)->b = (C2) % 256; \
        (V)->a = ((C) & 0xFF000000) >> 24; \
    }

#ifdef TARGET_PC
/* PC: a whole version: the object is a LayerObject (port_decls.h), its fields by name, and gSPVertex takes the
 * vertices' address whole (above). */
void func_8013C4B4_ovl5(s32 layer, s32 index, s32 n, Pt *pts, u32 *colours, s32 width, s32 parent, s32 brother) {
    f32 m[4][4];
    s32 i;
    f32 angle;
    f32 dx, dy;
    Vtx *v;
    Gfx *dl;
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
    gSPEndDisplayList(object->node.dl);
    if (object->node.unk1B < n * 4 - 4) {
        if (object->node.vtx != NULL) {
            func_8000093C(object->node.vtx);
            object->node.vtx = NULL;
        }
        object->node.unk1B = n * 4 - 4;
        object->node.vtx = func_800007D4(object->node.unk1B * sizeof(Vtx));
    }
    object->node.unk19 = 1;
    object->x = 0.0f;
    object->y = 0.0f;
    object->angle = 0.0f;
    object->scaleX = 1.0f;
    object->scaleY = 1.0f;
    func_80141E98_ovl5(m, object->x, object->y, object->angle, object->scaleX, object->scaleY);
    func_80001E08(m, D_8016CA38, object->node.unk9C);
    func_80140918_ovl5(&object->picture);
    v = object->node.vtx;
    for (i = 0; i < n * 4 - 4; i += 4) {
        angle = func_800055D8(pts[1].y - pts[0].y, pts[1].x - pts[0].x);
        dx = -func_80036460(angle) * width + 0.9f;
        dy = func_80034EF0(angle) * width + 0.9f;
        VTX(v, pts[0].x, pts[0].y, colours[0], colours[0]);
        v++;
        VTX(v, pts[0].x + dx, pts[0].y + dy, colours[0], colours[0]);
        v++;
        VTX(v, pts[1].x, pts[1].y, colours[1], colours[0]);
        v++;
        VTX(v, pts[1].x + dx, pts[1].y + dy, colours[1], colours[0]);
        v++;
        pts++;
        colours++;
    }
    dl = object->node.dl;
    GW(dl++, 0xE3000A01, 0);
    GW(dl++, 0xFCFFFFFF, 0xFFFE793C);
    GW(dl++, 0xE200001C, 0x00504240);
    gSPVertex(dl++, object->node.vtx, n * 4 - 4, 0);
    for (i = 0; i < n * 4 - 4; i += 4) {
        gSP2Triangles(dl++, i, i + 1, i + 2, i + 1, i + 3, i + 2);
        if (i + 4 < n * 4 - 4) {
            gSP1Triangle(dl++, i + 2, i + 3, i + 5);
        }
    }
    gDPPipeSync(dl++);
    gSPEndDisplayList(dl++);
}
#else
/* Makes object arg1 of a layer a line through n points, each with its colour (blue is always the first one's of the two). */
void func_8013C4B4_ovl5(s32 arg0, s32 arg1, s32 n, Pt *pts, u32 *colours, s32 width, s32 parent, s32 brother) {
    f32 m[4][4];
    s32 i;
    f32 angle;
    f32 dx, dy;
    Vtx *v;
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
    gSPEndDisplayList(p->unk18);
    if (p->unk23 < n * 4 - 4) {
        if (p->unk14 != NULL) {
            func_8000093C(p->unk14);
            p->unk14 = NULL;
        }
        p->unk23 = n * 4 - 4;
        p->unk14 = func_800007D4(p->unk23 * sizeof(Vtx));
    }
    p->unk21 = 1;
    p->unkEC = 0.0f;
    p->unkF0 = 0.0f;
    p->unkF4 = 0.0f;
    p->unkF8 = 1.0f;
    p->unkFC = 1.0f;
    func_80141E98_ovl5(m, p->unkEC, p->unkF0, p->unkF4, p->unkF8, p->unkFC);
    func_80001E08(m, D_8016CA38, p->unkA4);
    func_80140918_ovl5(&p->unkE4);
    v = p->unk14;
    for (i = 0; i < n * 4 - 4; i += 4) {
        angle = func_800055D8(pts[1].y - pts[0].y, pts[1].x - pts[0].x);
        dx = -func_80036460(angle) * width + 0.9f;
        dy = func_80034EF0(angle) * width + 0.9f;
        VTX(v, pts[0].x, pts[0].y, colours[0], colours[0]);
        v++;
        VTX(v, pts[0].x + dx, pts[0].y + dy, colours[0], colours[0]);
        v++;
        VTX(v, pts[1].x, pts[1].y, colours[1], colours[0]);
        v++;
        VTX(v, pts[1].x + dx, pts[1].y + dy, colours[1], colours[0]);
        v++;
        pts++;
        colours++;
    }
    dl = p->unk18;
    GW(dl++, 0xE3000A01, 0);
    GW(dl++, 0xFCFFFFFF, 0xFFFE793C);
    GW(dl++, 0xE200001C, 0x00504240);
    gSPVertex(dl++, func_80034AE0(p->unk14), n * 4 - 4, 0);
    for (i = 0; i < n * 4 - 4; i += 4) {
        gSP2Triangles(dl++, i, i + 1, i + 2, i + 1, i + 3, i + 2);
        if (i + 4 < n * 4 - 4) {
            gSP1Triangle(dl++, i + 2, i + 3, i + 5);
        }
    }
    gDPPipeSync(dl++);
    gSPEndDisplayList(dl++);
}
#endif
