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

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 */
void *func_800007D4(s32);
#endif
void func_8000093C(void *);
u32 func_80034AE0(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001E08 */
void func_80001E08(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
#endif
void func_80141E98_ovl5(f32 (*)[4], f32, f32, f32, f32, f32);
extern f32 D_8016CA38[4][4];

#define TXL2WORDS(txls, b_txl) MAX(1, ((txls) * (b_txl) / 8))
#define CALC_DXT(width, b_txl) (((1 << 11) + TXL2WORDS(width, b_txl) - 1) / TXL2WORDS(width, b_txl))
#define gDPLoadTextureBlock_8b(pkt, timg, fmt, width, height, pal, cms, cmt, masks, maskt, shifts, shiftt) \
    { \
        gDPSetTextureImage(pkt, fmt, 2, 1, timg); \
        gDPSetTile(pkt, fmt, 2, 0, 0, 7, pal, cmt, maskt, shiftt, cms, masks, shifts); \
        gDPLoadSync(pkt); \
        gDPLoadBlock(pkt, 7, 0, 0, (((width) * (height) + 1) >> 1) - 1, CALC_DXT(width, 1)); \
        gDPPipeSync(pkt); \
        gDPSetTile(pkt, fmt, 1, (((width) + 7) >> 3), 0, 0, pal, cmt, maskt, shiftt, cms, masks, shifts); \
        gDPSetTileSize(pkt, 0, 0, 0, ((width)-1) << 2, ((height)-1) << 2); \
    }

#ifdef TARGET_PC
/* PC: the definition's types (the file number is a u16 there). */
s32 func_80140730_ovl5(SpritePair *picture, u16 file, s32 buffer);
#else
s32 func_80140730_ovl5(Image *, s16, s32);
#endif
void func_801407C0_ovl5(Image *);
extern Obj *D_8016CA30;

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
        p->unk14[N].a = 255; \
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
    corner->a = 255;
}

/* PC: a whole version: the object is a LayerObject (port_decls.h), its fields by name, and the commands take the
 * addresses whole (gSPVertex and gDPSetTextureImage above). */
void func_8013FAC8_ovl5(s32 layer, s32 index, s16 file) {
    f32 m[4][4];
    u8 wide;
    Gfx *dl;
    Vtx *corners;
    Obj *object;

    if (layer != 3) {
        return;
    }
    object = &D_8016CA30[index];
    object->node.unk18 = 0x80;
    object->unk104 = 0;
    if (object->node.work != NULL) {
        object->node.work->unk24 = 0.0f;
    }
    gSPEndDisplayList(object->node.dl);
    if (object->node.unk1B < 8) {
        if (object->node.vtx != NULL) {
            func_8000093C(object->node.vtx);
            object->node.vtx = NULL;
        }
        object->node.unk1B = 8;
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
    func_801407C0_ovl5(&object->picture);
    wide = func_80140730_ovl5(&object->picture, file, index);
    corners = object->node.vtx;
    if (wide) {
        set_picture_corner(&corners[0], 0, 0, 0, 0);
        set_picture_corner(&corners[1], 320, 0, 64 * 32, 0);
        set_picture_corner(&corners[2], 0, 120, 0, 32 * 32);
        set_picture_corner(&corners[3], 320, 120, 64 * 32, 32 * 32);
        set_picture_corner(&corners[4], 0, 120, 0, 0);
        set_picture_corner(&corners[5], 320, 120, 64 * 32, 0);
        set_picture_corner(&corners[6], 0, 240, 0, 32 * 32);
        set_picture_corner(&corners[7], 320, 240, 64 * 32, 32 * 32);
    } else {
        set_picture_corner(&corners[0], 0, 0, 0, 0);
        set_picture_corner(&corners[1], 320, 0, 64 * 32, 0);
        set_picture_corner(&corners[2], 0, 240, 0, 64 * 32);
        set_picture_corner(&corners[3], 320, 240, 64 * 32, 64 * 32);
    }
    dl = object->node.dl;
    GW(dl++, 0xE3000A01, 0);
    GW(dl++, 0xFA000000, 1);
    GW(dl++, 0xFC40C281, 0xFF87F7FB);
    GW(dl++, 0xE200001C, 0x00504240);
    GW(dl++, 0xE3001001, 0x8000);
    if (wide) {
        gDPLoadTLUT(dl++, 256, object->picture.pal);
        gDPLoadTextureBlock_8b(dl++, object->picture.tex, 2, 64, 32, 0, 2, 2, 0, 0, 0, 0);
        gSPVertex(dl++, object->node.vtx, 8, 0);
        gSP2Triangles(dl++, 0, 2, 1, 1, 2, 3);
        gDPLoadTextureBlock_8b(dl++, object->picture.tex + 31 * 64, 2, 64, 32, 0, 2, 2, 0, 0, 0, 0);
        gSPVertex(dl++, object->node.vtx, 8, 0);
        gSP2Triangles(dl++, 4, 6, 5, 5, 6, 7);
    } else {
        gDPLoadTLUT(dl++, 16, object->picture.pal);
        gDPLoadTextureBlock_4b(dl++, object->picture.tex, 2, 64, 64, 0, 2, 2, 0, 0, 0, 0);
        gSPVertex(dl++, object->node.vtx, 4, 0);
        gSP2Triangles(dl++, 0, 2, 1, 1, 2, 3);
    }
    gDPPipeSync(dl++);
    gSPEndDisplayList(dl++);
}
#else
/* Makes object arg1 of layer 3 a 320 x 240 picture from file arg2: 64 x 63 with 256 colours (two halves) or 64 x 64 with 16. */
void func_8013FAC8_ovl5(s32 arg0, s32 arg1, s16 file) {
    f32 m[4][4];
    u8 wide;
    Gfx *dl;
    Obj *p;

    if (arg0 != 3) {
        return;
    }
    p = &D_8016CA30[arg1];
    p->unk20 = 0x80;
    p->unk104 = 0;
    if (p->unk1C != NULL) {
        *(s32 *)(p->unk1C + 0x24) = 0;
    }
    gSPEndDisplayList(p->unk18);
    if (p->unk23 < 8) {
        if (p->unk14 != NULL) {
            func_8000093C(p->unk14);
            p->unk14 = NULL;
        }
        p->unk23 = 8;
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
    func_801407C0_ovl5(&p->unkE4);
    wide = func_80140730_ovl5(&p->unkE4, file, arg1);
    if (wide) {
        VTX(0, 0, 0, 0, 0);
        VTX(1, 320, 0, 64 * 32, 0);
        VTX(2, 0, 120, 0, 32 * 32);
        VTX(3, 320, 120, 64 * 32, 32 * 32);
        VTX(4, 0, 120, 0, 0);
        VTX(5, 320, 120, 64 * 32, 0);
        VTX(6, 0, 240, 0, 32 * 32);
        VTX(7, 320, 240, 64 * 32, 32 * 32);
    } else {
        VTX(0, 0, 0, 0, 0);
        VTX(1, 320, 0, 64 * 32, 0);
        VTX(2, 0, 240, 0, 64 * 32);
        VTX(3, 320, 240, 64 * 32, 64 * 32);
    }
    dl = p->unk18;
    GW(dl++, 0xE3000A01, 0);
    GW(dl++, 0xFA000000, 1);
    GW(dl++, 0xFC40C281, 0xFF87F7FB);
    GW(dl++, 0xE200001C, 0x00504240);
    GW(dl++, 0xE3001001, 0x8000);
    if (wide) {
        gDPLoadTLUT(dl++, 256, K0_TO_PHYS(p->unkE4.palette));
        gDPLoadTextureBlock_8b(dl++, K0_TO_PHYS(p->unkE4.file), 2, 64, 32, 0, 2, 2, 0, 0, 0, 0);
        gSPVertex(dl++, func_80034AE0(p->unk14), 8, 0);
        gSP2Triangles(dl++, 0, 2, 1, 1, 2, 3);
        gDPLoadTextureBlock_8b(dl++, K0_TO_PHYS(p->unkE4.file + 31 * 64), 2, 64, 32, 0, 2, 2, 0, 0, 0, 0);
        gSPVertex(dl++, func_80034AE0(p->unk14), 8, 0);
        gSP2Triangles(dl++, 4, 6, 5, 5, 6, 7);
    } else {
        gDPLoadTLUT(dl++, 16, K0_TO_PHYS(p->unkE4.palette));
        gDPLoadTextureBlock_4b(dl++, K0_TO_PHYS(p->unkE4.file), 2, 64, 64, 0, 2, 2, 0, 0, 0, 0);
        gSPVertex(dl++, func_80034AE0(p->unk14), 4, 0);
        gSP2Triangles(dl++, 0, 2, 1, 1, 2, 3);
    }
    gDPPipeSync(dl++);
    gSPEndDisplayList(dl++);
}
#endif
