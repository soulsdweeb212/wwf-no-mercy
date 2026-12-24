#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: x and y are MenuRanges, as the functions declared in port_decls.h take them; the entries are port_decls.h's
 * MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuRange Range;
#else
typedef struct {
    s32 min;
    s32 max;
} Range;
#endif

#ifdef TARGET_PC
/* PC: Pos is a point of a part's box, port_decls.h's MenuPoint, the type of D_8014BA98's lists (z and flag here are
 * its s and t). */
typedef MenuPoint Pos;
#else
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
} Pos;
#endif

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Edge;

#ifdef TARGET_PC
/* PC: as above. */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x56];
    u8 unk56;
} Part;
#endif

typedef struct {
    u8 pad0[0x116];
    s16 unk116;
    s16 unk118;
} Game;

#ifdef TARGET_PC
/* PC: D_8014BBD4 is +0x4 of row 26 of the entries' looks D_8014BA98 (port_decls.h's MenuEntryStyle, 12 bytes a row
 * on the N64): that row's list of points. */
#define D_8014BBD4 (D_8014BA98[26].unk4)
#else
extern Pos *D_8014BBD4;
#endif
extern u32 D_80156960;
extern Game D_800A9478;

void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_801249AC_ovl3(Gfx **, Part *, Pos *, s32, s32, s32, s32, s32, s32);

/* func_80126124_ovl3 - name: drawBracketBox(gfx, part, edge, entrant, flags)
 *
 * Draws the box of one entrant of the bracket (inferred) at the place edge gives (+0 x, +2 y) from the points at
 * D_8014BBD4, through func_801249AC_ovl3 with picture 0x4584; marks it selected (0x100) when it is one of the current
 * pair and not yet out (D_80156960), done (0x80) when entrant >= flags & 0xFF.
 */
void func_80126124_ovl3(Gfx **arg0, Part *arg1, Edge *arg2, s32 arg3, s32 arg4) {
    Range x;
    Range y;
    Gfx *g;
    Pos *p;
    s32 flags;
    s32 id;

    g = *arg0;
    p = D_8014BBD4;
    if (arg3 >= 0 && !(arg4 & 0x800)) {
        x.min = p[0].x + arg2->unk0;
        y.min = p[0].y + arg2->unk2;
        x.max = p[1].x + arg2->unk0;
        y.max = p[1].y + arg2->unk2;
        func_8011BD60_ovl3(g++, 0, arg1->unk56);
        flags = (arg3 & 0xF) | (arg4 & 0xE00);
        if (!(arg4 & 0x800) && arg3 >= 0 && (arg4 & 0x100) && !(D_80156960 & (1 << arg3)) &&
            (arg3 == D_800A9478.unk116 || arg3 == D_800A9478.unk118)) {
            flags |= 0x100;
        }
        if (arg3 >= (arg4 & 0xFF)) {
            flags |= 0x80;
        }
        /* three cases, one picture; which test the last two had is a guess (no code is left of it) */
        if (arg3 < 0 || (arg4 & 0x800)) {
            id = 0x4584;
            flags |= 0x800;
        } else if (flags & 0x100) {
            id = 0x4584;
        } else {
            id = 0x4584;
        }
        func_801249AC_ovl3(&g, arg1, p, flags, id, 0x65, arg2->unk0, arg2->unk2, 0);
        *arg0 = g;
    }
}
