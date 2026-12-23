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
    u8 *file;
    u16 *palette;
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
    u8 pad108[0x2C];
    s16 unk134;
    s16 unk136;
    u8 unk138;
    u8 pad139[3];
} Obj;
#endif

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define GW(pkt, a, b) \
    { \
        Gfx *_g = (Gfx *)(pkt); \
        _g->w0 = (u32)(a); \
        _g->w1 = (u32)(b); \
    }
#define gSPEndDisplayList(pkt) GW(pkt, 0xDF000000, 0)
#define gDPNoParam(pkt, c) GW(pkt, _SHIFTL(c, 24, 8), 0)
#define gDPPipeSync(pkt) gDPNoParam(pkt, 0xE7)
#define gDPLoadSync(pkt) gDPNoParam(pkt, 0xE6)
#define gDPTileSync(pkt) gDPNoParam(pkt, 0xE8)
#ifdef TARGET_PC
/* PC: the image's address goes into the command whole (port.h's port_dl_write_addr); the calls pass a pointer. */
#define gDPSetTextureImage(pkt, f, s, w, i) \
    port_dl_write_addr((Gfx *)(pkt), \
                       _SHIFTL(0xFD, 24, 8) | _SHIFTL(f, 21, 3) | _SHIFTL(s, 19, 2) | _SHIFTL((w)-1, 0, 12), i)
#else
#define gDPSetTextureImage(pkt, f, s, w, i) \
    GW(pkt, _SHIFTL(0xFD, 24, 8) | _SHIFTL(f, 21, 3) | _SHIFTL(s, 19, 2) | _SHIFTL((w)-1, 0, 12), i)
#endif
#define gDPSetTile(pkt, fmt, siz, line, tmem, tile, palette, cmt, maskt, shiftt, cms, masks, shifts) \
    GW(pkt, _SHIFTL(0xF5, 24, 8) | _SHIFTL(fmt, 21, 3) | _SHIFTL(siz, 19, 2) | _SHIFTL(line, 9, 9) | _SHIFTL(tmem, 0, 9), \
        _SHIFTL(tile, 24, 3) | _SHIFTL(palette, 20, 4) | _SHIFTL(cmt, 18, 2) | _SHIFTL(maskt, 14, 4) | _SHIFTL(shiftt, 10, 4) | \
        _SHIFTL(cms, 8, 2) | _SHIFTL(masks, 4, 4) | _SHIFTL(shifts, 0, 4))
#define gDPLoadTLUTCmd(pkt, tile, count) GW(pkt, _SHIFTL(0xF0, 24, 8), _SHIFTL(tile, 24, 3) | _SHIFTL(count, 14, 10))
#define gDPLoadBlock(pkt, tile, uls, ult, lrs, dxt) \
    GW(pkt, _SHIFTL(0xF3, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12), \
        _SHIFTL(tile, 24, 3) | _SHIFTL((MIN(lrs, 2047)), 12, 12) | _SHIFTL(dxt, 0, 12))
#define gDPSetTileSize(pkt, t, uls, ult, lrs, lrt) \
    GW(pkt, _SHIFTL(0xF2, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12), \
        _SHIFTL(t, 24, 3) | _SHIFTL(lrs, 12, 12) | _SHIFTL(lrt, 0, 12))
#define TXL2WORDS_4b(txls) MAX(1, ((txls) / 16))
#define CALC_DXT_4b(width) (((1 << 11) + TXL2WORDS_4b(width) - 1) / TXL2WORDS_4b(width))
#define gDPLoadTLUT(pkt, count, dram) \
    { \
        gDPSetTextureImage(pkt, 0, 2, 1, dram); \
        gDPTileSync(pkt); \
        gDPSetTile(pkt, 0, 0, 0, 256, 7, 0, 0, 0, 0, 0, 0, 0); \
        gDPLoadSync(pkt); \
        gDPLoadTLUTCmd(pkt, 7, (count)-1); \
        gDPPipeSync(pkt); \
    }
#define gDPLoadTextureBlock_4b(pkt, timg, fmt, width, height, pal, cms, cmt, masks, maskt, shifts, shiftt) \
    { \
        gDPSetTextureImage(pkt, fmt, 2, 1, timg); \
        gDPSetTile(pkt, fmt, 2, 0, 0, 7, pal, cmt, maskt, shiftt, cms, masks, shifts); \
        gDPLoadSync(pkt); \
        gDPLoadBlock(pkt, 7, 0, 0, (((width) * (height) + 3) >> 2) - 1, CALC_DXT_4b(width)); \
        gDPPipeSync(pkt); \
        gDPSetTile(pkt, fmt, 0, ((((width) >> 1) + 7) >> 3), 0, 0, pal, cmt, maskt, shiftt, cms, masks, shifts); \
        gDPSetTileSize(pkt, 0, 0, 0, ((width)-1) << 2, ((height)-1) << 2); \
    }
