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
    u8 pad0[0x54];
    s16 unk54;
    u8 unk56;
    u8 unk57;
    u8 pad58[0x10];
    Sub *unk68;
} Part;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

void func_800DAC40_ovl1(s32, Range *, Range *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF3BC_ovl1 */
s32 func_800DF3BC_ovl1(s32, s32);
#endif
void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_80122D88_ovl3(Gfx **, s32, Range *, Range *);

/* func_8012990C_ovl3 - name: drawMoveCellBack(gfx, part, kind, offsetY, flags)
 *
 * Draws the back of a cell of the move lists by kind 0x5800 to 0x5B00 (pictures 0x4D, 0x4F, 0x50, 0x51 over the
 * box's points 12 to 15, 0 to 11 or 5 to 11), lit unless bit 1 of flags.
 */
void func_8012990C_ovl3(Gfx **arg0, Part *arg1, s32 arg2, s32 arg3, s32 arg4) {
    Range x;
    Range y;
    Gfx *g;
    Pos *p;
    s32 id;

    g = *arg0;
    p = arg1->unk68->unk4;
    GW(g++, 0xE7000000, 0);
    GW(g++, 0xE3001001, 0x8000);
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    switch (arg2) {
    case 0x5800:
        x.min = p[12].x;
        y.min = arg3 - 6;
        x.max = p[13].x;
        y.max = p[13].y + arg3;
        if (arg4 & 4) {
            id = 0x4D;
        } else {
            id = 0x51;
        }
        break;
    case 0x5900:
        x.min = p[14].x;
        y.min = arg3 - 6;
        x.max = p[15].x;
        y.max = p[15].y + arg3;
        id = 0x51;
        break;
    case 0x5A00:
        x.min = p[0].x;
        y.min = arg3 - 6;
        x.max = p[11].x;
        y.max = p[11].y + arg3 + 12;
        func_800DF3BC_ovl1(0x50, 0);
        if (arg4 & 4) {
            id = 0x50;
        } else {
            id = 0x4F;
        }
        break;
    case 0x5B00:
        x.min = p[5].x;
        y.min = arg3 - 6;
        x.max = p[11].x;
        y.max = p[11].y + arg3;
        id = 0x4F;
        break;
    default:
        return;
    }
    if (!(arg4 & 3)) {
        func_800DAC40_ovl1(arg1->unk54, &x, &y);
    }
    if (!(arg4 & 2)) {
        func_8011BD60_ovl3(g++, arg1->unk57, arg1->unk56);
    } else {
        func_8011BD60_ovl3(g++, 0x80, arg1->unk56);
    }
    func_80122D88_ovl3(&g, id, &x, &y);
    *arg0 = g;
}
