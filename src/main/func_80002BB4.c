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
/* PC: a word is as wide as a pointer, so a 32-bit command word is cast to u32 (-1 is 0xFFFFFFFF); a command that holds
 * an address is written with port.h's port_dl_write_addr. */
#define GW(a, b, c) { Gfx *_g = (a); _g->w0 = (u32)(b); _g->w1 = (u32)(c); }
#else
#define GW(a, b, c) { Gfx *_g = (a); _g->w0 = (b); _g->w1 = (c); }
#endif
/* func_80002BB4 - name: beginDisplayList(frame, clear)
 *
 * Starts a new display list (the list of commands the graphics chips read to draw a picture) in the current buffer
 * D_8005D8E0[D_80043610], and returns where the next command goes. Called by func_80002FA4 for every graphics task;
 * clear is set only for a frame's first task.
 *
 * Terms:
 *   segment    a numbered base address that the chips add to addresses in commands (segment 0 = plain memory).
 *   viewport   the part of the screen to draw into; scissor: a rectangle outside which nothing is drawn.
 *   combiner   the rule that mixes texture and colours into a pixel's colour.
 *   dither     adding a little noise to hide colour banding.
 *
 * What it writes:
 *   - Segment 0 = 0, segment 1 = D_800BD94C (the block below); the perspective setting frame->f4; a call of the
 *     settings list at segment 1 + 0x10.
 *   - With clear: the frame buffer (480 pixels wide, 16-bit colour), then lines 0 to 239 cleared with 80 fill
 *     rectangles of 3 lines each (fill colour 0x00010001).
 *   - Texturing on, the geometry mode, the cycle type and RGBA16 palettes.
 *
 * Segment 1 is the 0xA0 bytes at ROM 0x57270 (D_57270), loaded once by func_80001340:
 *   +0x00  a viewport: 960 480 511 0, twice (480x240 at 0,0; the numbers are in quarter pixels).
 *   +0x10  the settings list, run at the start of every task: that viewport; clip ratio 2 on all four sides (DB04);
 *          scissor 0,0 to 480,240 (ED); combiner FCFFFFFF FFFE793C; texture LOD off, texture detail clamp,
 *          perspective on (E3000C00 0x80000), bilinear filter (0x2000), texture convert filter (0xC00), chroma key
 *          off, alpha compare none, dither off (E3001801 0xC0), pipeline mode 0; it ends at +0x90.
 * So no task depends on settings an earlier task left behind, and the game turns colour dither off in every task. */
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
    port_dl_write_addr(g++, 0xDB060004, D_800BD94C); /* MOVEWORD: segment 1 starts at D_800BD94C */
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
        port_dl_write_addr(g++, 0xFF1001DF, arg0->buffer); /* SETCIMG: the 480-wide 16-bit frame buffer */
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
