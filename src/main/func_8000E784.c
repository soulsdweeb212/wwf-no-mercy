#include "common.h"

#ifndef TARGET_PC /* PC: a command is port.h's 16-byte Gfx */
typedef struct { u32 w0, w1; } Gwords;
typedef union { Gwords words; long long force_structure_alignment; } Gfx;
#endif
typedef struct Tex {
    char pad0[2];
    u8 unk2;
    char pad3;
    u8 unk4, unk5, unk6, unk7;
} Tex;
#ifdef TARGET_PC
/* PC: the record is a model part (port.h's ModelPart): unk14 is its vertices, unk18 its material list, unk1C its
 * triangle list, unk20 its texture and unk24 its palette, all pointers. */
typedef struct Img {
    s8 unk0, unk1, unk2, unk3, unk4, unk5;
    u8 unk6;
    u8 unk7;
    s16 unk8;
    s16 unkA;
    u8 padC[offsetof(ModelPart, vtx) - 0xC];
    void *unk14;
    Gfx *unk18;
    Gfx *unk1C;
    Tex *unk20;
    u16 *unk24;
} Img;
_Static_assert(offsetof(Img, unk8) == offsetof(ModelPart, texWidth) && offsetof(Img, unk14) == offsetof(ModelPart, vtx) &&
                   offsetof(Img, unk18) == offsetof(ModelPart, dl) && offsetof(Img, unk1C) == offsetof(ModelPart, tri) &&
                   offsetof(Img, unk20) == offsetof(ModelPart, tex) && offsetof(Img, unk24) == offsetof(ModelPart, pal),
               "Img must follow ModelPart");
#else
typedef struct Img {
    s8 unk0, unk1, unk2, unk3, unk4, unk5;
    u8 unk6;
    u8 unk7;
    s16 unk8;
    s16 unkA;
    u8 padC[8];
    s32 unk14;
    Gfx *unk18;
    u32 unk1C;
    Tex *unk20;
    u32 unk24;
} Img;
#endif
extern u16 D_80047EB2;

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#ifdef TARGET_PC
/* PC: a word holds the 32-bit value the N64 writes, and an address goes into its word whole: the callers pass
 * DL_ADDR (port.h) as gDPSetTextureImage's i and gDPAddrWords's p. */
#define gDPWords(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define gDPAddrWords(pkt, a, p) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = DL_ADDR(p); }
#define gDPSetTextureImage(pkt, f, s, w, i) { Gfx *_g = (Gfx *)(pkt); \
    _g->w0 = _SHIFTL(0xFD, 24, 8) | _SHIFTL(f, 21, 3) | _SHIFTL(s, 19, 2) | _SHIFTL((w)-1, 0, 12); _g->w1 = (i); }
#else
#define gDPWords(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (a); _g->words.w1 = (b); }
#define gDPSetTextureImage(pkt, f, s, w, i) gDPWords(pkt, _SHIFTL(0xFD, 24, 8) | _SHIFTL(f, 21, 3) | _SHIFTL(s, 19, 2) | _SHIFTL((w)-1, 0, 12), (u32)(i))
#endif
#define gDPNoParam(pkt, c) gDPWords(pkt, _SHIFTL(c, 24, 8), 0)
#define gDPSetTile(pkt, fmt, siz, line, tmem, tile, palette, cmt, maskt, shiftt, cms, masks, shifts) \
    gDPWords(pkt, _SHIFTL(0xF5, 24, 8) | _SHIFTL(fmt, 21, 3) | _SHIFTL(siz, 19, 2) | _SHIFTL(line, 9, 9) | _SHIFTL(tmem, 0, 9), \
        _SHIFTL(tile, 24, 3) | _SHIFTL(palette, 20, 4) | _SHIFTL(cmt, 18, 2) | _SHIFTL(maskt, 14, 4) | _SHIFTL(shiftt, 10, 4) | \
        _SHIFTL(cms, 8, 2) | _SHIFTL(masks, 4, 4) | _SHIFTL(shifts, 0, 4))
#define gDPLoadTLUTCmd(pkt, tile, count) gDPWords(pkt, _SHIFTL(0xF0, 24, 8), _SHIFTL(tile, 24, 3) | _SHIFTL(count, 14, 10))
#define gDPLoadBlock(pkt, tile, uls, ult, lrs, dxt) gDPWords(pkt, _SHIFTL(0xF3, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12), \
    _SHIFTL(tile, 24, 3) | _SHIFTL((MIN(lrs, 2047)), 12, 12) | _SHIFTL(dxt, 0, 12))
