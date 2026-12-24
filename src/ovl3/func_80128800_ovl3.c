#include "common.h"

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
    u8 pad0[0x68];
    Sub *unk68;
} Obj;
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
/* PC: port_decls.h declares func_800DF4D0_ovl1 and func_8011CE80_ovl3. The cursor is a Gfx pointer (an s32 on the
 * N64). */
void func_80128800_ovl3(Gfx **gfx, Obj *part, s32 number, s32 offsetY) {
    Range x;
    Range y;
    Gfx *g;
    Tex *t;

    g = *gfx;
    y.min = part->unk68->unk4[4].y + offsetY;
    y.max = part->unk68->unk4[3].y + offsetY;
    t = func_800DF4D0_ovl1(number, 0x30);
    if (t != NULL) {
        x.min = part->unk68->unk4[4].x;
        x.max = part->unk68->unk4[3].x;
        func_8011CE80_ovl3(&g, t, &x, &y, 0, 0x30);
    }
    *gfx = g;
}
#else
Tex *func_800DF4D0_ovl1(s32, s32);
void func_8011CE80_ovl3(s32 *, Tex *, Range *, Range *, s32, s32);

/* func_80128800_ovl3 - name: drawItemNumber(gfx, part, number, offsetY)
 *
 * Draws number as digits (func_800DF4D0_ovl1) between the box's fifth and fourth points, offsetY lower.
 */
void func_80128800_ovl3(s32 *arg0, Obj *arg1, s32 arg2, s32 arg3) {
    Range x;
    Range y;
    s32 g;
    Tex *t;

    g = *arg0;
    y.min = arg1->unk68->unk4[4].y + arg3;
    y.max = arg1->unk68->unk4[3].y + arg3;
    t = func_800DF4D0_ovl1(arg2, 0x30);
    if (t != NULL) {
        x.min = arg1->unk68->unk4[4].x;
        x.max = arg1->unk68->unk4[3].x;
        func_8011CE80_ovl3(&g, t, &x, &y, 0, 0x30);
    }
    *arg0 = g;
}
#endif
