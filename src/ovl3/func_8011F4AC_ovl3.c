#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: port_decls.h's MenuRange, the type of func_8011CE80_ovl3's x and y there. */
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
typedef MenuEntry Obj;
#else
typedef struct {
    s16 x, y, z;
    u16 flag;
} Pos;

typedef struct {
    s32 unk0;
    Pos *unk4;
} Sub;

typedef struct {
    u8 pad0[0x56];
    u8 unk56;
    u8 pad57[0x11];
    Sub *unk68;
} Obj;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h defines Stable, the rows of D_800A9990 */
typedef struct {
    s16 unk0;
    char name[0x36];
} Stable;
#endif

#ifdef TARGET_PC
/* PC: a text's entry is port_decls.h's TextSlot, which func_8011CD58_ovl3 and func_8011CE80_ovl3 take there. */
typedef TextSlot Tex;
#else
typedef struct Tex Tex;
#endif

#ifdef TARGET_PC
/* PC: D_800A99B4 is +0x24 of the first of the twelve rows of D_800A9990 (port_decls.h's Stable, 0x38 bytes a row), the
 * one variable there: D_800A99B4[k].name is row k's name. */
extern Stable D_800A9990[12];
/* port_decls.h declares func_801091F0_ovl3 (an s8). */
#else
extern Stable D_800A99B4[];
s32 func_801091F0_ovl3(void);
#endif
void func_8000A3B8(Gfx **);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD6C4_ovl1 and func_800DF3BC_ovl1 */
Tex *func_800DD6C4_ovl1(s32, s32);
Tex *func_800DF3BC_ovl1(char *, s32);
#endif
void func_8011BD60_ovl3(Gfx *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011CD58_ovl3 and func_8011CE80_ovl3 */
s32 func_8011CD58_ovl3(Tex *, Range *, s32);
void func_8011CE80_ovl3(Gfx **, Tex *, Range *, Range *, s32, s32);
#endif

/* func_8011F4AC_ovl3 - name: drawStableName(gfx, part, unused, index, dx, dy)
 *
 * Draws a name in the part's third pair of points moved by dx and dy, centred in 0xA0: for game mode 0xC
 * (func_801091F0_ovl3) the character text 0xF1C9 or 0xF1CA by index's bit 0, otherwise the name of row `index` of
 * D_800A99B4.
 *
 * Terms:
 *   game mode  func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   part       one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its
 *              kind (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the
 *              address of a record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 *
 * Worth knowing:
 *   - The third parameter is not read.
 *   - That D_800A99B4's rows are stables or teams is inferred from the file's name for them (Stable).
 */
void func_8011F4AC_ovl3(Gfx **arg0, Obj *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    Range x;
    Range y;
    Gfx *g;
    Pos *pos;
    Tex *tex;

    g = *arg0;
    pos = arg1->unk68->unk4;
    if (func_801091F0_ovl3() == 0xC) {
        if (!(arg3 & 1)) {
            tex = func_800DD6C4_ovl1(0xF1C9, 0x8230);
        } else {
            tex = func_800DD6C4_ovl1(0xF1CA, 0x8230);
        }
    } else {
#ifdef TARGET_PC
        /* PC: the name of row arg3 of D_800A9990 (above) goes to func_800DF3BC_ovl1 as a text's key (port_decls.h,
         * MenuKey). */
        tex = func_800DF3BC_ovl1(menu_key_text(D_800A9990[arg3].name), 0x8230);
#else
        tex = func_800DF3BC_ovl1(D_800A99B4[arg3].name, 0x8230);
#endif
    }
    if (tex != NULL) {
        x.min = pos[4].x + arg4;
        y.min = pos[4].y + arg5;
        x.max = pos[5].x + arg4;
        y.max = pos[5].y + arg5;
        func_8000A3B8(&g);
        func_8011BD60_ovl3(g++, 0, arg1->unk56);
        func_8011CE80_ovl3(&g, tex, &x, &y, 4, func_8011CD58_ovl3(tex, &x, 0xA0));
    }
    *arg0 = g;
}