#ifdef TARGET_PC
/* PC: the vertices' address goes into the command whole (port_dl_write_addr); the calls pass a pointer. */
#define gSPVertex(pkt, v, n, v0) \
    port_dl_write_addr((Gfx *)(pkt), _SHIFTL(0x01, 24, 8) | _SHIFTL(n, 12, 8) | _SHIFTL((v0) + (n), 1, 7), v)
#else
#define gSPVertex(pkt, v, n, v0) GW(pkt, _SHIFTL(0x01, 24, 8) | _SHIFTL(n, 12, 8) | _SHIFTL((v0) + (n), 1, 7), v)
#endif
#define TRI(a, b, c) (_SHIFTL((a) * 2, 16, 8) | _SHIFTL((b) * 2, 8, 8) | _SHIFTL((c) * 2, 0, 8))
#define gSP2Triangles(pkt, a, b, c, d, e, f) GW(pkt, _SHIFTL(0x06, 24, 8) | TRI(a, b, c), TRI(d, e, f))
#define K0_TO_PHYS(x) ((u32)(x)-0x80000000)

Obj *func_80141D34_ovl5(s32, s32);
void func_80141E30_ovl5(Obj *, Obj *);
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
void func_801407C8_ovl5(s16 file, s16 palette, Image *out, s32 flags);
extern f32 D_8016CA38[4][4];

#define VTX(P, N, X, Y, S, T, R, G, B, A) \
    { \
        (P)->unk14[N].x = (X); \
        (P)->unk14[N].y = (Y); \
        (P)->unk14[N].z = 0; \
        (P)->unk14[N].flag = 0; \
        (P)->unk14[N].s = (S); \
        (P)->unk14[N].t = (T); \
        (P)->unk14[N].r = (R); \
        (P)->unk14[N].g = (G); \
        (P)->unk14[N].b = (B); \
        (P)->unk14[N].a = (A); \
    }
#define VTXC(N, X, Y) \
    VTX(p, N, X, Y, 0, 0, (colour & 0xFF0000) >> 16, (colour & 0xFF00) >> 8, colour % 256, (colour & 0xFF000000) >> 24)
#define VTXW(N, X, Y, S, T) VTX(q, N, X, Y, S, T, 255, 255, 255, 255)

/* Makes object id a header across the screen, as deep as y on the left (up to x) and as y2 on the right (from x2), and object id2 its
   textured edge of height h. */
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

static void set_picture_corner(Vtx *corner, s32 x, s32 y, s32 s, s32 t) {
    corner->x = x;
    corner->y = y;
    corner->z = 0;
    corner->flag = 0;
    corner->s = s;
    corner->t = t;
    corner->r = 255;
    corner->g = 255;
    corner->b = 255;
    corner->a = 255;
}

/* PC: a whole version: the object is a LayerObject (port_decls.h), its fields by name, and the commands take the
 * picture's and the vertices' addresses whole (gDPSetTextureImage and gSPVertex above). */
