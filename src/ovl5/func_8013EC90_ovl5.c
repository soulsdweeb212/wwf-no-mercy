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

#define VTX(V, X, Y, S, T) \
    { \
        (V)->x = (X); \
        (V)->y = (Y); \
        (V)->z = 0; \
        (V)->flag = 0; \
        (V)->s = (S); \
        (V)->t = (T); \
        (V)->r = 255; \
        (V)->g = 255; \
        (V)->b = 255; \
        (V)->a = 0; \
    }

#ifdef TARGET_PC
/* PC: a whole version: the object is a LayerObject (port_decls.h), its fields by name, and the commands take the
 * addresses whole (gSPVertex and gDPSetTextureImage above). */
void func_8013EC90_ovl5(s32 layer, s32 index, s32 x, s32 y, s32 w, s32 h, s32 parent, s32 brother, s32 kind) {
    f32 m[4][4];
    s32 i, j, k;
    s32 tw, th;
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
    if (object->node.unk1B < 16) {
        if (object->node.vtx != NULL) {
            func_8000093C(object->node.vtx);
            object->node.vtx = NULL;
        }
        object->node.unk1B = 16;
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
    object->fileId = 0x4A4C;
    object->paletteId = 0x4A4B;
    switch (kind) {
    case 0:
        func_801407C8_ovl5(0x4A4C, 0x4A4B, &object->picture, 0);
        break;
    case 1:
        func_801407C8_ovl5(0x4A4E, 0x4A4D, &object->picture, 0);
        break;
    default:
        func_801407C8_ovl5(0x4A4C, 0x4A4B, &object->picture, 0);
        break;
    }
    tw = object->picture.tex[0];
    th = object->picture.tex[1];
    tw++;
    th++;
    v = object->node.vtx;
    VTX(v, -(w >> 1), -(h >> 1), 0, 0);
    v++;
    VTX(v, -(w >> 1) + 16, -(h >> 1), 16 * 32, 0);
    v++;
    VTX(v, (w >> 1) - 16, -(h >> 1), (tw - 16) * 32, 0);
    v++;
    VTX(v, w >> 1, -(h >> 1), tw * 32, 0);
    v++;
    VTX(v, -(w >> 1), -(h >> 1) + 16, 0, 16 * 32);
    v++;
    VTX(v, -(w >> 1) + 16, -(h >> 1) + 16, 16 * 32, 16 * 32);
    v++;
    VTX(v, (w >> 1) - 16, -(h >> 1) + 16, (tw - 16) * 32, 16 * 32);
    v++;
    VTX(v, w >> 1, -(h >> 1) + 16, tw * 32, 16 * 32);
    v++;
    VTX(v, -(w >> 1), (h >> 1) - 16, 0, (th - 16) * 32);
    v++;
    VTX(v, -(w >> 1) + 16, (h >> 1) - 16, 16 * 32, (th - 16) * 32);
    v++;
    VTX(v, (w >> 1) - 16, (h >> 1) - 16, (tw - 16) * 32, (th - 16) * 32);
    v++;
    VTX(v, w >> 1, (h >> 1) - 16, tw * 32, (th - 16) * 32);
    v++;
    VTX(v, -(w >> 1), h >> 1, 0, th * 32);
    v++;
    VTX(v, -(w >> 1) + 16, h >> 1, 16 * 32, th * 32);
    v++;
    VTX(v, (w >> 1) - 16, h >> 1, (tw - 16) * 32, th * 32);
    v++;
    VTX(v, w >> 1, h >> 1, tw * 32, th * 32);
    v++;
    dl = object->node.dl;
    GW(dl++, 0xE3000A01, 0);
    GW(dl++, 0xFA000000, 1);
    GW(dl++, 0xFC40C281, 0xFF87F7FB);
    GW(dl++, 0xE200001C, 0x00504240);
    GW(dl++, 0xE3001001, 0x8000);
    gDPLoadTLUT(dl++, 16, object->picture.pal);
    gDPLoadTextureBlock_4b(dl++, object->picture.tex + 8, 2, tw, th, 0, 2, 2, 0, 0, 0, 0);
    gSPVertex(dl++, object->node.vtx, 16, 0);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            k = j + i * 4;
            gSP2Triangles(dl++, k, k + 4, k + 1, k + 1, k + 4, k + 5);
        }
    }
    gDPPipeSync(dl++);
    gSPEndDisplayList(dl++);
}
#else
/* Makes object arg1 of a layer a window of w x h: a picture whose 16-pixel border is not stretched. */
void func_8013EC90_ovl5(s32 arg0, s32 arg1, s32 x, s32 y, s32 w, s32 h, s32 parent, s32 brother, s32 kind) {
    f32 m[4][4];
    s32 i, j, k;
    s32 tw, th;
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
    if (p->unk23 < 16) {
        if (p->unk14 != NULL) {
            func_8000093C(p->unk14);
            p->unk14 = NULL;
        }
        p->unk23 = 16;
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
    p->unk134 = 0x4A4C;
    p->unk136 = 0x4A4B;
    switch (kind) {
    case 0:
        func_801407C8_ovl5(0x4A4C, 0x4A4B, &p->unkE4, 0);
        break;
    case 1:
        func_801407C8_ovl5(0x4A4E, 0x4A4D, &p->unkE4, 0);
        break;
    default:
        func_801407C8_ovl5(0x4A4C, 0x4A4B, &p->unkE4, 0);
        break;
    }
    tw = p->unkE4.file[0];
    th = p->unkE4.file[1];
    tw++;
    th++;
    v = p->unk14;
    VTX(v, -(w >> 1), -(h >> 1), 0, 0);
    v++;
    VTX(v, -(w >> 1) + 16, -(h >> 1), 16 * 32, 0);
    v++;
    VTX(v, (w >> 1) - 16, -(h >> 1), (tw - 16) * 32, 0);
    v++;
    VTX(v, w >> 1, -(h >> 1), tw * 32, 0);
    v++;
    VTX(v, -(w >> 1), -(h >> 1) + 16, 0, 16 * 32);
    v++;
    VTX(v, -(w >> 1) + 16, -(h >> 1) + 16, 16 * 32, 16 * 32);
    v++;
    VTX(v, (w >> 1) - 16, -(h >> 1) + 16, (tw - 16) * 32, 16 * 32);
    v++;
    VTX(v, w >> 1, -(h >> 1) + 16, tw * 32, 16 * 32);
    v++;
    VTX(v, -(w >> 1), (h >> 1) - 16, 0, (th - 16) * 32);
    v++;
    VTX(v, -(w >> 1) + 16, (h >> 1) - 16, 16 * 32, (th - 16) * 32);
    v++;
    VTX(v, (w >> 1) - 16, (h >> 1) - 16, (tw - 16) * 32, (th - 16) * 32);
    v++;
    VTX(v, w >> 1, (h >> 1) - 16, tw * 32, (th - 16) * 32);
    v++;
    VTX(v, -(w >> 1), h >> 1, 0, th * 32);
    v++;
    VTX(v, -(w >> 1) + 16, h >> 1, 16 * 32, th * 32);
    v++;
    VTX(v, (w >> 1) - 16, h >> 1, (tw - 16) * 32, th * 32);
    v++;
    VTX(v, w >> 1, h >> 1, tw * 32, th * 32);
    v++;
    dl = p->unk18;
    GW(dl++, 0xE3000A01, 0);
    GW(dl++, 0xFA000000, 1);
    GW(dl++, 0xFC40C281, 0xFF87F7FB);
    GW(dl++, 0xE200001C, 0x00504240);
    GW(dl++, 0xE3001001, 0x8000);
    gDPLoadTLUT(dl++, 16, K0_TO_PHYS(p->unkE4.palette));
    gDPLoadTextureBlock_4b(dl++, K0_TO_PHYS(p->unkE4.file + 8), 2, tw, th, 0, 2, 2, 0, 0, 0, 0);
    gSPVertex(dl++, func_80034AE0(p->unk14), 16, 0);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            k = j + i * 4;
            gSP2Triangles(dl++, k, k + 4, k + 1, k + 1, k + 4, k + 5);
        }
    }
    gDPPipeSync(dl++);
    gSPEndDisplayList(dl++);
}
#endif
