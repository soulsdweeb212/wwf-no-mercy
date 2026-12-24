#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define VXY(x, y) (((u32)((y) << 18) >> 16) | ((x) << 18))
#define VST(s, t) (((u32)((t) << 21) >> 16) | ((s) << 21))

typedef struct {
    s16 x;
    s16 y;
    s16 s;
    s16 t;
} Vert;

typedef struct {
    Vert v[4];
} Quad;

typedef struct {
    s32 unk0;
    Quad *unk4;
} Ent;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E0680_ovl1 */
s32 func_800E0680_ovl1(s32, s32 *, s32 *);
#endif
extern u8 D_8014A2A0[];

/* func_80118070_ovl3 - name: drawQuads(gfx, list)
 *
 * Draws picture 0x4483 (func_800E0680_ovl1, 4-bit with a palette) on each quad of list: the four vertices D_8014A2A0
 * placed at the quad's corners with the corners' texture coordinates.
 *
 * Terms:
 *   quad list   {count, address of the quads}; a quad is four corners {x, y, s, t}, each an s16.
 */
#ifdef TARGET_PC
/* PC: the list is port_decls.h's MenuQuadList (the N64 file's view Ent: unk0 the count, unk4 the quads), whose address
 * of the quads moves to +8 on the PC; the corners are MenuPoints. The picture's texels and palette are
 * pointers (s32 on the N64), and they and the vertices go into their commands whole, through port.h's
 * port_dl_write_addr (the N64 writes their addresses as numbers). */
void func_80118070_ovl3(Gfx **gfx, MenuQuadList *list) {
    u8 *tex;
    u16 *pal;
    Gfx *g = *gfx;
    MenuQuad *quads = list->quads;
    MenuQuad *q;
    s32 i;

    GW(g++, 0xFC5196A3, 0x112CFE7F);
    GW(g++, 0xE200001C, 0x0F0A4000);
    GW(g++, 0xE3001001, 0x8000);
    for (i = 0; i < list->count; i++) {
        q = &quads[i];
        if (func_800E0680_ovl1(0x4483, &tex, &pal) != NULL) {
            port_dl_write_addr(g++, 0xFD100000, pal); /* SETTIMG: the palette, 16-bit */
            GW(g++, 0xE8000000, 0);
            GW(g++, 0xF5000100, 0x07000000);
            GW(g++, 0xE6000000, 0);
            GW(g++, 0xF0000000, 0x0703C000);
            GW(g++, 0xE7000000, 0);
            port_dl_write_addr(g++, 0xFD500000, tex); /* SETTIMG: the texels (colour index, loaded as 16-bit) */
            GW(g++, 0xF5500000, 0x07080200);
            GW(g++, 0xE6000000, 0);
            GW(g++, 0xF3000000, 0x0703F800);
            GW(g++, 0xE7000000, 0);
            GW(g++, 0xF5400200, 0x80200);
            GW(g++, 0xF2000000, 0x3C03C);
            GW(g++, 0xE7000000, 0);
            port_dl_write_addr(g++, 0x01004008, D_8014A2A0); /* VTX: load the 4 vertices at D_8014A2A0 */
            GW(g++, 0x02180000, VXY(q->v[0].x, q->v[0].y));
            GW(g++, 0x02180002, VXY(q->v[1].x, q->v[1].y));
            GW(g++, 0x02180004, VXY(q->v[2].x, q->v[2].y));
            GW(g++, 0x02180006, VXY(q->v[3].x, q->v[3].y));
            GW(g++, 0x02140000, VST(q->v[0].s, q->v[0].t));
            GW(g++, 0x02140002, VST(q->v[1].s, q->v[1].t));
            GW(g++, 0x02140004, VST(q->v[2].s, q->v[2].t));
            GW(g++, 0x02140006, VST(q->v[3].s, q->v[3].t));
            GW(g++, 0x07000206, 0x604);
        }
    }
    GW(g++, 0xE7000000, 0);
    *gfx = g;
}
#else
void func_80118070_ovl3(Gfx **arg0, Ent *arg1) {
    s32 tex;
    s32 pal;
    Gfx *g = *arg0;
    Quad *p = arg1->unk4;
    Quad *q;
    s32 i;

    GW(g++, 0xFC5196A3, 0x112CFE7F);
    GW(g++, 0xE200001C, 0x0F0A4000);
    GW(g++, 0xE3001001, 0x8000);
    for (i = 0; i < arg1->unk0; i++) {
        q = &p[i];
        if (func_800E0680_ovl1(0x4483, &tex, &pal) != 0) {
            GW(g++, 0xFD100000, pal);
            GW(g++, 0xE8000000, 0);
            GW(g++, 0xF5000100, 0x07000000);
            GW(g++, 0xE6000000, 0);
            GW(g++, 0xF0000000, 0x0703C000);
            GW(g++, 0xE7000000, 0);
            GW(g++, 0xFD500000, tex);
            GW(g++, 0xF5500000, 0x07080200);
            GW(g++, 0xE6000000, 0);
            GW(g++, 0xF3000000, 0x0703F800);
            GW(g++, 0xE7000000, 0);
            GW(g++, 0xF5400200, 0x80200);
            GW(g++, 0xF2000000, 0x3C03C);
            GW(g++, 0xE7000000, 0);
            GW(g++, 0x01004008, D_8014A2A0);
            GW(g++, 0x02180000, VXY(q->v[0].x, q->v[0].y));
            GW(g++, 0x02180002, VXY(q->v[1].x, q->v[1].y));
            GW(g++, 0x02180004, VXY(q->v[2].x, q->v[2].y));
            GW(g++, 0x02180006, VXY(q->v[3].x, q->v[3].y));
            GW(g++, 0x02140000, VST(q->v[0].s, q->v[0].t));
            GW(g++, 0x02140002, VST(q->v[1].s, q->v[1].t));
            GW(g++, 0x02140004, VST(q->v[2].s, q->v[2].t));
            GW(g++, 0x02140006, VST(q->v[3].s, q->v[3].t));
            GW(g++, 0x07000206, 0x604);
        }
    }
    GW(g++, 0xE7000000, 0);
    *arg0 = g;
}
#endif
