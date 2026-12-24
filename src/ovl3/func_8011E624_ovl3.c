#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifdef TARGET_PC
/* PC: x and y are MenuRanges, as the functions declared in port_decls.h take them; the box's points are MenuPoints;
 * an entry's +0x68 is a row of D_8014BA98, MenuEntryStyle (its box's points at +0x4); the entries are port_decls.h's
 * MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuRange Range;
typedef MenuPoint Pos;
typedef MenuEntryStyle Sub;
typedef MenuEntry Obj;
#else
typedef struct {
    s32 min;
    s32 max;
} Range;

typedef struct {
    s16 x, y, z;
    u16 flag;
} Pos;

typedef struct {
    s32 unk0;
    Pos *unk4;
} Sub;

typedef struct {
    u8 pad0[0x56];
    u8 unk56;
    u8 pad57[0xA];
    u8 unk61;
    u16 unk62;
    u8 pad64[4];
    Sub *unk68;
} Obj;
#endif

void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_8011E2B4_ovl3(Gfx **, s32, s32, s32, Range *, Range *);

/* func_8011E624_ovl3 - name: drawPartScrollBar(gfx, part)
 *
 * Draws a part's scroll bar (func_8011E2B4_ovl3) in its first two points: first +0x61, shown +0x62's low byte, total
 * its high byte.
 *
 * Terms:
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 */
void func_8011E624_ovl3(Gfx **arg0, Obj *arg1) {
    Range x;
    Range y;
    Gfx *g;
    s32 first;
    s32 count;
    s32 n;

    g = *arg0;
#ifdef TARGET_PC
    /* PC: the N64 reads the byte +0x61, the low byte of the u16 at +0x60 */
    first = arg1->unk60 & 0xFF;
#else
    first = arg1->unk61;
#endif
    count = arg1->unk62 & 0xFF;
    n = arg1->unk62 >> 8;
    x.min = arg1->unk68->unk4[0].x;
    y.min = arg1->unk68->unk4[0].y;
    x.max = arg1->unk68->unk4[1].x;
    y.max = arg1->unk68->unk4[1].y;
    GW(g++, 0xE7000000, 0);
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    GW(g++, 0xE3001001, 0x8000);
    func_8011BD60_ovl3(g++, 0, arg1->unk56);
    func_8011E2B4_ovl3(&g, first, count, n, &x, &y);
    *arg0 = g;
}
