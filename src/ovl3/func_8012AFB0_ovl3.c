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
    u8 pad0[0x4C];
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
} Part;
#endif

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

extern u16 D_80147F60[];

void func_8000A3B8(Gfx **);
void func_800DAC40_ovl1(s32, Range *, Range *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD670_ovl1, func_800DF3BC_ovl1, func_800E06D8_ovl1,
                   * func_800E0E04_ovl1, func_800E1024_ovl1, func_8010ACD4_ovl3 and func_8010AD10_ovl3 */
Tex *func_800DD670_ovl1(Gfx **, s32, s32);
Tex *func_800DF3BC_ovl1(u8 *, s32);
Tex *func_800E06D8_ovl1(Gfx **, s32);
Tex *func_800E0E04_ovl1(Gfx **, char *, s32);
Tex *func_800E1024_ovl1(Gfx **, s32, s32);
u8 *func_8010ACD4_ovl3(s32);
s32 func_8010AD10_ovl3(s32);
#endif
void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_8011CA60_ovl3(Gfx **, Range *, Range *, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011CD58_ovl3 and func_8011CE80_ovl3 */
s32 func_8011CD58_ovl3(Tex *, Range *, s32);
void func_8011CE80_ovl3(Gfx **, Tex *, Range *, Range *, s32, s32);
#endif
void func_80122D88_ovl3(Gfx **, s32, Range *, Range *);

/* func_8012AFB0_ovl3 - name: drawRosterPart(gfx, part)
 *
 * Draws a team's roster (inferred): with bit 0x80, its header (picture 0x4593, a bar for the part's +0x62 >> 8 and
 * one cell for each of +0x4C), its character (0xF14F + n, and 0xF18C or 0xF18D by func_8010AD10_ovl3) or "Rest", and
 * the count; else two passes over up to five columns of cells, the second with the names func_8010ACD4_ovl3 gives.
 *
 * Terms:
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 */
void func_8012AFB0_ovl3(Gfx **arg0, Part *arg1) {
    Range x;
    Range y;
    Gfx *g;
    Tex *tex;
    Pos *p;
    s32 n;
    s32 i;
    s32 j;
    s32 k;

    g = *arg0;
    n = arg1->unk60 & 0xF;
    p = arg1->unk68->unk4;
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    if (arg1->unk60 & 0x80) {
        func_8011BD60_ovl3(g++, arg1->unk57, arg1->unk56);
        x.min = p[0].x;
        y.min = p[0].y;
        x.max = p[4].x;
        y.max = p[4].y;
        func_800DAC40_ovl1(arg1->unk54, &x, &y);
        func_80122D88_ovl3(&g, 0x4593, &x, &y);
        func_800E06D8_ovl1(&g, D_80147F60[n]);
        y.min = p[3].y;
        y.max = p[4].y;
        x.min = p[2].x;
        x.max = x.min + (arg1->unk62 >> 8) * 6;
        func_8011BD60_ovl3(g++, 0x80, arg1->unk56 / 2);
        func_8011CA60_ovl3(&g, &x, &y, 0, 0, 0x40, 0x40);
        func_8011BD60_ovl3(g++, 0, arg1->unk56);
        for (i = 0; i < arg1->unk4C; i++) {
            x.min = p[0].x + i * 6;
            x.max = p[8].x + i * 6;
            func_8011CA60_ovl3(&g, &x, &y, 0, 0, 0x40, 0x40);
        }
        func_8000A3B8(&g);
        y.min = p[0].y;
        y.max = p[1].y;
        if (n != 0) {
            func_800DD670_ovl1(&g, n + 0xF14F, 0x30);
            x.min = p[0].x;
            x.max = p[1].x;
            func_8011CA60_ovl3(&g, &x, &y, 0, 0, 0x20, 14);
            if (func_8010AD10_ovl3(n - 1) != 0) {
                func_800DD670_ovl1(&g, 0xF18C, 0x30);
            } else {
                func_800DD670_ovl1(&g, 0xF18D, 0x30);
            }
        } else {
#ifdef TARGET_PC
            /* PC: the text's address is a pointer, which the key holds whole (port_decls.h, MenuKey). */
            func_800E0E04_ovl1(&g, menu_key_text("Rest"), 0x30);
#else
            func_800E0E04_ovl1(&g, "Rest", 0x30);
#endif
        }
        x.min = p[1].x;
        x.max = p[5].x;
        func_8011CA60_ovl3(&g, &x, &y, 0, 0, 0x50, 14);
        func_800E1024_ovl1(&g, arg1->unk4C, 0x30);
        x.min = p[5].x;
        x.max = p[3].x;
        func_8011CA60_ovl3(&g, &x, &y, 0, 0, 0x20, 14);
    } else {
        func_8011BD60_ovl3(g++, 0, arg1->unk56);
        for (j = 0; j < 2; j++) {
            y.min = p[6].y;
            y.max = p[7].y;
            x.min = p[0].x;
            x.max = p[6].x;
            if (j != 0) {
                func_8000A3B8(&g);
                func_800DD670_ovl1(&g, n + 0xF14F, 0x30);
                func_8011CA60_ovl3(&g, &x, &y, 0, 0, 0x18, 14);
            } else {
                func_800E06D8_ovl1(&g, D_80147F60[n]);
                func_8011CA60_ovl3(&g, &x, &y, 0, 0, 0x40, 0x40);
            }
            k = arg1->unk62 & 0xFF;
            for (i = 0; i < arg1->unk4C; i++, k++) {
                x.min = p[6].x + (i % 5) * 48;
                y.min = p[6].y + (i / 5) * 12;
                x.max = p[7].x + (i % 5) * 48;
                y.max = p[7].y + (i / 5) * 12;
                if (j == 0) {
                    func_8011CA60_ovl3(&g, &x, &y, 0, 0, 0x40, 0x40);
                } else {
#ifdef TARGET_PC
                    /* PC: the name's address as a key, as above. */
                    tex = func_800DF3BC_ovl1(menu_key_text(func_8010ACD4_ovl3(k)), 0x30);
#else
                    tex = func_800DF3BC_ovl1(func_8010ACD4_ovl3(k), 0x30);
#endif
                    if (tex != NULL) {
                        func_8011CE80_ovl3(&g, tex, &x, &y, 0, func_8011CD58_ovl3(tex, &x, 0x50));
                    }
                }
            }
        }
    }
    *arg0 = g;
}
