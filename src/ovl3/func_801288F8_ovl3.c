#include "common.h"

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
    u8 pad0[0x68];
    Sub *unk68;
} Part;
#endif

typedef struct {
    u8 pad0[0x108];
    s16 unk108;
} Game;

extern Game D_800A9478;

#ifdef TARGET_PC
/* PC: port_decls.h declares func_800E06D8_ovl1. func_8011CA60_ovl3 takes the cursor as a Gfx pointer, as its
 * definition does. */
void func_800DAC40_ovl1(s32, Range *, Range *);
void func_8011CA60_ovl3(Gfx **gfx, Range *x, Range *y, s32 s0, s32 t0, s32 s1, s32 t1);

/* PC: the cursor is a Gfx pointer (an s32 on the N64). */
void func_801288F8_ovl3(Gfx **gfx, Part *part) {
    Range x;
    Range y;
    Range r;
    Gfx *g;

    g = *gfx;
    if (func_800E06D8_ovl1(&g, 0x53) != NULL) {
        x.min = part->unk68->unk4[2].x;
        y.min = part->unk68->unk4[2].y;
        x.max = part->unk68->unk4[3].x;
        y.max = part->unk68->unk4[3].y;
        func_800DAC40_ovl1(D_800A9478.unk108, &x, &y);
        r.min = x.min;
        r.max = part->unk68->unk4[10].x;
        func_8011CA60_ovl3(&g, &r, &y, 0, 0, 0x10, 0x10);
        r.min = part->unk68->unk4[11].x;
        r.max = x.max;
        func_8011CA60_ovl3(&g, &r, &y, 0x70, 0, 0x80, 0x10);
    }
    *gfx = g;
}
#else
s32 func_800E06D8_ovl1(s32 *, s32);
void func_800DAC40_ovl1(s32, Range *, Range *);
void func_8011CA60_ovl3(s32 *, Range *, Range *, s32, s32, s32, s32);

/* func_801288F8_ovl3 - name: drawItemArrows(gfx, part)
 *
 * Draws the two halves of picture 0x53 at the ends of the box's second span (the arrows of a choice, inferred).
 */
void func_801288F8_ovl3(s32 *arg0, Part *arg1) {
    Range x;
    Range y;
    Range r;
    s32 g;

    g = *arg0;
    if (func_800E06D8_ovl1(&g, 0x53) != 0) {
        x.min = arg1->unk68->unk4[2].x;
        y.min = arg1->unk68->unk4[2].y;
        x.max = arg1->unk68->unk4[3].x;
        y.max = arg1->unk68->unk4[3].y;
        func_800DAC40_ovl1(D_800A9478.unk108, &x, &y);
        r.min = x.min;
        r.max = arg1->unk68->unk4[10].x;
        func_8011CA60_ovl3(&g, &r, &y, 0, 0, 0x10, 0x10);
        r.min = arg1->unk68->unk4[11].x;
        r.max = x.max;
        func_8011CA60_ovl3(&g, &r, &y, 0x70, 0, 0x80, 0x10);
    }
    *arg0 = g;
}
#endif
