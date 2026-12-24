#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define TRI(v0, v1, v2) (_SHIFTL((v0) * 2, 16, 8) | _SHIFTL((v1) * 2, 8, 8) | _SHIFTL((v2) * 2, 0, 8))
#define gSP1Quadrangle(pkt, v0, v1, v2, v3) GW(pkt, _SHIFTL(7, 24, 8) | TRI(v0, v1, v2), TRI(v0, v2, v3))
#ifdef TARGET_PC
/* PC: the vertices' address goes into the command whole, through port.h's port_dl_write_addr. */
#define gSPVertex(pkt, v, n, v0) port_dl_write_addr((Gfx *)(pkt), _SHIFTL(1, 24, 8) | _SHIFTL(n, 12, 8) | _SHIFTL((v0) + (n), 1, 7), v)
#else
#define gSPVertex(pkt, v, n, v0) GW(pkt, _SHIFTL(1, 24, 8) | _SHIFTL(n, 12, 8) | _SHIFTL((v0) + (n), 1, 7), v)
#endif

typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

#ifdef TARGET_PC
/* PC: the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuEntry Obj;
#else
typedef struct {
    u8 pad0[0x56];
    u8 unk56;
} Obj;
#endif

extern Vtx *D_80158328;
#ifndef TARGET_PC /* on PC, the vertices' address goes into the command whole (gSPVertex) */
u32 func_80034AE0(void *);
#endif
void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_8011C128_ovl3(Vtx *, s32, s32, s32, s32, s32, s32);

/* func_8011D694_ovl3 - name: drawDimBar(gfx, part, x, y, firstVertex, restore)
 *
 * Draws a dark, shaded bar (func_8011C128_ovl3) over x[0]..x[1] and y[0]..y[1] at 0x60/0x100 of the part's opacity,
 * and sets the grey back to the part's opacity when restore is set.
 *
 * Terms:
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 */
void func_8011D694_ovl3(Gfx **arg0, Obj *arg1, s32 *arg2, s32 *arg3, s32 arg4, s32 arg5) {
    Gfx *g;

    g = *arg0;
    GW(g++, 0xE7000000, 0);
    func_8011BD60_ovl3(g++, 0, arg1->unk56 * 0x60 / 256);
    GW(g++, 0xFC51FEA3, 0x44FE773B);
#ifdef TARGET_PC
    /* PC: the vertices' address goes in whole (gSPVertex above); the N64 writes the physical address (func_80034AE0). */
    gSPVertex(g++, D_80158328, 4, arg4);
#else
    gSPVertex(g++, func_80034AE0(D_80158328), 4, arg4);
#endif
    func_8011C128_ovl3(D_80158328++, arg2[0], arg3[0], arg2[1], arg3[1], 0, 0xFF);
    D_80158328 += 3;
    gSP1Quadrangle(g++, arg4, arg4 + 1, arg4 + 3, arg4 + 2);
    GW(g++, 0xE7000000, 0);
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    if (arg5 != 0) {
        func_8011BD60_ovl3(g++, 0, arg1->unk56);
    }
    *arg0 = g;
}
