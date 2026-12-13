#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct Gfx {
    u32 w0;
    u32 w1;
} Gfx;
#endif
typedef struct Tex {
    u8 pad0[4];
    u32 addr;
    u8 pad8[4];
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Tex;
typedef struct Sprite {
    s16 id;
    s16 scale;
    s16 x;
    s16 y;
    Tex *tex;
} Sprite;
#define GFX(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (a); _g->w1 = (b); }
extern u32 D_80144800[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000F3B0 */
void func_8000F3B0(Gfx **, u32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
#endif

void func_800DBE60(Gfx **dl, Sprite *spr) {
    Gfx *gfx;
    Tex *tex;
    f32 scale;

    if (spr->id != -1) {
        gfx = *dl;
        tex = spr->tex;
        scale = spr->scale * 0.5;
        GFX(gfx++, 0xFC5196A3, 0x112CFE7F);
        GFX(gfx++, 0xE200001C, 0x0F0A7008);
        GFX(gfx++, 0xE3000A01, 0);
        GFX(gfx++, 0xFD100000, D_80144800[spr->id] - 0x80000000);
        GFX(gfx++, 0xE8000000, 0);
        GFX(gfx++, 0xF5000100, 0x07000000);
        GFX(gfx++, 0xE6000000, 0);
        GFX(gfx++, 0xF0000000, 0x0703C000);
        GFX(gfx++, 0xE7000000, 0);
        GFX(gfx++, 0xFA000000, 0xFF);
        GFX(gfx++, 0xFB000000, -1);
        GFX(gfx++, 0xE3001201, 0);
        GFX(gfx++, 0xE3000C00, 0);
        func_8000F3B0(&gfx, tex->addr - 0x80000000, 2, 0, tex->unkC, tex->unkE, 0x40, 0x20, 0, 0, tex->unk10, tex->unkE,
                      spr->x - tex->unk10 * scale, spr->y);
        GFX(gfx++, 0xE7000000, 0);
        GFX(gfx++, 0xE3000C00, 0x80000);
        GFX(gfx++, 0xE3001201, 0x2000);
        *dl = gfx;
    }
}
