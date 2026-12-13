#include "common.h"

typedef struct Gfx {
    u32 w0;
    u32 w1;
} Gfx;
typedef struct Tex {
    u8 *unk0;
    u32 unk4;
} Tex;
#define GFX(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (a); _g->w1 = (b); }

/* func_80023250: writes an effect sprite's material list at arg1 and returns the address of its last command, the
 * end of the list, which the caller (func_8002365C) writes over. Suggested name:
 * writeSpriteMaterialList(tex, gfx, lod).
 * tex is the sprite's pair of buffers (func_8000F944): the texture, an 8-byte header whose bytes 4 to 7 are cms, cmt,
 * masks and maskt, then 4-bit texels; and its 16-entry palette. With lod (func_8002365C passes the sprite's kind)
 * below 6 the alpha is compared against dither noise (E2001E01 3), else not at all. The commands: render mode, alpha
 * compare, colour combiner (TEXEL0 * PRIMITIVE for colour and alpha), 1-cycle, the palette's load, then the
 * texture's (1 << masks by 1 << maskt texels, colour-indexed). The local names fmt and siz hold cms and cmt.
 * Only caller: func_8002365C. */
Gfx *func_80023250(Tex *tex, Gfx *arg1, u16 lod) {
    Gfx *gfx = arg1;
    u8 fmt = tex->unk0[4];
    u8 siz = tex->unk0[5];
    u8 ws = tex->unk0[6];
    u8 hs = tex->unk0[7];
    u32 w = 1 << ws;
    u32 h = 1 << hs;
    u32 dxt;
    u32 tmp;
    u32 lrs;

    GFX(gfx++, 0xE200001C, 0x504340);
    if (lod < 6) {
        GFX(gfx++, 0xE2001E01, 3);
    } else {
        GFX(gfx++, 0xE2001E01, 0);
    }
    GFX(gfx++, 0xFC119623, 0xFF2FFFFF);
    GFX(gfx++, 0xE3000A01, 0);
    GFX(gfx++, 0xFD100000, tex->unk4 - 0x80000000);
    GFX(gfx++, 0xE8000000, 0);
    GFX(gfx++, 0xF5000100, 0x07000000);
    GFX(gfx++, 0xE6000000, 0);
    GFX(gfx++, 0xF0000000, 0x0703C000);
    GFX(gfx++, 0xE7000000, 0);
    GFX(gfx++, 0xFD500000, (u32)tex->unk0 + 0x80000008);
    GFX(gfx++, 0xF5500000, (7 << 24) | ((siz & 3) << 18) | ((hs & 0xF) << 14) | ((fmt & 3) << 8) | ((ws & 0xF) << 4));
    GFX(gfx++, 0xE6000000, 0);
    {
        Gfx *_g = gfx++;
        _g->w0 = 0xF3000000;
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
    gfx->w0 = 0xDF000000;
    gfx->w1 = 0;
    return gfx;
}
