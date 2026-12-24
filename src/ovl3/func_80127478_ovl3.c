#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifdef TARGET_PC
/* PC: Range is port_decls.h's MenuRange, which the functions declared there take. */
typedef MenuRange Range;
#else
typedef struct {
    s32 min;
    s32 max;
} Range;
#endif

#ifdef TARGET_PC
/* PC: the box's points are MenuPoints; an entry's +0x68 is a row of D_8014BA98, MenuEntryStyle (its box's points at
 * +0x4); the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuPoint Pos;
typedef MenuEntryStyle Sub;
typedef MenuEntry Part;
#else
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
    u8 pad58[0xA];
    u16 unk62;
    s32 unk64;
    Sub *unk68;
} Part;
#endif

extern u16 D_8014E420[];
extern u8 *D_80106698[][2];

void func_8000A3B8(Gfx **);
void func_800DAC40_ovl1(s32, Range *, Range *);
#ifdef TARGET_PC
/* PC: port_decls.h declares func_800DD6C4_ovl1, func_800DF3BC_ovl1 and func_8011CE80_ovl3. func_80127274_ovl3 takes
 * the text's entry, port_decls.h's TextSlot, as its definition does (an s32 here on the N64). */
void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_8011CA60_ovl3(Gfx **, Range *, Range *, s32, s32, s32, s32);
void func_8011ECC0_ovl3(Gfx **, s32, Range *, Range *);
void func_80122D88_ovl3(Gfx **, s32, Range *, Range *);
void func_80127274_ovl3(Gfx **gfx, Part *part, Pos *points, s32 offsetX, s32 offsetY, TextSlot *text, s32 right,
                        s32 width, s32 flags);
#else
s32 func_800DD6C4_ovl1(s32, s32);
s32 func_800DF3BC_ovl1(u8 *, s32);
void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_8011CA60_ovl3(Gfx **, Range *, Range *, s32, s32, s32, s32);
void func_8011CE80_ovl3(Gfx **, s32, Range *, Range *, s32, s32);
void func_8011ECC0_ovl3(Gfx **, s32, Range *, Range *);
void func_80122D88_ovl3(Gfx **, s32, Range *, Range *);
void func_80127274_ovl3(Gfx **, Part *, Pos *, s32, s32, s32, s32, s32, s32);
#endif
s32 func_80127428_ovl3(s32);

/* func_80127478_ovl3 - name: drawListCell(gfx, part, column, row, scale, width, arg6, flags)
 *
 * Draws cell (column, row) of a two-column list (inferred): for column 0 its back and a key of overlay 1's four
 * (func_80127428_ovl3, D_8014E420), then the text D_80106698[row][column] through func_80127274_ovl3.
 */
void func_80127478_ovl3(Gfx **arg0, Part *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    Range x;
    Range y;
    Range z;
    Range w;
    Gfx *g;
    Pos *p;
    s32 dx;
    s32 dy;
    s32 n;
#ifdef TARGET_PC
    /* PC: the drawn text's entry is a TextSlot (an s32 on the N64). */
    TextSlot *text;
#else
    s32 text;
#endif

    g = *arg0;
    p = arg1->unk68->unk4;
    dx = (arg2 - 0.25) * arg5 * arg4 * (1.0 / 127);
    dy = (arg3 + 1.5) * (arg4 * 14.0) * (1.0 / 127);
    if (arg2 == 0) {
        y.min = p[4].y + dy;
        y.max = p[5].y + dy;
        if (arg1->unk62 != 2 && !(arg7 & 1)) {
            s32 x0 = dx - 4;

            func_8011BD60_ovl3(g++, arg1->unk57, arg1->unk56);
            w.min = p[4].x + x0;
            z.min = w.min - 0xE;
            z.max = arg5 * (arg4 * 0.75) * (1.0 / 127) + arg5;
            func_8011ECC0_ovl3(&g, arg1->unk54, &z, &y);
            func_800DAC40_ovl1(arg1->unk54, &z, &y);
            x.min = w.min + (arg5 - 6.0);
            x.max = z.max;
            func_80122D88_ovl3(&g, 0x51, &x, &y);
            x.min = w.min;
            x.max = w.min + arg5;
            func_8011CA60_ovl3(&g, &x, &y, 0, 0, 0x80, 0x20);
            x.min = z.min;
            x.max = w.min;
            func_8011CA60_ovl3(&g, &x, &y, 0, 0, 0x80, 0x20);
            y.min = p[4].y + dy;
            y.max = p[5].y + dy;
            x.min = x.max - 0xE;
        } else {
            s32 x0 = dx - 4;

            func_8011BD60_ovl3(g++, 0x80, arg1->unk56);
            x.max = p[4].x + x0;
            x.min = x.max - 0xE;
            func_80122D88_ovl3(&g, 0x51, &x, &y);
            func_8011BD60_ovl3(g++, arg1->unk57, arg1->unk56);
        }
        if (arg1->unk62 != 2) {
            n = func_80127428_ovl3(arg3);
            if (n >= 0) {
                text = func_800DD6C4_ovl1(D_8014E420[n], 0x30);
                if (text != 0) {
                    if (arg7 & 2) {
                        func_8011BD60_ovl3(g++, arg1->unk57, arg1->unk56);
                    }
                    func_8000A3B8(&g);
                    func_8011CE80_ovl3(&g, text, &x, &y, 0, 0x10);
                }
            }
        }
    }
#ifdef TARGET_PC
    /* PC: the text's address is a pointer, which the key holds whole (port_decls.h, MenuKey). */
    text = func_800DF3BC_ovl1(menu_key_text(D_80106698[arg3][arg2]), 0x30);
#else
    text = func_800DF3BC_ovl1(D_80106698[arg3][arg2], 0x30);
#endif
    if (text != 0) {
        func_80127274_ovl3(&g, arg1, arg1->unk68->unk4, dx, dy, text, arg5, arg6, arg7);
    }
    *arg0 = g;
}
