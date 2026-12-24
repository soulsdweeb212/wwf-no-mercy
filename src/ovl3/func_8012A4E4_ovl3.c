#include "common.h"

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
    u8 pad56[0x12];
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

#ifdef TARGET_PC
/* PC: port_decls.h declares func_800DF3BC_ovl1, func_8011CD58_ovl3 and func_8011CE80_ovl3, which take the x and y
 * spans as MenuRanges (port_decls.h). The N64 keeps each in an array of four s32, of which it uses the first two (the
 * minimum and the maximum), so the PC code names them min and max. */
void func_800DAC40_ovl1(s32, MenuRange *, MenuRange *);

/* PC: the cursor is a Gfx pointer, and the two texts are keys (port_decls.h, MenuKey); s32s on the N64. */
void func_8012A4E4_ovl3(Gfx **gfx, Part *part, s32 offsetY, MenuKey label, MenuKey value, s32 width, s32 flags) {
    MenuRange x;
    MenuRange y;
    Gfx *g;
    Tex *t;
    Pos *p;

    g = *gfx;
    p = part->unk68->unk4;
    t = func_800DF3BC_ovl1(label, flags & 0xFFFE);
    if (t != NULL) {
        x.min = p[0].x;
        y.min = p[0].y + offsetY;
        x.max = p[1].x;
        y.max = p[1].y + offsetY;
        func_8011CE80_ovl3(&g, t, &x, &y, 0, 0x50);
    }
    if (width & 0x100) {
        flags |= 0x8000;
    }
    t = func_800DF3BC_ovl1(value, flags & 0xFFFE);
    if (t != NULL) {
        x.min = p[4].x;
        y.min = p[4].y + offsetY;
        x.max = p[5].x;
        y.max = p[5].y + offsetY;
        if (flags & 1) {
            func_800DAC40_ovl1(part->unk54, &x, &y);
        }
        func_8011CE80_ovl3(&g, t, &x, &y, 0, func_8011CD58_ovl3(t, &x, width & 0xFF));
    }
    *gfx = g;
}
#else
Tex *func_800DF3BC_ovl1(s32, s32);
void func_800DAC40_ovl1(s32, s32 *, s32 *);
s32 func_8011CD58_ovl3(Tex *, s32 *, s32);
void func_8011CE80_ovl3(s32 *, Tex *, s32 *, s32 *, s32, s32);

/* func_8012A4E4_ovl3 - name: drawLabelValue(gfx, part, offsetY, label, value, width, flags)
 *
 * Draws a label between the box's first two points and a value between its fifth and sixth, offsetY lower; the value
 * fitted to width & 0xFF, its back moved by the part's frame when bit 0 of flags is set.
 *
 * Terms:
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 */
void func_8012A4E4_ovl3(s32 *arg0, Part *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 x[4];
    s32 y[4];
    s32 g;
    Tex *t;
    Pos *p;

    g = *arg0;
    p = arg1->unk68->unk4;
    t = func_800DF3BC_ovl1(arg3, arg6 & 0xFFFE);
    if (t != NULL) {
        x[0] = p[0].x;
        y[0] = p[0].y + arg2;
        x[1] = p[1].x;
        y[1] = p[1].y + arg2;
        func_8011CE80_ovl3(&g, t, x, y, 0, 0x50);
    }
    if (arg5 & 0x100) {
        arg6 |= 0x8000;
    }
    t = func_800DF3BC_ovl1(arg4, arg6 & 0xFFFE);
    if (t != NULL) {
        x[0] = p[4].x;
        y[0] = p[4].y + arg2;
        x[1] = p[5].x;
        y[1] = p[5].y + arg2;
        if (arg6 & 1) {
            func_800DAC40_ovl1(arg1->unk54, x, y);
        }
        func_8011CE80_ovl3(&g, t, x, y, 0, func_8011CD58_ovl3(t, x, arg5 & 0xFF));
    }
    *arg0 = g;
}
#endif
