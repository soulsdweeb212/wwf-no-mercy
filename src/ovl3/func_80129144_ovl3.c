#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: Range is port_decls.h's MenuRange, which the functions declared there take. */
typedef MenuRange Range;
#else
typedef struct {
    s32 min;
    s32 max;
} Range;
#endif

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
} Pos;

#ifdef TARGET_PC
/* PC: Tex is a drawn text's entry, port_decls.h's TextSlot (unk10 is its width). */
typedef TextSlot Tex;
#else
typedef struct {
    u8 pad0[0x10];
    s16 unk10;
} Tex;
#endif

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
    s16 s;
    s16 t;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Vtx;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

extern Vtx *D_80158328;

u32 func_80034AE0(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF3BC_ovl1 */
Tex *func_800DF3BC_ovl1(s32, s32);
#endif
void func_8011C244_ovl3(Vtx *, s32, s32, s32, s32, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011CD58_ovl3 and func_8011CE80_ovl3 */
s32 func_8011CD58_ovl3(Tex *, Range *, s32);
void func_8011CE80_ovl3(Gfx **, Tex *, Range *, Range *, s32, s32);
#endif

/* func_80129144_ovl3 - name: drawMoveCell(gfx, box, last, text, width, offsetY, flags)
 *
 * Draws one cell of a list of moves (inferred) from the box's first point to point last, offsetY lower: with bit 0
 * of flags clear a coloured back (func_8011C244_ovl3); with it set the text, fitted to width (bit 1) or at least
 * width wide.
 *
 * Terms:
 *   text    0 for none, a text's address, or a number tagged 0x40000000, which the function tags 0xC0000000 (a
 *           number drawn as digits) by setting bit 0x80000000 of any text that is not negative.
 */
#ifdef TARGET_PC
/* PC: the text is a key (port_decls.h, MenuKey), an s32 on the N64: 0 for none, the address of its characters, or a
 * number tagged 0x40000000. The N64 sets bit 0x80000000 of a key that is not negative, which makes such a number one
 * tagged 0xC0000000, drawn as digits; menu_key_is_text holds for what is negative on the N64, so the PC sets the same
 * bit of the same keys. The N64 reads the text's width signed (lh 0x10), so the PC reads TextSlot's u16 width as an
 * s16, as func_8011CD58_ovl3 does. */
void func_80129144_ovl3(Gfx **gfx, Pos *points, s32 last, MenuKey text, s32 width, s32 offsetY, s32 flags) {
    Range x;
    Range y;
    Gfx *g;
    Tex *tex;

    g = *gfx;
    x.min = points[0].x;
    y.min = offsetY - 6;
    x.max = points[last].x;
    y.max = points[last].y + offsetY;
    if (!(flags & 1)) {
        /* PC: the vertices go into the command by their address (DL_ADDR), where the N64 writes the physical address
         * that func_80034AE0 (osVirtualToPhysical) gives. */
        port_dl_write_addr(g++, 0x01004008, D_80158328); /* VTX: 4 vertices, slots 0 to 3 */
        func_8011C244_ovl3(D_80158328++, x.min, y.min, x.max, y.max, 0x40, 0x80, 0xBF, 0x80);
        D_80158328 += 3;
        GW(g++, 0x07000206, 0x604);
    } else {
        if (text == 0) {
            return;
        }
        if (!menu_key_is_text(text)) {
            text |= 0x80000000u;
        }
        tex = func_800DF3BC_ovl1(text, flags & 0x9734);
        if (tex != NULL) {
            if (flags & 0x8000) {
                x.min += 2;
                y.min += 1;
                x.max -= 2;
                y.max -= 1;
            }
            if (flags & 2) {
                width = func_8011CD58_ovl3(tex, &x, width);
            } else if ((s16)tex->width >= width) {
                width = (s16)tex->width;
            }
            func_8011CE80_ovl3(&g, tex, &x, &y, 0, width);
        }
    }
    *gfx = g;
}
#else
void func_80129144_ovl3(Gfx **arg0, Pos *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    Range x;
    Range y;
    Gfx *g;
    Tex *tex;

    g = *arg0;
    x.min = arg1[0].x;
    y.min = arg5 - 6;
    x.max = arg1[arg2].x;
    y.max = arg1[arg2].y + arg5;
    if (!(arg6 & 1)) {
        GW(g++, 0x01004008, func_80034AE0(D_80158328));
        func_8011C244_ovl3(D_80158328++, x.min, y.min, x.max, y.max, 0x40, 0x80, 0xBF, 0x80);
        D_80158328 += 3;
        GW(g++, 0x07000206, 0x604);
    } else {
        if (arg3 == 0) {
            return;
        }
        if (!(arg3 & 0x80000000)) {
            arg3 |= 0x80000000;
        }
        tex = func_800DF3BC_ovl1(arg3, arg6 & 0x9734);
        if (tex != NULL) {
            if (arg6 & 0x8000) {
                x.min += 2;
                y.min += 1;
                x.max -= 2;
                y.max -= 1;
            }
            if (arg6 & 2) {
                arg4 = func_8011CD58_ovl3(tex, &x, arg4);
            } else if (tex->unk10 >= arg4) {
                arg4 = tex->unk10;
            }
            func_8011CE80_ovl3(&g, tex, &x, &y, 0, arg4);
        }
    }
    *arg0 = g;
}
#endif
