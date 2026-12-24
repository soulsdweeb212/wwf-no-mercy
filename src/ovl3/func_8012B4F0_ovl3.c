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
} Part;
#endif

typedef struct {
    u8 unk0;
    u8 pad1[0x35];
} Career;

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

extern Career D_80158170[];

void func_8000A3B8(Gfx **);
void func_800DAC40_ovl1(s32, Range *, Range *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD6C4_ovl1 and func_800DF3BC_ovl1 */
Tex *func_800DD6C4_ovl1(s32, s32);
Tex *func_800DF3BC_ovl1(u8 *, s32);
#endif
void func_8011BD60_ovl3(Gfx *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011CD58_ovl3 and func_8011CE80_ovl3 */
s32 func_8011CD58_ovl3(Tex *, Range *, s32);
void func_8011CE80_ovl3(Gfx **, Tex *, Range *, Range *, s32, s32);
#endif
void func_80122D88_ovl3(Gfx **, s32, Range *, Range *);
u8 *func_80127120_ovl3(s32);

/* func_8012B4F0_ovl3 - name: drawCareerSlot(gfx, part)
 *
 * Draws one slot of the career files (inferred): with bit 0x80 the first career's name; else the slot's back
 * (picture 0x43 for an empty slot, D_80158170[n] + 0 being 0, with character 0xF196) or picture 0x40 and the six
 * fields func_80127120_ovl3 gives for 0x510D to 0x5112.
 */
void func_8012B4F0_ovl3(Gfx **arg0, Part *arg1) {
    Range x;
    Range y;
    Gfx *g;
    Tex *tex;
    s32 n;
    s32 i;

    g = *arg0;
    GW(g++, 0xE7000000, 0);
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    n = arg1->unk60 & 3;
    if (arg1->unk60 & 0x80) {
        x.min = arg1->unk68->unk4[2].x;
        y.min = arg1->unk68->unk4[2].y;
        x.max = arg1->unk68->unk4[3].x;
        y.max = arg1->unk68->unk4[3].y;
        func_80122D88_ovl3(&g, 0x4593, &x, &y);
#ifdef TARGET_PC
        /* PC: the text's address is a pointer, which the key holds whole; func_80127120_ovl3 gives NULL for no text,
         * the key 0 (port_decls.h, MenuKey and menu_key_text_or_none). */
        tex = func_800DF3BC_ovl1(menu_key_text_or_none(func_80127120_ovl3(0x510D)), 0x30);
#else
        tex = func_800DF3BC_ovl1(func_80127120_ovl3(0x510D), 0x30);
#endif
        if (tex != NULL) {
            x.min = arg1->unk68->unk4[0].x;
            y.min = arg1->unk68->unk4[0].y;
            x.max = arg1->unk68->unk4[1].x;
            y.max = arg1->unk68->unk4[1].y;
            func_8011CE80_ovl3(&g, tex, &x, &y, 0, 0x50);
        }
    } else {
        func_8011BD60_ovl3(g++, arg1->unk57, arg1->unk56);
        x.min = arg1->unk68->unk4[0].x;
        y.min = arg1->unk68->unk4[0].y;
        x.max = arg1->unk68->unk4[1].x;
        y.max = arg1->unk68->unk4[1].y;
        func_800DAC40_ovl1(arg1->unk54, &x, &y);
        if (D_80158170[n].unk0 == 0) {
            func_80122D88_ovl3(&g, 0x43, &x, &y);
            func_8011BD60_ovl3(g++, 0, arg1->unk56);
            func_8000A3B8(&g);
            tex = func_800DD6C4_ovl1(0xF196, 0x8030);
            if (tex != NULL) {
                x.min = arg1->unk68->unk4[12].x;
                y.min = arg1->unk68->unk4[12].y;
                x.max = arg1->unk68->unk4[13].x;
                y.max = arg1->unk68->unk4[13].y;
                func_8011CE80_ovl3(&g, tex, &x, &y, 0, func_8011CD58_ovl3(tex, &x, 0x80));
            }
        } else {
            func_80122D88_ovl3(&g, 0x40, &x, &y);
            func_8011BD60_ovl3(g++, 0, arg1->unk56);
            func_8000A3B8(&g);
            for (i = 0; i < 6; i++) {
#ifdef TARGET_PC
                /* PC: the text's address as a key, as above. */
                tex = func_800DF3BC_ovl1(menu_key_text_or_none(func_80127120_ovl3(i + 0x510D)), 0x8030);
#else
                tex = func_800DF3BC_ovl1(func_80127120_ovl3(i + 0x510D), 0x8030);
#endif
                if (tex != NULL) {
                    x.min = arg1->unk68->unk4[i * 2 + 2].x;
                    y.min = arg1->unk68->unk4[i * 2 + 2].y;
                    x.max = arg1->unk68->unk4[i * 2 + 3].x;
                    y.max = arg1->unk68->unk4[i * 2 + 3].y;
                    x.max -= 4;
#ifdef TARGET_PC
                    /* PC: the point's +0x4 is MenuPoint's s */
                    func_8011CE80_ovl3(&g, tex, &x, &y, 0, arg1->unk68->unk4[i * 2 + 3].s);
#else
                    func_8011CE80_ovl3(&g, tex, &x, &y, 0, arg1->unk68->unk4[i * 2 + 3].z);
#endif
                }
            }
        }
    }
    *arg0 = g;
}
