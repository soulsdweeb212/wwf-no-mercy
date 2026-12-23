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
#define TXL2WORDS_8b(txls) MAX(1, (txls) / 8)
#define CALC_DXT_8b(width) (((1 << 11) + TXL2WORDS_8b(width) - 1) / TXL2WORDS_8b(width))
#define gDPLoadTextureBlock_8b(pkt, timg, fmt, width, height, pal, cms, cmt, masks, maskt, shifts, shiftt) \
    { \
        gDPSetTextureImage(pkt, fmt, 2, 1, timg); \
        gDPSetTile(pkt, fmt, 2, 0, 0, 7, pal, cmt, maskt, shiftt, cms, masks, shifts); \
        gDPLoadSync(pkt); \
        gDPLoadBlock(pkt, 7, 0, 0, (((width) * (height) + 1) >> 1) - 1, CALC_DXT_8b(width)); \
        gDPPipeSync(pkt); \
        gDPSetTile(pkt, fmt, 1, (((width) + 7) >> 3), 0, 0, pal, cmt, maskt, shiftt, cms, masks, shifts); \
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
#define gSP1Triangle(pkt, a, b, c) GW(pkt, _SHIFTL(0x05, 24, 8) | TRI(a, b, c), 0)
#define gSP2Triangles(pkt, a, b, c, d, e, f) GW(pkt, _SHIFTL(0x06, 24, 8) | TRI(a, b, c), TRI(d, e, f))
#define K0_TO_PHYS(x) ((u32)(x)-0x80000000)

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
void func_801407C8_ovl5(s16 file, s16 palette, Image *out, s32 flags);
extern f32 D_8016CA38[4][4];
s32 func_8003D7C0(u8 *);
s32 func_80143628_ovl5(void *, s32, s32, u8 *, s32);
s32 func_80143070_ovl5(void *, s32, s32, u8 *, s32);

#define VTX(N, X, Y, S, T) \
    { \
        p->unk14[N].x = (X); \
        p->unk14[N].y = (Y); \
        p->unk14[N].z = 0; \
        p->unk14[N].flag = 0; \
        p->unk14[N].s = (S); \
        p->unk14[N].t = (T); \
        p->unk14[N].r = 255; \
        p->unk14[N].g = 255; \
        p->unk14[N].b = 255; \
        p->unk14[N].a = 0; \
    }

#ifdef TARGET_PC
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
    corner->a = 0;
}

/* PC: a whole version: the object is a LayerObject (port_decls.h), its fields by name, and the commands take the
 * picture's and the vertices' addresses whole (gDPSetTextureImage and gSPVertex above). */
