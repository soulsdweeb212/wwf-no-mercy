#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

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
/* PC: Pos is a point of a part's box, port_decls.h's MenuPoint, which the functions declared there take (z and
 * flag here are its s and t). */
typedef MenuPoint Pos;
#else
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
} Pos;
#endif

#ifdef TARGET_PC
/* PC: an entry's +0x68 is a row of D_8014BA98, MenuEntryStyle (its box's points at +0x4); the entries are
 * port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8); a screen is MenuScreen
 * (its entries at +0x14 are a pointer, 8 bytes). */
typedef MenuEntryStyle Sub;
typedef MenuEntry Part;
#else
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
    u8 pad62[6];
    Sub *unk68;
    u8 pad6C[0x1C];
} Part;
#endif

#ifdef TARGET_PC
/* PC: Tex is the header of a picture, port_decls.h's MenuPicture (unk4 is its width, unk6 its height). */
typedef MenuPicture Tex;
#else
typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
    u8 unk8;
} Tex;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifdef TARGET_PC
/* PC: as above. */
typedef MenuScreen Menu;
#else
typedef struct {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0xE];
    Part *unk14;
    u8 pad18[0x120];
} Menu;
#endif

extern u16 D_80148044[];
extern u16 D_80148058[];
#ifdef TARGET_PC
/* PC: D_80158978 is menu screen 5 of D_80158360 (port_decls.h's MenuScreen, 0x138 bytes a screen on the N64), the one
 * variable there; its unk14 holds the screen's entries. */
#define D_80158978 (D_80158360[5])
#else
extern Menu D_80158978;
#endif

void func_800DABC0_ovl1(s32, Range *, Range *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E06D8_ovl1 and func_8011C5D4_ovl3 */
Tex *func_800E06D8_ovl1(Gfx **, s32);
void func_8011C5D4_ovl3(Gfx **, Pos *, Tex *, Range *, Range *, s32, s32);
#endif
void func_80122FBC_ovl3(Gfx **, Part *, Pos *);

/* func_80124698_ovl3 - name: drawIconPart(gfx, part, index)
 *
 * Draws a part's picture: for code 0x650A, six pictures of row n of D_80148058 (n from the selected part of the menu
 * D_80158978), one pair of the box's corners each; otherwise the selection pulse when not highlighted and picture
 * D_80148044[index].
 *
 * Terms:
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 */
void func_80124698_ovl3(Gfx **arg0, Part *arg1, s32 arg2) {
    Range x;
    Range y;
    Gfx *g;
    Pos *p;
    s32 i;
    s32 n;

    g = *arg0;
    p = arg1->unk68->unk4;
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    if (arg1->unk60 == 0x650A) {
        GW(g++, 0xFA000000, arg1->unk56);
        n = D_80158978.unk4;
        n = D_80158978.unk14[n].unk60 & 0xF;
        for (i = 0; i < 6; i++) {
            func_800DABC0_ovl1(arg1->unk54, &x, &y);
            func_8011C5D4_ovl3(&g, p, func_800E06D8_ovl1(&g, D_80148058[n * 6 + i]), &x, &y, 1, 0);
            GW(g++, 0x07000206, 0x604);
            p += 2;
        }
    } else {
        s32 dark;

        if (arg1->unk57 != 0) {
            GW(g++, 0xFA000000, arg1->unk56);
        } else {
            func_80122FBC_ovl3(&g, arg1, p);
            GW(g++, 0xFA000000, arg1->unk56 | 0x6FFF00);
        }
        dark = arg1->unk57 == 0;
        func_800DABC0_ovl1(arg1->unk54, &x, &y);
        func_8011C5D4_ovl3(&g, p, func_800E06D8_ovl1(&g, D_80148044[arg2]), &x, &y, 1, dark);
        GW(g++, 0x07000206, 0x604);
    }
    GW(g++, 0xE7000000, 0);
    *arg0 = g;
}
