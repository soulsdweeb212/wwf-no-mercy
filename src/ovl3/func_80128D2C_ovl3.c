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
    u8 pad0[0x48];
    s16 unk48;
    u8 pad4A[2];
    s8 unk4C;
    u8 pad4D[7];
    s16 unk54;
    u8 unk56;
    u8 unk57;
    u8 pad58[8];
    u16 unk60;
    u16 unk62;
    s32 unk64;
    Sub *unk68;
    u8 pad6C[8];
    s16 unk74;
    s16 unk76;
    s16 unk78;
} Part;
#endif

typedef struct {
    u16 unk0;
    u16 unk2;
    s8 unk4;
    s8 unk5;
    s8 unk6;
    s8 unk7;
    u8 unk8;
    u8 unk9;
} Row;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Item;

typedef struct {
    Item *unk0;
    u16 unk4;
    u16 unk6;
} ItemList;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

extern Row D_8014F7AC[];
extern ItemList D_8014F664[];
extern u8 D_80106268[];

void func_8000A3B8(Gfx **);
void func_800DAC40_ovl1(s32, Range *, Range *);
void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_8011E2B4_ovl3(Gfx **, s32, s32, s32, Range *, Range *);
void func_8011EBB0_ovl3(Gfx **, s32, s32, s32, s32, s32);
void func_80122D88_ovl3(Gfx **, s32, Range *, Range *);
void func_8012872C_ovl3(Gfx **, Part *, Item *, s32);
void func_80128800_ovl3(Gfx **, Part *, s32, s32);
Item *func_801288B4_ovl3(ItemList *, s32);

/* func_80128D2C_ovl3 - name: drawChoiceList(gfx, part, index)
 *
 * Draws the open list of values of option index (inferred): a scroll bar for more than 8, the rows (as
 * func_80128A3C_ovl3's value) scrolling in as the part's +0x48 counts.
 *
 * Terms:
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 */
void func_80128D2C_ovl3(Gfx **arg0, Part *arg1, s32 arg2) {
    Range x, x1, x2;
    Range y, y1;
    Gfx *g;
    Row *row;
    ItemList *list;
    s32 t;
    s32 count;
    s32 i;
    s32 n;
    s32 k;
    s32 dy;

    g = *arg0;
    t = arg1->unk48;
    if (t <= 0) {
        t += 0x7F;
    }
    row = &D_8014F7AC[arg2];
    list = &D_8014F664[row->unk2 + arg1->unk78];
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    if (arg1->unk76 > 8) {
        x.min = arg1->unk68->unk4[6].x;
        y.min = arg1->unk68->unk4[6].y;
        x.max = arg1->unk68->unk4[7].x;
        y.max = arg1->unk68->unk4[7].y;
        if (row->unk4 >= 2) {
            y.min += t * (16.0 / 127);
            n = 8;
        } else {
            n = 7;
        }
        y.max += n * (t * 16.0) * (1.0 / 127);
        func_8011E2B4_ovl3(&g, arg1->unk74, 8, arg1->unk76, &x, &y);
        count = 8;
    } else {
        count = arg1->unk76;
    }
    x1.min = arg1->unk68->unk4[4].x;
    y1.min = arg1->unk68->unk4[4].y;
    x1.max = arg1->unk68->unk4[3].x;
    y1.max = arg1->unk68->unk4[3].y;
    x2.min = arg1->unk68->unk4[2].x;
    y1.min = arg1->unk68->unk4[2].y;
    for (i = 0x12; i > 0; i--) {
        if (i & 1) {
            n = arg1->unk4C - (i >> 1);
        } else {
            n = arg1->unk4C + (i >> 1);
        }
        if (n < 0 || n >= count) {
            continue;
        }
        k = n;
        if (row->unk4 >= 2) {
            k = n + 1;
        }
        dy = k * (t * 16.0) * (1.0 / 127);
        if (arg1->unk48 == 0 && n == arg1->unk4C) {
            func_8011EBB0_ovl3(&g, 0x8112, 0, arg1->unk54, 0, dy);
        }
        x.min = x2.min;
        y.min = y1.min + dy;
        x.max = x1.max;
        y.max = y1.max + dy;
        if (n == arg1->unk4C) {
            func_800DAC40_ovl1(arg1->unk54, &x, &y);
        } else {
            func_8011BD60_ovl3(g++, 0x80, arg1->unk56);
        }
        func_80122D88_ovl3(&g, 0x4F, &x, &y);
        if (n != arg1->unk4C) {
            func_8011BD60_ovl3(g++, 0, arg1->unk56);
        }
        func_8000A3B8(&g);
        if (list->unk6 != 0) {
            func_8012872C_ovl3(&g, arg1, func_801288B4_ovl3(list, D_80106268[arg1->unk74 + n]), dy);
        } else {
            func_80128800_ovl3(&g, arg1, D_80106268[arg1->unk74 + n], dy);
        }
    }
    *arg0 = g;
}
