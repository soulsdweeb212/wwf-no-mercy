#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct Gfx {
    u32 w0;
    u32 w1;
} Gfx;
#endif
#ifdef TARGET_PC
/* PC: unk4 is the palette's address; the record is port.h's SpritePair. */
typedef struct Tex {
    u8 *unk0;
    u16 *unk4;
} Tex;
_Static_assert(sizeof(Tex) == sizeof(SpritePair), "Tex's layout");
#else
typedef struct Tex {
    u8 *unk0;
    u32 unk4;
} Tex;
#endif
#ifdef TARGET_PC
/* PC: a word is as wide as a pointer, so a 32-bit command word is cast to u32, and an address goes through DL_ADDR.
 * */
#define GFX(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define GFX_ADDR(pkt, a, p) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = DL_ADDR(p); }
#else
#define GFX(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (a); _g->w1 = (b); }
#endif
u32 func_80034AE0(s32 *);

/* func_80023AC4 - name: writeSpriteSquareList(pair, list, vertices)
 *
 * Writes into `list` a display list of 24 commands that draws one picture on a flat square: the texture and palette of
 * a texture pair (loadTexturePair, func_8000F944) on the four corners at `vertices`.
 *   - Render mode: see-through, mixed with what is already drawn by the texel's alpha; no depth test.
 *   - Combiner: colour and alpha straight from the texture (the vertex colours are not used).
 *   - Loads the 16-colour palette (RGBA16) and the 4-bit texture into TMEM; the size comes from the texture's header.
 *   - Point sampling (no smoothing between texels), and shading off, while it draws.
 *   - Loads the four corners and draws two triangles, corners 0 1 2 and 2 1 3.
 *   - Then turns shading and smoothing back on, and ends.
 *
 * Terms:
 *   texture pair    two heap blocks: a texture (+0x00) and its palette (+0x04) (port.h's SpritePair).
 *   TMEM            the graphics chip's 4 KB texture memory.
 *   point sampling  each screen pixel takes the colour of the nearest texel, so the picture stays sharp; the game
 *                   normally smooths between texels (bilinear filtering).
 *
 * Worth knowing:
 *   - The C calls the header bytes 4 and 5 fmt and siz, but the code puts them where the wrap modes go, which is what
 *     makeTextureMaterial (func_8000D688) reads them as.
 *   - It does not choose the palette lookup type itself; it relies on RGBA16, the game's usual setting (inferred).
 * The only caller, func_80023E9C (setUpEffects), writes two lists, D_80088AD0 and 0x200 bytes on, for the pair
 * D_80088AB8.
 */
void func_80023AC4(Tex *tex, Gfx *arg1, s32 *mtx) {
    Gfx *gfx = arg1;
    u32 fmt = tex->unk0[4];
    u8 siz = tex->unk0[5];
    u8 ws = tex->unk0[6];
    u8 hs = tex->unk0[7];
    u32 w, h;
    u32 dxt;
    u32 tmp;
    u32 lrs;

    GFX(gfx++, 0xE200001C, 0x504340);
    GFX(gfx++, 0xFCFFFFFF, 0xFFFCF279);
    GFX(gfx++, 0xE3000A01, 0);
#ifdef TARGET_PC
    GFX_ADDR(gfx++, 0xFD100000, tex->unk4);
#else
    GFX(gfx++, 0xFD100000, tex->unk4 - 0x80000000);
#endif
    GFX(gfx++, 0xE8000000, 0);
    GFX(gfx++, 0xF5000100, 0x07000000);
    GFX(gfx++, 0xE6000000, 0);
    GFX(gfx++, 0xF0000000, 0x0703C000);
    GFX(gfx++, 0xE7000000, 0);
#ifdef TARGET_PC
    GFX_ADDR(gfx++, 0xFD500000, tex->unk0 + 8);
#else
    GFX(gfx++, 0xFD500000, (u32)tex->unk0 + 0x80000008);
#endif
    GFX(gfx++, 0xF5500000, (7 << 24) | ((siz & 3) << 18) | ((hs & 0xF) << 14) | ((fmt & 3) << 8) | ((ws & 0xF) << 4));
    GFX(gfx++, 0xE6000000, 0);
    {
        Gfx *_g = gfx++;
        _g->w0 = 0xF3000000;
        w = 1 << ws;
        h = 1 << hs;
        tmp = w >> 4;
        dxt = 0x800;
        if (tmp != 0) {
            dxt = tmp + 0x7FF;
        }
        lrs = ((w * h + 3) >> 2) - 1;
        if (lrs >= 0x800) {
            lrs = 0x7FF;
        }
        _g->w1 = (7 << 24) | ((lrs & 0xFFF) << 12) | ((tmp != 0 ? dxt / tmp : dxt) & 0xFFF);
    }
    GFX(gfx++, 0xE7000000, 0);
    GFX(gfx++, 0xF5400000 | ((((w >> 1) + 7) >> 3 & 0x1FF) << 9), ((siz & 3) << 18) | ((hs & 0xF) << 14) | ((fmt & 3) << 8) | ((ws & 0xF) << 4));
    GFX(gfx++, 0xF2000000, ((((w - 1) * 4) & 0xFFF) << 12) | (((h - 1) * 4) & 0xFFF));
    GFX(gfx++, 0xD9DFFFFB, 0);
    GFX(gfx++, 0xE3001201, 0);
#ifdef TARGET_PC
    GFX_ADDR(gfx++, 0x01004008, mtx);
#else
    GFX(gfx++, 0x01004008, func_80034AE0(mtx));
#endif
    GFX(gfx++, 0x06000204, 0x40206);
    GFX(gfx++, 0xE7000000, 0);
    GFX(gfx++, 0xD9FFFFFF, 0x200004);
    GFX(gfx++, 0xE3001201, 0x2000);
    GFX(gfx++, 0xDF000000, 0);
}
