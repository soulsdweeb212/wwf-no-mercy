#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: x and y are MenuRanges, as the functions declared in port_decls.h take them; the box's points are MenuPoints;
 * an entry's +0x68 is a row of D_8014BA98, MenuEntryStyle (its box's points at +0x4); the entries are port_decls.h's
 * MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuRange Range;
typedef MenuPoint Pos;
typedef MenuEntryStyle Sub;
typedef MenuEntry Part;
#else
typedef struct {
    s32 min;
    s32 max;
} Range;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
} Pos;

typedef struct {
    s32 unk0;
    Pos *unk4;
} Sub;

typedef struct {
    u8 pad0[0x56];
    u8 unk56;
    u8 pad57[9];
    u16 unk60;
    u8 pad62[6];
    Sub *unk68;
    u8 pad6C[8];
    s16 unk74;
    s16 unk76;
} Part;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_8011E2B4_ovl3(Gfx **, s32, s32, s32, Range *, Range *);

/* func_80129B2C_ovl3 - name: drawMoveScrollBar(gfx, part, height)
 *
 * Draws the scroll bar of a move list (func_8011E2B4_ovl3) from the box's points 16 to 19, height high, with 8, 6 or
 * 9 rows shown by kind 0x5900 to 0x5B00.
 */
void func_80129B2C_ovl3(Gfx **arg0, Part *arg1, s32 arg2) {
    Range x;
    Range y;
    Gfx *g;
    Pos *p;

    g = *arg0;
    p = arg1->unk68->unk4;
    x.min = p[16].x;
    y.min = p[16].y;
    x.max = p[19].x;
    y.max = y.min + arg2;
    GW(g++, 0xE7000000, 0);
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    GW(g++, 0xE3001001, 0x8000);
    func_8011BD60_ovl3(g++, 0, arg1->unk56);
    switch (arg1->unk60 & 0xFF00) {
    case 0x5900:
        x.min -= 0x1C;
        x.max -= 0x1C;
        func_8011E2B4_ovl3(&g, arg1->unk74, 8, arg1->unk76, &x, &y);
        break;
    case 0x5A00:
        func_8011E2B4_ovl3(&g, arg1->unk74, 6, arg1->unk76, &x, &y);
        break;
    case 0x5B00:
        func_8011E2B4_ovl3(&g, arg1->unk74, 9, arg1->unk76, &x, &y);
        break;
    }
    *arg0 = g;
}
