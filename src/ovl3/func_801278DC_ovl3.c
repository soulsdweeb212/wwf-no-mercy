#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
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
    u8 pad0[0x4C];
    s8 unk4C;
    u8 pad4D[0x15];
    u16 unk62;
    s32 unk64;
    Sub *unk68;
    u8 pad6C[8];
    s16 unk74;
    s16 unk76;
} Part;
#endif

extern s16 D_8014E570[];

#ifdef TARGET_PC
/* PC: port_decls.h declares func_800DD6C4_ovl1 and func_800DF4D0_ovl1. func_80127274_ovl3 takes the text's entry,
 * port_decls.h's TextSlot, as its definition does (an s32 here on the N64). */
void func_8011E2B4_ovl3(Gfx **, s32, s32, s32, Range *, Range *);
void func_80127274_ovl3(Gfx **gfx, Part *part, Pos *points, s32 offsetX, s32 offsetY, TextSlot *text, s32 right,
                        s32 width, s32 flags);
#else
s32 func_800DD6C4_ovl1(s32, s32);
s32 func_800DF4D0_ovl1(s32, s32);
void func_8011E2B4_ovl3(Gfx **, s32, s32, s32, Range *, Range *);
void func_80127274_ovl3(Gfx **, Part *, Pos *, s32, s32, s32, s32, s32, s32);
#endif
void func_80127478_ovl3(Gfx **, Part *, s32, s32, s32, s32, s32, s32);
s32 func_80127880_ovl3(s32, s32);

/* func_801278DC_ovl3 - name: drawListColumn(gfx, part, scale, kind, width, arg5)
 *
 * Draws the rows of a list by kind (inferred): 6 the two-column list (func_80127478_ovl3), the selected row last;
 * 0 and 1 three numbers (func_800DF4D0_ovl1) or character 0xF316; others eight rows of characters
 * (func_80127880_ovl3) from the part's +0x4C, the selected one last, and a scroll bar (func_8011E2B4_ovl3) for more
 * than 8.
 *
 * Terms:
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 */
void func_801278DC_ovl3(Gfx **arg0, Part *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    Range x;
    Range y;
    Gfx *g;
    s32 flags;
    s32 i;
    s32 j;
    s32 max;
#ifdef TARGET_PC
    /* PC: the drawn text's entry is a TextSlot (an s32 on the N64). */
    TextSlot *text;
#else
    s32 text;
#endif
    s32 dy;

    g = *arg0;
    flags = 0x8030;
    switch (arg3) {
    case 6:
        for (i = 0; i < 8; i++) {
            if (arg1->unk62 == 2) {
                for (j = 0; j < 2; j++) {
                    if (i != arg1->unk74 || j != arg1->unk76) {
                        func_80127478_ovl3(&g, arg1, j, i, arg2, arg4, arg5, 1);
                    }
                }
            } else if (i != arg1->unk74) {
                func_80127478_ovl3(&g, arg1, 0, i, arg2, arg4, arg5, 1);
                func_80127478_ovl3(&g, arg1, 1, i, arg2, arg4, arg5, 1);
            }
        }
        if (arg1->unk74 >= 0) {
            if (arg1->unk62 == 2) {
                func_80127478_ovl3(&g, arg1, arg1->unk76, arg1->unk74, arg2, arg4, arg5, 0);
            } else {
                func_80127478_ovl3(&g, arg1, 0, arg1->unk74, arg2, arg4, arg5, 2);
                func_80127478_ovl3(&g, arg1, 1, arg1->unk74, arg2, arg4, arg5, 2);
            }
        }
        break;
    case 0:
    case 1:
        flags = 0x8830;
        if (arg3 == 1) {
            flags = 0x8870;
            j = 2;
            max = 410;
        } else {
            j = 1;
            max = 95;
        }
        for (i = 0; i < 3; i++) {
            if (D_8014E570[i * 3 + j] != 0) {
                text = func_800DF4D0_ovl1(D_8014E570[i * 3 + j], flags);
            } else if (arg1->unk74 <= max) {
                text = func_800DF4D0_ovl1(arg1->unk74, flags);
            } else {
                text = func_800DD6C4_ovl1(0xF316, flags);
            }
            if (text != 0) {
                func_80127274_ovl3(&g, arg1, arg1->unk68->unk4, 0, D_8014E570[i * 3] * (arg2 * 17.5) * (1.0 / 127), text, arg4, arg5, i != 2);
            }
        }
        break;
    default:
        j = arg1->unk74 - arg1->unk4C;
        for (i = 0; i < 8; i++) {
            if (i != j) {
                text = func_800DD6C4_ovl1(func_80127880_ovl3(arg3, arg1->unk4C + i), flags);
                if (text != 0) {
                    func_80127274_ovl3(&g, arg1, arg1->unk68->unk4, 0, i * (arg2 * 14.0) * (1.0 / 127), text, arg4, arg5, 1);
                }
            }
        }
        if (j >= 0 && j < 8) {
            dy = j * (arg2 * 14.0) * (1.0 / 127);
            text = func_800DD6C4_ovl1(func_80127880_ovl3(arg3, arg1->unk74), flags);
            if (text != 0) {
                func_80127274_ovl3(&g, arg1, arg1->unk68->unk4, 0, dy, text, arg4, arg5, 0);
            }
        }
        if (arg1->unk76 >= 9) {
            x.min = arg4 + 4;
            x.max = arg4 + 0xC;
            y.min = -7;
            y.max = arg2 * (98.0 / 127) + 7.0;
            func_8011E2B4_ovl3(&g, arg1->unk4C, 8, arg1->unk76, &x, &y);
        }
        break;
    }
    *arg0 = g;
}
