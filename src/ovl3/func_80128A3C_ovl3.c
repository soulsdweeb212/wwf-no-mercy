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
    u8 pad58[8];
    u16 unk60;
    u16 unk62;
    s32 unk64;
    Sub *unk68;
    u8 pad6C[0xC];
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

#ifdef TARGET_PC
/* PC: Tex is a drawn text's entry, port_decls.h's TextSlot (unk10 is its width). */
typedef TextSlot Tex;
#else
typedef struct {
    u8 pad0[0x10];
    s16 unk10;
} Tex;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

extern Row D_8014F7AC[];
extern ItemList D_8014F664[];

void func_8000A3B8(Gfx **);
void func_800DAC40_ovl1(s32, Range *, Range *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD6C4_ovl1 */
Tex *func_800DD6C4_ovl1(s32, s32);
#endif
s32 func_800E7180_ovl1(s32);
void func_8011BD60_ovl3(Gfx *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011CD58_ovl3 and func_8011CE80_ovl3 */
s32 func_8011CD58_ovl3(Tex *, Range *, s32);
void func_8011CE80_ovl3(Gfx **, Tex *, Range *, Range *, s32, s32);
#endif
void func_80122D88_ovl3(Gfx **, s32, Range *, Range *);
void func_8012872C_ovl3(Gfx **, Part *, Item *, s32);
void func_80128800_ovl3(Gfx **, Part *, s32, s32);
Item *func_801288B4_ovl3(ItemList *, s32);
void func_801288F8_ovl3(Gfx **, Part *);

/* func_80128A3C_ovl3 - name: drawChoicePart(gfx, part, index)
 *
 * Draws an option of row index of D_8014F7AC (inferred: a setting with a list of values in D_8014F664): its back,
 * its arrows when it has several values, its name (a character), and its value: a character, the name of the item
 * func_801288B4_ovl3 finds, or a number.
 */
void func_80128A3C_ovl3(Gfx **arg0, Part *arg1, s32 arg2) {
    Range x;
    Range y;
    Gfx *g;
    Row *row;
    ItemList *list;
    Tex *tex;

    g = *arg0;
    row = &D_8014F7AC[arg2];
    list = &D_8014F664[row->unk2 + arg1->unk78];
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    if (arg1->unk57 != 0) {
        func_8011BD60_ovl3(g++, arg1->unk57, arg1->unk56);
    }
    x.min = arg1->unk68->unk4[0].x;
    y.min = arg1->unk68->unk4[0].y;
    x.max = arg1->unk68->unk4[3].x;
    y.max = arg1->unk68->unk4[3].y;
    func_800DAC40_ovl1(arg1->unk54, &x, &y);
    func_80122D88_ovl3(&g, 0x4F, &x, &y);
    if (arg1->unk57 != 0) {
        func_8011BD60_ovl3(g++, 0, arg1->unk56);
    }
    if ((arg1->unk62 & 0x8000) && row->unk4 >= 2 && func_800E7180_ovl1(arg2) >= 2) {
        func_801288F8_ovl3(&g, arg1);
    }
    func_8000A3B8(&g);
    tex = func_800DD6C4_ovl1(row->unk0, 0x8030);
    if (tex != NULL) {
        x.min = arg1->unk68->unk4[0].x;
        y.min = arg1->unk68->unk4[0].y;
        x.max = arg1->unk68->unk4[1].x;
        y.max = arg1->unk68->unk4[1].y;
        func_8011CE80_ovl3(&g, tex, &x, &y, 0, func_8011CD58_ovl3(tex, &x, 0x50));
    }
    if (arg1->unk62 & 0x8000) {
        tex = func_800DD6C4_ovl1(list->unk4, 0x8030);
        if (tex != NULL) {
            x.min = arg1->unk68->unk4[10].x;
            x.max = arg1->unk68->unk4[11].x;
            func_8011CE80_ovl3(&g, tex, &x, &y, 0, func_8011CD58_ovl3(tex, &x, 0x90));
        }
    } else if (list->unk6 != 0) {
        func_8012872C_ovl3(&g, arg1, func_801288B4_ovl3(list, arg1->unk62), 0);
    } else {
        func_80128800_ovl3(&g, arg1, arg1->unk62, 0);
    }
    *arg0 = g;
}
