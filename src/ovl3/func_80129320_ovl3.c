#include "common.h"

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

extern u16 D_800F670A[][2];

#ifdef TARGET_PC
/* PC: port_decls.h declares func_800DD740_ovl1. func_80129144_ovl3 takes the cursor as a Gfx pointer and the text as
 * a key (port_decls.h, MenuKey), as its definition does. */
void func_80129144_ovl3(Gfx **gfx, Pos *points, s32 last, MenuKey text, s32 width, s32 offsetY, s32 flags);

/* PC: the cursor is a Gfx pointer (an s32 on the N64); the character's text is an address, which the key holds
 * whole. */
void func_80129320_ovl3(Gfx **gfx, Obj *part, s32 index, u8 row, s32 offsetY, s32 flags) {
    Gfx *g;
    Pos *p;
    void *chars;

    g = *gfx;
    p = part->unk68->unk4;
    chars = func_800DD740_ovl1(D_800F670A[row][0] + index);
    func_80129144_ovl3(&g, p + 14, 1, menu_key_text(chars), 0x90, offsetY, flags | 0x8030);
    *gfx = g;
}
#else
s32 func_800DD740_ovl1(s32);
void func_80129144_ovl3(s32 *, Pos *, s32, s32, s32, s32, s32);

/* func_80129320_ovl3 - name: drawMoveName(gfx, part, index, row, offsetY, flags)
 *
 * Draws the move name character D_800F670A[row][0] + index in the box's cell from point 14.
 */
void func_80129320_ovl3(s32 *arg0, Obj *arg1, s32 arg2, u8 arg3, s32 arg4, s32 arg5) {
    s32 g;
    Pos *p;

    g = *arg0;
    p = arg1->unk68->unk4;
    func_80129144_ovl3(&g, p + 14, 1, func_800DD740_ovl1(D_800F670A[arg3][0] + arg2), 0x90, arg4, arg5 | 0x8030);
    *arg0 = g;
}
#endif
