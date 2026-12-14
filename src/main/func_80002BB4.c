#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct { u32 w0; u32 w1; } Gfx;
#endif
#ifdef TARGET_PC
typedef FrameRecord In; /* PC: port.h's record, whose address takes 8 bytes */
#else
typedef struct In_80002BB4 { s32 f0; u16 f4; } In;
#endif
extern s16 D_80043610;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8005D8E0 */
extern Gfx *D_8005D8E0[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800BD94C */
extern s32 D_800BD94C;
#endif
extern char D_1000010;
extern s32 func_80034AE0(s32);
#ifdef TARGET_PC
/* PC: a word is as wide as a pointer, so a 32-bit command word is cast to u32 (-1 is 0xFFFFFFFF), and an address goes
 * through DL_ADDR. */
#define GW(a, b, c) { Gfx *_g = (a); _g->w0 = (u32)(b); _g->w1 = (u32)(c); }
#define GW_ADDR(a, b, p) { Gfx *_g = (a); _g->w0 = (u32)(b); _g->w1 = DL_ADDR(p); }
#else
#define GW(a, b, c) { Gfx *_g = (a); _g->w0 = (b); _g->w1 = (c); }
#endif
/* Writes the first commands of the display list D_8005D8E0[D_80043610]: segments 0 and 1, the perspective
 * normalisation arg0->f4 and a call of the list at 0x01000010. With arg1 it also sets the colour image arg0->f0 (480
 * pixels wide, 16-bit) and clears lines 0 to 239 with fill rectangles, 80 strips of 3 lines (fill colour 0x00010001).
 * Then the texture, geometry, cycle type and RGBA16 palette settings. */
#ifdef TARGET_PC
/* PC: port_decls.h declares the frame record void *, because each file reads it through a view of its own. */
Gfx *func_80002BB4(void *frame, s16 arg1) {
    In *arg0 = frame;
    Gfx *g;
#else
Gfx *func_80002BB4(In *arg0, s16 arg1) {
    Gfx *g;
#endif
    u32 i;
#ifdef TARGET_PC
    g = D_8005D8E0[D_80043610]->list;
#else
    g = D_8005D8E0[D_80043610];
#endif
    GW(g++, 0xDB060000, 0);
#ifdef TARGET_PC
    GW_ADDR(g++, 0xDB060004, D_800BD94C);
#else
    GW(g++, 0xDB060004, func_80034AE0(D_800BD94C));
#endif
#ifdef TARGET_PC
    GW(g++, 0xDB0E0000, arg0->perspNorm);
#else
    GW(g++, 0xDB0E0000, arg0->f4);
#endif
#ifdef TARGET_PC
    /* PC: 0x01000010 is an address in segment 1 (offset 0x10 of D_800BD94C's block), which the N64 build has as a
     * linker symbol. LibUltraShip's renderer knows a segment address by its bit 0. */
    GW(g++, 0xDE000000, 0x01000010 | 1);
#else
    GW(g++, 0xDE000000, (u32)&D_1000010);
#endif
    if (arg1 != 0) {
#ifdef TARGET_PC
        GW_ADDR(g++, 0xFF1001DF, arg0->buffer);
#else
        GW(g++, 0xFF1001DF, arg0->f0 - 0x80000000);
#endif
        GW(g++, 0xE3000A01, 0x300000);
        GW(g++, 0xE200001C, 0);
        GW(g++, 0xF7000000, 0x10001);
        for (i = 0; i < 0x50; i++) {
            GW(g++, 0xF677C000 | (((i + 1) * 3 - 1) & 0x3FF) << 2, ((i * 3) & 0x3FF) << 2);
        }
        GW(g++, 0xE7000000, 0);
    }
    GW(g++, 0xD7000002, -1);
    GW(g++, 0xD9C0F9FA, 0);
    GW(g++, 0xD9FFFFFF, 0x200404);
    GW(g++, 0xE3000A01, 0);
    GW(g++, 0xE3001001, 0x8000);
    return g;
}