void func_8013CA58_ovl5(s32 layer, s32 id, s32 id2, s32 x, s32 y, s32 x2, s32 y2, s32 h, u32 colour, s16 file, s16 palette) {
    f32 m[4][4];
    u32 tw, th;
    Gfx *dl;
    Vtx *objectCorners;
    Vtx *childCorners;
    Obj *object;
    Obj *child;

    object = func_80141D34_ovl5(layer, id);
    if (object == NULL) {
        return;
    }
    child = func_80141D34_ovl5(layer, id2);
    if (child == NULL) {
        return;
    }
    func_80141E30_ovl5(object, child);
    object->node.unk18 = 0x80;
    child->node.unk18 = 0x80;
    object->unk104 = 0;
    child->unk104 = 0;
    if (object->node.work != NULL) {
        object->node.work->unk24 = 0.0f;
    }
    if (child->node.work != NULL) {
        child->node.work->unk24 = 0.0f;
    }
    gSPEndDisplayList(object->node.dl);
    gSPEndDisplayList(child->node.dl);
    if (object->node.unk1B < 6) {
        if (object->node.vtx != NULL) {
            func_8000093C(object->node.vtx);
            object->node.vtx = NULL;
        }
        object->node.unk1B = 6;
        object->node.vtx = func_800007D4(object->node.unk1B * sizeof(Vtx));
    }
    if (child->node.unk1B < 8) {
        if (child->node.vtx != NULL) {
            func_8000093C(child->node.vtx);
            child->node.vtx = NULL;
        }
        child->node.unk1B = 8;
        child->node.vtx = func_800007D4(child->node.unk1B * sizeof(Vtx));
    }
    object->node.unk19 = 1;
    object->x = 0.0f;
    object->y = 0.0f;
    object->angle = 0.0f;
    object->scaleX = 1.0f;
    object->scaleY = 1.0f;
    func_80141E98_ovl5(m, object->x, object->y, object->angle, object->scaleX, object->scaleY);
    func_80001E08(m, D_8016CA38, object->node.unk9C);
    child->node.unk19 = 1;
    child->x = 0.0f;
    child->y = 0.0f;
    child->angle = 0.0f;
    child->scaleX = 1.0f;
    child->scaleY = 1.0f;
    func_80141E98_ovl5(m, child->x, child->y, child->angle, child->scaleX, child->scaleY);
    func_80001E08(m, D_8016CA38, child->node.unk9C);
    func_80140918_ovl5(&object->picture);
    func_80140918_ovl5(&child->picture);
    func_801407C8_ovl5(file, palette, &child->picture, 0);
    tw = child->picture.tex[0];
    th = child->picture.tex[1];
    tw++;
    th++;
    objectCorners = object->node.vtx;
    childCorners = child->node.vtx;
    set_coloured_corner(&objectCorners[0], 0, 0, colour);
    set_coloured_corner(&objectCorners[1], 320, 0, colour);
    set_coloured_corner(&objectCorners[2], 0, y, colour);
    set_coloured_corner(&objectCorners[3], x, y, colour);
    set_coloured_corner(&objectCorners[4], x2, y2, colour);
    set_coloured_corner(&objectCorners[5], 320, y2, colour);
    set_picture_corner(&childCorners[0], 0, y, 0, 0);
    set_picture_corner(&childCorners[1], x, y, tw * 32, 0);
    set_picture_corner(&childCorners[2], x2, y2, tw * 32, 0);
    set_picture_corner(&childCorners[3], 320, y2, tw * 32, 0);
    set_picture_corner(&childCorners[4], 0, y + h, 0, th * 32);
    set_picture_corner(&childCorners[5], x, y + h, tw * 32, th * 32);
    set_picture_corner(&childCorners[6], x2, y2 + h, tw * 32, th * 32);
    set_picture_corner(&childCorners[7], 320, y2 + h, tw * 32, th * 32);
    dl = object->node.dl;
    GW(dl++, 0xE3000A01, 0);
    GW(dl++, 0xFCFFFFFF, 0xFFFE793C);
    GW(dl++, 0xE200001C, 0x00504240);
    gSPVertex(dl++, object->node.vtx, 6, 0);
    gSP2Triangles(dl++, 0, 4, 5, 0, 5, 1);
    gSP2Triangles(dl++, 0, 2, 3, 0, 3, 4);
    gDPPipeSync(dl++);
    gSPEndDisplayList(dl++);
    dl = child->node.dl;
    GW(dl++, 0xE3000A01, 0);
    GW(dl++, 0xFA000000, 1);
    GW(dl++, 0xFC40C281, 0xFF87F7FB);
    GW(dl++, 0xE3001001, 0x8000);
    gDPLoadTLUT(dl++, 16, child->picture.pal);
    gDPLoadTextureBlock_4b(dl++, child->picture.tex + 8, 2, tw, th, 0, 2, 2, 0, 0, 0, 0);
    gSPVertex(dl++, child->node.vtx, 8, 0);
    gSP2Triangles(dl++, 0, 4, 5, 0, 5, 1);
    gSP2Triangles(dl++, 1, 5, 6, 1, 6, 2);
    gSP2Triangles(dl++, 2, 6, 7, 2, 7, 3);
    gDPPipeSync(dl++);
    gSPEndDisplayList(dl++);
}
#else
void func_8013CA58_ovl5(s32 layer, s32 id, s32 id2, s32 x, s32 y, s32 x2, s32 y2, s32 h, u32 colour, s16 file, s16 palette) {
    f32 m[4][4];
    u32 tw, th;
    Gfx *dl;
    Obj *p;
    Obj *q;

    p = func_80141D34_ovl5(layer, id);
    if (p == NULL) {
        return;
    }
    q = func_80141D34_ovl5(layer, id2);
    if (q == NULL) {
        return;
    }
    func_80141E30_ovl5(p, q);
    p->unk20 = 0x80;
    q->unk20 = 0x80;
    p->unk104 = 0;
    q->unk104 = 0;
    if (p->unk1C != NULL) {
        *(s32 *)(p->unk1C + 0x24) = 0;
    }
    if (q->unk1C != NULL) {
        *(s32 *)(q->unk1C + 0x24) = 0;
    }
    gSPEndDisplayList(p->unk18);
    gSPEndDisplayList(q->unk18);
    if (p->unk23 < 6) {
        if (p->unk14 != NULL) {
            func_8000093C(p->unk14);
            p->unk14 = NULL;
        }
        p->unk23 = 6;
        p->unk14 = func_800007D4(p->unk23 * sizeof(Vtx));
    }
    if (q->unk23 < 8) {
        if (q->unk14 != NULL) {
            func_8000093C(q->unk14);
            q->unk14 = NULL;
        }
        q->unk23 = 8;
        q->unk14 = func_800007D4(q->unk23 * sizeof(Vtx));
    }
    p->unk21 = 1;
    p->unkEC = 0.0f;
    p->unkF0 = 0.0f;
    p->unkF4 = 0.0f;
    p->unkF8 = 1.0f;
    p->unkFC = 1.0f;
    func_80141E98_ovl5(m, p->unkEC, p->unkF0, p->unkF4, p->unkF8, p->unkFC);
    func_80001E08(m, D_8016CA38, p->unkA4);
    q->unk21 = 1;
    q->unkEC = 0.0f;
    q->unkF0 = 0.0f;
    q->unkF4 = 0.0f;
    q->unkF8 = 1.0f;
    q->unkFC = 1.0f;
    func_80141E98_ovl5(m, q->unkEC, q->unkF0, q->unkF4, q->unkF8, q->unkFC);
    func_80001E08(m, D_8016CA38, q->unkA4);
    func_80140918_ovl5(&p->unkE4);
    func_80140918_ovl5(&q->unkE4);
    func_801407C8_ovl5(file, palette, &q->unkE4, 0);
    tw = q->unkE4.file[0];
    th = q->unkE4.file[1];
    tw++;
    th++;
    VTXC(0, 0, 0);
    VTXC(1, 320, 0);
    VTXC(2, 0, y);
    VTXC(3, x, y);
    VTXC(4, x2, y2);
    VTXC(5, 320, y2);
    VTXW(0, 0, y, 0, 0);
    VTXW(1, x, y, tw * 32, 0);
    VTXW(2, x2, y2, tw * 32, 0);
    VTXW(3, 320, y2, tw * 32, 0);
    VTXW(4, 0, y + h, 0, th * 32);
    VTXW(5, x, y + h, tw * 32, th * 32);
    VTXW(6, x2, y2 + h, tw * 32, th * 32);
    VTXW(7, 320, y2 + h, tw * 32, th * 32);
    dl = p->unk18;
    GW(dl++, 0xE3000A01, 0);
    GW(dl++, 0xFCFFFFFF, 0xFFFE793C);
    GW(dl++, 0xE200001C, 0x00504240);
    gSPVertex(dl++, func_80034AE0(p->unk14), 6, 0);
    gSP2Triangles(dl++, 0, 4, 5, 0, 5, 1);
    gSP2Triangles(dl++, 0, 2, 3, 0, 3, 4);
    gDPPipeSync(dl++);
    gSPEndDisplayList(dl++);
    dl = q->unk18;
    GW(dl++, 0xE3000A01, 0);
    GW(dl++, 0xFA000000, 1);
    GW(dl++, 0xFC40C281, 0xFF87F7FB);
    GW(dl++, 0xE3001001, 0x8000);
    gDPLoadTLUT(dl++, 16, K0_TO_PHYS(q->unkE4.palette));
    gDPLoadTextureBlock_4b(dl++, K0_TO_PHYS(q->unkE4.file + 8), 2, tw, th, 0, 2, 2, 0, 0, 0, 0);
    gSPVertex(dl++, func_80034AE0(q->unk14), 8, 0);
    gSP2Triangles(dl++, 0, 4, 5, 0, 5, 1);
    gSP2Triangles(dl++, 1, 5, 6, 1, 6, 2);
    gSP2Triangles(dl++, 2, 6, 7, 2, 7, 3);
    gDPPipeSync(dl++);
    gSPEndDisplayList(dl++);
}
#endif
