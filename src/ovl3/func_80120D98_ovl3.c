#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: port_decls.h's MenuRange, the type of func_8011D5C8_ovl3's x and y there. */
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
#else
typedef struct {
    s16 x, y, z;
    u16 flag;
} Pos;

typedef struct {
    s32 unk0;
    Pos *unk4;
} Sub;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifdef TARGET_PC
/* PC: as above. */
typedef MenuEntry Obj;
#else
typedef struct {
    u8 pad0[0x56];
    u8 unk56;
    u8 unk57;
    u8 pad58[0x10];
    Sub *unk68;
} Obj;
#endif

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Title;

typedef struct {
    s16 unk0;
    char name[0x36];
} Wrestler;

extern Title *D_800F612C;
#ifdef TARGET_PC
/* PC: D_800A99B4 is +0x24 of the first of the twelve rows of D_800A9990 (port_decls.h's Stable, 0x38 bytes a row), the
 * one variable there: D_800A99B4[k].name is row k's name. */
extern Stable D_800A9990[12];
#else
extern Wrestler D_800A99B4[];
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AE38 and func_8000A830 */
s32 func_8000AE38(s32);
#endif
s32 func_8000ADFC(s32);
#ifndef TARGET_PC /* on PC, as above */
char *func_8000A830(s32, s32);
#endif
void func_8000A3B8(Gfx **);
void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_80122D88_ovl3(Gfx **, s32, Range *, Range *);
char *func_80112DD8_ovl3(Title *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011D5C8_ovl3, which takes the text as a MenuKey */
void func_8011D5C8_ovl3(Gfx **, char *, s32, Range *, Range *, s32, s32);
#endif

/* func_80120D98_ovl3 - name: drawTitleLine(gfx, part, title, dy, wide)
 *
 * Draws a title's line (inferred: a championship): a background of six pieces (wide) or one (picture 0x4A), then
 * texts from the title's row of D_800F612C (10 bytes each): func_80112DD8_ovl3's text 1 (wide) or text 0 and the
 * holder's name (D_800A99B4, for ids below 0xD00), and the wrestler's name (func_8000A830).
 */
void func_80120D98_ovl3(Gfx **arg0, Obj *arg1, s32 arg2, s32 arg3, s32 arg4) {
    Range x;
    Range y;
    Gfx *g;
    Pos *pos;
    Title *title;
    s32 id;
    s32 i;

    g = *arg0;
    pos = arg1->unk68->unk4;
    id = func_8000AE38(arg2);
    func_8011BD60_ovl3(g++, arg1->unk57, arg1->unk56);
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    GW(g++, 0xFA000000, 0x80);
    y.min = pos[1].y + arg3;
    y.max = pos[10].y + arg3;
    if (arg4 != 0) {
        for (i = 0; i < 6; i++) {
            x.min = pos[i + 1].x;
            x.max = pos[i + 2].x;
            if (i & 1) {
                func_80122D88_ovl3(&g, 0x4591, &x, &y);
            } else {
                func_80122D88_ovl3(&g, 0x4590, &x, &y);
            }
        }
    } else {
        x.min = pos[0].x;
        x.max = pos[9].x;
        func_80122D88_ovl3(&g, 0x4A, &x, &y);
    }
    func_8011BD60_ovl3(g++, 0, arg1->unk56);
    func_8000A3B8(&g);
    title = &D_800F612C[arg2];
    if (arg4 != 0) {
        x.min = pos[0].x;
        x.max = pos[7].x;
#ifdef TARGET_PC
        /* PC: each text goes to func_8011D5C8_ovl3 as a text's key (port_decls.h, MenuKey). */
        func_8011D5C8_ovl3(&g, menu_key_text(func_80112DD8_ovl3(title, 1)), 0x30, &x, &y, 0, 0x90);
#else
        func_8011D5C8_ovl3(&g, func_80112DD8_ovl3(title, 1), 0x30, &x, &y, 0, 0x90);
#endif
        x.min = pos[1].x;
        x.max = pos[0].x;
    } else {
        x.min = pos[12].x;
        x.max = pos[6].x;
#ifdef TARGET_PC
        /* PC: as above; the wrestler's name is a row of D_800A9990 (above). */
        func_8011D5C8_ovl3(&g, menu_key_text(func_80112DD8_ovl3(title, 0)), 0x30, &x, &y, 0, 0x80);
        if ((id & 0xF00) < 0xD00) {
            x.min = pos[13].x;
            x.max = pos[9].x;
            func_8011D5C8_ovl3(&g, menu_key_text(D_800A9990[func_8000ADFC(id)].name), 0x30, &x, &y, 0, 0x60);
        }
#else
        func_8011D5C8_ovl3(&g, func_80112DD8_ovl3(title, 0), 0x30, &x, &y, 0, 0x80);
        if ((id & 0xF00) < 0xD00) {
            x.min = pos[13].x;
            x.max = pos[9].x;
            func_8011D5C8_ovl3(&g, D_800A99B4[func_8000ADFC(id)].name, 0x30, &x, &y, 0, 0x60);
        }
#endif
        x.min = pos[0].x;
        x.max = pos[3].x;
    }
#ifdef TARGET_PC
    /* PC: as above. */
    func_8011D5C8_ovl3(&g, menu_key_text(func_8000A830(id, 0)), 0x30, &x, &y, 0, 0x80);
#else
    func_8011D5C8_ovl3(&g, func_8000A830(id, 0), 0x30, &x, &y, 0, 0x80);
#endif
    *arg0 = g;
}
