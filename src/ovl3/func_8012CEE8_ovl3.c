#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define TRI(v0, v1, v2) (_SHIFTL((v0) * 2, 16, 8) | _SHIFTL((v1) * 2, 8, 8) | _SHIFTL((v2) * 2, 0, 8))
#define gSP1Quadrangle(pkt, v0, v1, v2, v3) GW(pkt, _SHIFTL(7, 24, 8) | TRI(v0, v1, v2), TRI(v0, v2, v3))
#define gSPVertex(pkt, v, n, v0) GW(pkt, _SHIFTL(1, 24, 8) | _SHIFTL(n, 12, 8) | _SHIFTL((v0) + (n), 1, 7), v)

typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

extern Vtx *D_80158328;

u32 func_80034AE0(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E0680_ovl1, func_800E1448_ovl1 and func_8011BF68_ovl3 */
void *func_800E0680_ovl1(s32, void **, void **);
void func_800E1448_ovl1(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32);
void func_8011BF68_ovl3(Vtx *, s32, s32, s32, s32);
#endif

/* func_8012CEE8_ovl3 - name: drawFullScreenTiles(gfx)
 *
 * Draws picture 0x458A (320 by 240, 8 bits a texel, inferred) over the whole screen: its palette, then 10 bands of 24
 * rows, each as five tiles of 64 columns (func_800E1448_ovl1) on a strip of 2 by 6 vertices, scaled by 0.9 about the
 * centre.
 */
void func_8012CEE8_ovl3(Gfx **arg0) {
#ifdef TARGET_PC
    /* PC: the picture's texels and palette, as func_800E0680_ovl1 hands them out (port_decls.h). */
    u8 *tex;
    u16 *pal;
#else
    void *tex;
    void *pal;
#endif
    Gfx *g = *arg0;
    s32 i;
    s32 j;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;

    if (func_800E0680_ovl1(0x458A, &tex, &pal) != 0) {
        GW(g++, 0xFC5196A3, 0x112CFE7F);
        GW(g++, 0xE2001E01, 0);
#ifdef TARGET_PC
        /* PC: the palette goes into the command by its address (DL_ADDR), where the N64 writes its physical address
         * (the pointer minus 0x80000000). */
        port_dl_write_addr(g++, 0xFD100000, pal); /* SETTIMG: the palette, 16-bit, 1 texel wide */
#else
        GW(g++, 0xFD100000, (u32)pal - 0x80000000);
#endif
        GW(g++, 0xE8000000, 0);
        GW(g++, 0xF5000100, 0x07000000);
        GW(g++, 0xE6000000, 0);
        GW(g++, 0xF0000000, 0x073FC000);
        GW(g++, 0xE7000000, 0);
        for (i = 0; i < 11; i++) {
#ifdef TARGET_PC
            /* PC: the vertices go into the command by their address (DL_ADDR), where the N64 writes the physical
             * address that func_80034AE0 (osVirtualToPhysical) gives; the first words are the ones gSPVertex builds. */
            if (i & 1) {
                port_dl_write_addr(g++, 0x01006018, D_80158328); /* VTX: 6 vertices, slots 6 to 11 */
            } else {
                port_dl_write_addr(g++, 0x0100600C, D_80158328); /* VTX: 6 vertices, slots 0 to 5 */
            }
#else
            if (i & 1) {
                gSPVertex(g++, func_80034AE0(D_80158328), 6, 6);
            } else {
                gSPVertex(g++, func_80034AE0(D_80158328), 6, 0);
            }
#endif
            y0 = i * 24;
            for (j = 0; j < 6; j++) {
                func_8011BF68_ovl3(D_80158328++, (j * 64 - 160) * 0.9, (y0 - 104) * 0.9, j * 64, y0);
            }
            if (i != 0) {
                for (j = 0; j < 5; j++) {
                    x0 = j * 64 - 1;
                    if (x0 < 0) {
                        x0 = 0;
                    }
                    x1 = j * 64 + 65;
                    if (x1 >= 320) {
                        x1 = 319;
                    }
                    y0 = i * 24 - 25;
                    if (y0 < 0) {
                        y0 = 0;
                    }
                    y1 = i * 24 + 1;
                    if (y1 >= 240) {
                        y1 = 239;
                    }
                    func_800E1448_ovl1(&g, tex, 1, 320, 240, x0, y0, x1, y1);
                    if (i & 1) {
                        gSP1Quadrangle(g++, j, j + 1, j + 7, j + 6);
                    } else {
                        gSP1Quadrangle(g++, j + 6, j + 7, j + 1, j);
                    }
                }
            }
        }
    }
    GW(g++, 0xDF000000, 0);
    *arg0 = g;
}