#define gDPSetTileSize(pkt, t, uls, ult, lrs, lrt) gDPWords(pkt, _SHIFTL(0xF2, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12), \
    _SHIFTL(t, 24, 3) | _SHIFTL(lrs, 12, 12) | _SHIFTL(lrt, 0, 12))
#define TXL2WORDS(txls, b_txl) MAX(1, ((txls) * (b_txl) / 8))
#define CALC_DXT(width, b_txl) (((1 << 11) + TXL2WORDS(width, b_txl) - 1) / TXL2WORDS(width, b_txl))
#define TXL2WORDS_4b(txls) MAX(1, ((txls) / 16))
#define CALC_DXT_4b(width) (((1 << 11) + TXL2WORDS_4b(width) - 1) / TXL2WORDS_4b(width))

#define gDPLoadTLUT(pkt, count, dram) { \
    gDPSetTextureImage(pkt, 0, 2, 1, dram); \
    gDPNoParam(pkt, 0xE8); \
    gDPSetTile(pkt, 0, 0, 0, 256, 7, 0, 0, 0, 0, 0, 0, 0); \
    gDPNoParam(pkt, 0xE6); \
    gDPLoadTLUTCmd(pkt, 7, count); \
    gDPNoParam(pkt, 0xE7); \
}

#define gDPLoadTextureBlock_8b(pkt, timg, fmt, width, height, pal, cms, cmt, masks, maskt, shifts, shiftt) { \
    gDPSetTextureImage(pkt, fmt, 2, 1, timg); \
    gDPSetTile(pkt, fmt, 2, 0, 0, 7, 0, cmt, maskt, shiftt, cms, masks, shifts); \
    gDPNoParam(pkt, 0xE6); \
    gDPLoadBlock(pkt, 7, 0, 0, (((width) * (height) + 1) >> 1) - 1, CALC_DXT(width, 1)); \
    gDPNoParam(pkt, 0xE7); \
    gDPSetTile(pkt, fmt, 1, (((width) * 1) + 7) >> 3, 0, 0, pal, cmt, maskt, shiftt, cms, masks, shifts); \
    gDPSetTileSize(pkt, 0, 0, 0, ((width) - 1) << 2, ((height) - 1) << 2); \
}

#define gDPLoadTextureBlock_4b(pkt, timg, fmt, width, height, pal, cms, cmt, masks, maskt, shifts, shiftt) { \
    gDPSetTextureImage(pkt, fmt, 2, 1, timg); \
    gDPSetTile(pkt, fmt, 2, 0, 0, 7, 0, cmt, maskt, shiftt, cms, masks, shifts); \
    gDPNoParam(pkt, 0xE6); \
    gDPLoadBlock(pkt, 7, 0, 0, (((width) * (height) + 3) >> 2) - 1, CALC_DXT_4b(width)); \
    gDPNoParam(pkt, 0xE7); \
    gDPSetTile(pkt, fmt, 0, ((((width) >> 1) + 7) >> 3), 0, 0, pal, cmt, maskt, shiftt, cms, masks, shifts); \
    gDPSetTileSize(pkt, 0, 0, 0, ((width) - 1) << 2, ((height) - 1) << 2); \
}

/* func_8000E784 - name: writeTexturedMaterialList(part, loadsOnly)
 *
 * Writes the material list of a textured model part (func_8000C398.c) at its +0x18: the commands that set how it is
 * painted and load its texture, and returns the address of its last command. Callers: func_8000CA18 (loadsOnly 0),
 * func_8000CA58 and func_80010314.
 *
 * Terms:
 *   TMEM      the RDP's 4 KB texture memory; a texture is copied ("loaded") into it before triangles can use it.
 *   palette   a colour table; a colour-indexed texture (CI4: 4 bits a texel, 16 colours; CI8: 8 bits, 256) stores
 *             numbers into it. A texel is one pixel of a texture.
 *   tile      the RDP's description of how to read a texture out of TMEM (row length, size, wrap or clamp).
 *
 * With loadsOnly 0 it turns texturing on and sets the render mode and one of four combiners (by D_80047EB2, and by
 * +0x06: the combiner FC15FE2B FFFFF3F9 uses the vertices' alpha as a colour); otherwise it writes only the cull
 * command (as func_8000F278). Then RGBA16 palettes on, the palette (+0x24) and the texture (+0x20): CI4, or CI8 when
 * the texture's header byte 2 is 1. The texture's 8-byte header gives cms, cmt, masks, maskt in bytes 4 to 7; its
 * width and height are 1 << masks and 1 << maskt (kept at +0x08 and +0x0A). The list ends with a branch to the
 * triangle list (+0x1C), or its end when there is none.
 * D_80047EB2 is the tint mode (func_800018E0, func_8000F278): when it is 1 the combiner has a second cycle that blends
 * towards the environment colour by the primitive colour, and the cycle type is 2-cycle (E3000A01 0x100000).
 *
 * A quirk with narrow textures: a CI4 texture 8 texels wide is loaded with one LoadBlock of its size (32, 64 or 256
 * bytes for 8x8, 8x16, 8x64) and read with a tile of 8 bytes a row. The load puts each 4-byte row into a whole TMEM
 * row, so it fills only half of what the tile reads; the rest shows what earlier loads left in TMEM. Backstage arenas
 * 13, 17 and 24 have such textures; on the N64 those texels come out dark or see-through. */
