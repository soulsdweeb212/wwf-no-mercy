#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, whose words are w0 and w1 */
typedef struct { u32 w0, w1; } Gwords;
typedef union { Gwords words; long long force_structure_alignment; } Gfx;
#endif
typedef struct Tex {
    char pad0[2];
    u8 unk2;
    char pad3;
    u8 unk4, unk5, unk6, unk7;
} Tex;
typedef struct Obj {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    Gfx *unk8;
    Tex *unkC;
#ifdef TARGET_PC
    /* PC: unk10 is the palette's address; the record is port_decls.h's TexPart. */
    u16 *unk10;
} Obj;
_Static_assert(sizeof(Obj) == sizeof(TexPart) && offsetof(Obj, unk10) == offsetof(TexPart, pal), "Obj's layout");
#else
    s32 unk10;
} Obj;
#endif
typedef struct Blk { char pad[8]; s32 unk8; char padC[4]; } Blk;
extern u16 D_80047EB0, D_80047EB2;
#ifndef TARGET_PC /* on PC, port_decls.h declares these */
void func_80003BD0(Blk *, s32);
s32 func_800007D4(s32);
void func_80003C94(Blk *, s32, s32);
void func_8000C674(s32, s32);
Gfx *func_800109E8(s32, s32);
#endif

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#ifdef TARGET_PC
/* PC: a word is as wide as a pointer, so a 32-bit command word is cast to u32. */
#define gDPWords(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#else
#define gDPWords(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (a); _g->words.w1 = (b); }
#endif
#ifdef TARGET_PC
/* PC: the second word is an address. */
#define gDPSetTextureImage(pkt, f, s, w, i) { \
    Gfx *_g = (Gfx *)(pkt); \
    _g->w0 = _SHIFTL(0xFD, 24, 8) | _SHIFTL(f, 21, 3) | _SHIFTL(s, 19, 2) | _SHIFTL((w)-1, 0, 12); \
    _g->w1 = DL_ADDR(i); \
}
#else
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

/* func_8000D688 - name: makeTextureMaterial(material, texId, palId)
 *
 * Loads a texture and its palette and writes a material list that paints with them. Does nothing unless both ids are
 * set.
 *   - The texture goes into a new heap block at +0x0C (its size at +0x04), the palette into one at +0x10. In the grey
 *     mode (D_80047EB0 is 1) the palette is turned grey (func_8000C674).
 *   - +0x00 and +0x02: the texture's width and height (1 << its header bytes 6 and 7).
 *   - +0x08: the material list, a heap block of 24 commands (poolTakeCommands with no pool, func_800109E8):
 *       the render mode: cut-out, with no depth test;
 *       the combiner: the texture's colour times the vertex alpha, alpha from the texture; in the tint mode
 *       (D_80047EB2 is 1) a second step mixes toward the environment colour by the primitive colour;
 *       palette lookups in RGBA16;
 *       the palette (16 colours, or 256 for an 8-bit texture) and the texture, loaded into TMEM;
 *       the end.
 *
 * Terms:
 *   material list   a display list that sets how a mesh is painted and loads its texture.
 *   TMEM            the graphics chip's 4 KB texture memory; a texture is copied into it before triangles use it.
 *   texture header  the 8 bytes before the texels: byte 2 is 1 for an 8-bit texture (256 colours), anything else
 *                   means 4-bit (16 colours); bytes 4 and 5 say how it repeats across and down (wrap, mirror or
 *                   clamp); bytes 6 and 7 are its width and height as powers of two.
 *   cut-out         a texel is drawn or left out by its alpha, with no blending.
 *   grey and tint   two drawing switches of the game: D_80047EB0 (set by func_80015D2C) makes newly loaded palettes
 *                   grey; D_80047EB2 (set by func_8000E6D0, cleared by func_8000E70C) mixes in a tint colour.
 *
 * Callers: func_80023E9C (setUpEffects: the texture 0x28 with the palette 0x27, four times, into D_800886B8),
 * func_8001692C and func_80025C98.
 */
void func_8000D688(Obj *a, s16 arg1, s16 arg2) {
#ifdef TARGET_PC
    /* PC: func_80003C94 returns its descriptor, which the N64 callers give a buffer for in a0. */
    ResDesc sp10, sp20;
#else
    Blk sp10, sp20, sp30, sp40;
#endif
    Gfx *g;
    Gfx *gfx;
    u8 cms, cmt, masks, maskt;

    if (arg1 != 0 && arg2 != 0) {
        func_80003BD0(&sp10, (u16)arg1);
#ifdef TARGET_PC
        a->unk4 = sp10.size;
        a->unkC = func_800007D4(sp10.size);
        func_80003C94((u16)arg1, a->unkC);
        func_80003BD0(&sp20, (u16)arg2);
        a->unk10 = func_800007D4(sp20.size);
        func_80003C94((u16)arg2, a->unk10);
        if (D_80047EB0 == 1) {
            func_8000C674(a->unk10, (u16)(sp20.size / 2));
        }
#else
        a->unk4 = sp10.unk8;
        a->unkC = (Tex *)func_800007D4(sp10.unk8);
        func_80003C94(&sp30, (u16)arg1, (s32)a->unkC);
        func_80003BD0(&sp20, (u16)arg2);
        a->unk10 = func_800007D4(sp20.unk8);
        func_80003C94(&sp40, (u16)arg2, a->unk10);
        if (D_80047EB0 == 1) {
            func_8000C674(a->unk10, (u16)(sp20.unk8 / 2));
        }
#endif
        gfx = func_800109E8(0, 0x18);
        a->unk8 = gfx;
        g = gfx;
        cms = a->unkC->unk4;
        cmt = a->unkC->unk5;
        masks = a->unkC->unk6;
        maskt = a->unkC->unk7;
        a->unk0 = 1 << masks;
        a->unk2 = 1 << maskt;
        gDPWords(g++, 0xE200001C, 0x0F0A7008);
        if (D_80047EB2 == 0) {
            gDPWords(g++, 0xFC15FE2B, 0xFFFFF3F9);
            gDPWords(g++, 0xE3000A01, 0);
        } else {
            gDPWords(g++, 0xFC15FEA3, 0xF00FF23F);
            gDPWords(g++, 0xE3000A01, 0x100000);
        }
        gDPWords(g++, 0xE3001001, 0x8000);
        if (a->unkC->unk2 != 1) {
#ifdef TARGET_PC
            gDPLoadTLUT(g++, 15, a->unk10);
            gDPLoadTextureBlock_4b(g++, (u8 *)a->unkC + 8, 2, a->unk0, a->unk2, 0, cms, cmt, masks, maskt, 0, 0);
#else
            gDPLoadTLUT(g++, 15, a->unk10 - 0x80000000);
            gDPLoadTextureBlock_4b(g++, (s32)a->unkC + 8 - 0x80000000, 2, a->unk0, a->unk2, 0, cms, cmt, masks, maskt, 0, 0);
#endif
        } else {
#ifdef TARGET_PC
            gDPLoadTLUT(g++, 255, a->unk10);
            gDPLoadTextureBlock_8b(g++, (u8 *)a->unkC + 8, 2, a->unk0, a->unk2, 0, cms, cmt, masks, maskt, 0, 0);
#else
            gDPLoadTLUT(g++, 255, a->unk10 - 0x80000000);
            gDPLoadTextureBlock_8b(g++, (s32)a->unkC + 8 - 0x80000000, 2, a->unk0, a->unk2, 0, cms, cmt, masks, maskt, 0, 0);
#endif
        }
        gDPNoParam(g++, 0xDF);
    }
}