void func_8013B0D8_ovl5(s32 layer, s32 index, s32 x, s32 y, s32 width, s32 height, u8 *text, u32 flags, s32 pictureX,
                        s32 pictureY, s32 pictureWidth, s32 pictureHeight, s16 file, s16 palette, s32 parent, s32 brother) {
    f32 m[4][4];
    s32 i, w, n;
    s32 dy;
    s32 mode;
    s32 tw, th, is256;
    Vtx *v;
    Vtx *vtx;
    Gfx *dl;
    Gfx *list;
    Obj *object;
    Obj *relative;

    n = func_8003D7C0(text);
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
    if (object->node.unk1B < n * 4 + 4) {
        if (object->node.vtx != NULL) {
            func_8000093C(object->node.vtx);
            object->node.vtx = NULL;
        }
        object->node.unk1B = n * 4 + 4;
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
    object->fileId = file;
    object->paletteId = palette;
    func_801407C8_ovl5(file, palette, &object->picture, 0);
    tw = object->picture.tex[0];
    th = object->picture.tex[1];
    is256 = object->picture.tex[2] == 1;
    tw++;
    th++;
    vtx = object->node.vtx;
    set_picture_corner(&vtx[0], pictureX - (pictureWidth >> 1), pictureY - (pictureHeight >> 1), 0, 0);
    set_picture_corner(&vtx[1], (pictureWidth >> 1) + pictureX, pictureY - (pictureHeight >> 1), tw * 32, 0);
    set_picture_corner(&vtx[2], pictureX - (pictureWidth >> 1), (pictureHeight >> 1) + pictureY, 0, th * 32);
    set_picture_corner(&vtx[3], (pictureWidth >> 1) + pictureX, (pictureHeight >> 1) + pictureY, tw * 32, th * 32);
    list = object->node.dl;
    vtx = object->node.vtx;
    dl = list;
    GW(dl++, 0xE3000A01, 0);
    GW(dl++, 0xFA000000, 1);
    GW(dl++, 0xFC40C281, 0xFF87F7FB);
    GW(dl++, 0xE200001C, 0x00504240);
    GW(dl++, 0xE3001001, 0x8000);
    if (is256) {
        gDPLoadTLUT(dl++, 256, object->picture.pal);
        gDPLoadTextureBlock_8b(dl++, object->picture.tex + 8, 2, tw, th, 0, 2, 2, 0, 0, 0, 0);
    } else {
        gDPLoadTLUT(dl++, 16, object->picture.pal);
        gDPLoadTextureBlock_4b(dl++, object->picture.tex + 8, 2, tw, th, 0, 2, 2, 0, 0, 0, 0);
    }
    gSPVertex(dl++, object->node.vtx, 4, 0);
    gSP2Triangles(dl++, 0, 2, 1, 1, 2, 3);
    gDPPipeSync(dl++);
    /* the text goes behind the picture: its commands and vertices follow here */
    object->node.dl = dl;
    object->node.vtx = vtx + 4;
    n = func_8003D7C0(text);
    if (n == 0) {
        return;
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
        return;
    }
    if ((flags & 0x80) && w > 140) {
        f32 scale = 140.0f / w;
        v = object->node.vtx;
        for (i = 0; i < object->node.unk1B - 4; i++, v++) {
            v->x *= scale;
        }
        w = 140;
    }
    if ((flags & 0x20) && w > 100) {
        f32 scale = 100.0f / w;
        v = object->node.vtx;
        for (i = 0; i < object->node.unk1B - 4; i++, v++) {
            v->x *= scale;
        }
        w = 100;
    }
    if ((flags & 0x40) && w > 64) {
        f32 scale = 64.0f / w;
        v = object->node.vtx;
        for (i = 0; i < object->node.unk1B - 4; i++, v++) {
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
        for (i = 0; i < object->node.unk1B - 4; i++, v++) {
            v->x -= w;
            v->y -= dy;
        }
    }
    object->node.vtx = vtx;
    object->node.dl = list;
}
#else
/* Makes object arg1 of a layer a line of text with a picture behind it. */
void func_8013B0D8_ovl5(s32 arg0, s32 arg1, s32 x, s32 y, s32 width, s32 height, u8 *text, u32 flags, s32 px, s32 py, s32 pw, s32 ph,
                        s16 file, s16 palette, s32 parent, s32 brother) {
    f32 m[4][4];
    s32 i, w, n;
    s32 dy;
    s32 mode;
    s32 tw, th, is256;
    Vtx *v;
    Vtx *vtx;
    Gfx *dl;
    Gfx *list;
    Obj *p;
    Obj *q;

    n = func_8003D7C0(text);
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
    if (p->unk23 < n * 4 + 4) {
        if (p->unk14 != NULL) {
            func_8000093C(p->unk14);
            p->unk14 = NULL;
        }
        p->unk23 = n * 4 + 4;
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
    p->unk134 = file;
    p->unk136 = palette;
    func_801407C8_ovl5(file, palette, &p->unkE4, 0);
    tw = p->unkE4.file[0];
    th = p->unkE4.file[1];
    is256 = p->unkE4.file[2] == 1;
    tw++;
    th++;
    VTX(0, px - (pw >> 1), py - (ph >> 1), 0, 0);
    VTX(1, (pw >> 1) + px, py - (ph >> 1), tw * 32, 0);
    VTX(2, px - (pw >> 1), (ph >> 1) + py, 0, th * 32);
    VTX(3, (pw >> 1) + px, (ph >> 1) + py, tw * 32, th * 32);
    list = p->unk18;
    vtx = p->unk14;
    dl = list;
    GW(dl++, 0xE3000A01, 0);
    GW(dl++, 0xFA000000, 1);
    GW(dl++, 0xFC40C281, 0xFF87F7FB);
    GW(dl++, 0xE200001C, 0x00504240);
    GW(dl++, 0xE3001001, 0x8000);
    if (is256) {
        gDPLoadTLUT(dl++, 256, K0_TO_PHYS(p->unkE4.palette));
        gDPLoadTextureBlock_8b(dl++, K0_TO_PHYS(p->unkE4.file + 8), 2, tw, th, 0, 2, 2, 0, 0, 0, 0);
    } else {
        gDPLoadTLUT(dl++, 16, K0_TO_PHYS(p->unkE4.palette));
        gDPLoadTextureBlock_4b(dl++, K0_TO_PHYS(p->unkE4.file + 8), 2, tw, th, 0, 2, 2, 0, 0, 0, 0);
    }
    gSPVertex(dl++, func_80034AE0(p->unk14), 4, 0);
    gSP2Triangles(dl++, 0, 2, 1, 1, 2, 3);
    gDPPipeSync(dl++);
    /* the text goes behind the picture: its commands and vertices follow here */
    p->unk18 = dl;
    p->unk14 += 4;
    n = func_8003D7C0(text);
    if (n == 0) {
        return;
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
        return;
    }
    if ((flags & 0x80) && w > 140) {
        f32 scale = 140.0f / w;
        v = p->unk14;
        for (i = 0; i < p->unk23 - 4; i++, v++) {
            v->x *= scale;
        }
        w = 140;
    }
    if ((flags & 0x20) && w > 100) {
        f32 scale = 100.0f / w;
        v = p->unk14;
        for (i = 0; i < p->unk23 - 4; i++, v++) {
            v->x *= scale;
        }
        w = 100;
    }
    if ((flags & 0x40) && w > 64) {
        f32 scale = 64.0f / w;
        v = p->unk14;
        for (i = 0; i < p->unk23 - 4; i++, v++) {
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
        for (i = 0; i < p->unk23 - 4; i++, v++) {
            v->x -= w;
            v->y -= dy;
        }
    }
    p->unk14 = vtx;
    p->unk18 = list;
}
#endif