#ifdef TARGET_PC
Gfx *func_8000E784(void *part, s16 arg1) {
    Img *a = part; /* PC: port_decls.h declares the record void * */
#else
Gfx *func_8000E784(Img *a, s16 arg1) {
#endif
    Gfx *g;
    u8 cms, cmt, masks, maskt;

    g = a->unk18;
    cms = a->unk20->unk4;
    cmt = a->unk20->unk5;
    masks = a->unk20->unk6;
    maskt = a->unk20->unk7;
    a->unk8 = 1 << masks;
    a->unkA = 1 << maskt;
    if (arg1 == 0) {
        gDPWords(g++, 0xD7000002, 0xFFFFFFFF);
        gDPWords(g++, 0xE200001C, 0x0F0A7008);
        if (D_80047EB2 == 0) {
            if (a->unk6) {
                gDPWords(g++, 0xFC15FE2B, 0xFFFFF3F9);
                gDPWords(g++, 0xE3000A01, 0);
            } else {
                gDPWords(g++, 0xFC127E24, 0xFFFFF3F9);
                gDPWords(g++, 0xE3000A01, 0);
            }
        } else {
            if (a->unk6) {
                gDPWords(g++, 0xFC15FEA3, 0xF00FF23F);
            } else {
                gDPWords(g++, 0xFC127EA3, 0xF00FF23F);
            }
            gDPWords(g++, 0xE3000A01, 0x100000);
        }
    } else if (a->unk14 != 0) {
        if (a->unk2 < 9) {
            gDPWords(g++, 0x03000000 | _SHIFTL(a->unk3 * 2, 0, 16), _SHIFTL((a->unk3 + a->unk2) * 2, 0, 16));
        }
    }
    gDPWords(g++, 0xE3001001, 0x8000);
#ifdef TARGET_PC
    /* The texels start 8 bytes into the texture, after its header (Tex). */
    if (a->unk20->unk2 != 1) {
        gDPLoadTLUT(g++, 15, DL_ADDR(a->unk24));
        gDPLoadTextureBlock_4b(g++, DL_ADDR((u8 *)a->unk20 + 8), 2, a->unk8, a->unkA, 0, cms, cmt, masks, maskt, 0, 0);
    } else {
        gDPLoadTLUT(g++, 255, DL_ADDR(a->unk24));
        gDPLoadTextureBlock_8b(g++, DL_ADDR((u8 *)a->unk20 + 8), 2, a->unk8, a->unkA, 0, cms, cmt, masks, maskt, 0, 0);
    }
    if (a->unk1C != 0) {
        gDPAddrWords(g, 0xDE010000, a->unk1C);
    } else {
#else
    if (a->unk20->unk2 != 1) {
        gDPLoadTLUT(g++, 15, a->unk24 - 0x80000000);
        gDPLoadTextureBlock_4b(g++, (s32)a->unk20 + 8 - 0x80000000, 2, a->unk8, a->unkA, 0, cms, cmt, masks, maskt, 0, 0);
    } else {
        gDPLoadTLUT(g++, 255, a->unk24 - 0x80000000);
        gDPLoadTextureBlock_8b(g++, (s32)a->unk20 + 8 - 0x80000000, 2, a->unk8, a->unkA, 0, cms, cmt, masks, maskt, 0, 0);
    }
    if (a->unk1C != 0) {
        gDPWords(g, 0xDE010000, a->unk1C - 0x80000000);
    } else {
#endif
        gDPNoParam(g, 0xDF);
    }
    return g;
}
