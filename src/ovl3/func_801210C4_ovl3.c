#include "common.h"

#ifdef TARGET_PC
/* PC: x and y are MenuRanges, as the functions declared in port_decls.h take them; the box's points are MenuPoints;
 * an entry's +0x68 is a row of D_8014BA98, MenuEntryStyle (its box's points at +0x4); the entries are port_decls.h's
 * MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuRange Range;
typedef MenuPoint Pos;
typedef MenuEntryStyle Sub;
typedef MenuEntry Obj;
#else
typedef struct {
    s32 min;
    s32 max;
} Range;

typedef struct {
    s16 x, y, z;
    u16 flag;
} Pos;

typedef struct {
    s32 unk0;
    Pos *unk4;
} Sub;

typedef struct {
    u8 pad0[0x61];
    u8 unk61;
    u16 unk62;
    u8 pad64[4];
    Sub *unk68;
} Obj;
#endif

extern u8 *D_800F6130;
#ifdef TARGET_PC
/* PC: the cursor is a Gfx * (pc_rules 3.12), which these two take by its address, as their definitions do. */
void func_80120D98_ovl3(Gfx **, Obj *, s32, s32, s32);
void func_8011E2B4_ovl3(Gfx **, s32, s32, s32, Range *, Range *);
#else
void func_80120D98_ovl3(s32 *, Obj *, s32, s32, s32);
void func_8011E2B4_ovl3(s32 *, s32, s32, s32, Range *, Range *);
#endif

/* func_801210C4_ovl3 - name: drawTitleList(gfx, part)
 *
 * Draws eight titles from D_800F6130[+0x61] on, 16 pixels apart (func_80120D98_ovl3, wide), and a scroll bar for
 * them (func_8011E2B4_ovl3, total +0x62).
 */
#ifdef TARGET_PC
/* PC: the cursor is a Gfx * (pc_rules 3.12), an s32 on the N64 (the functions it calls write a whole pointer through &g). */
void func_801210C4_ovl3(Gfx **arg0, Obj *arg1) {
    Range x;
    Range y;
    Gfx *g;
    s32 i;
    s32 n;

    g = *arg0;
#ifdef TARGET_PC
    /* PC: the N64 reads the byte +0x61, the low byte of the u16 at +0x60 */
    n = arg1->unk60 & 0xFF;
#else
    n = arg1->unk61;
#endif
    for (i = 0; i < 8; i++) {
        func_80120D98_ovl3(&g, arg1, D_800F6130[n + i], i * 16 - 16, 1);
    }
    x.min = arg1->unk68->unk4[9].x;
    x.max = arg1->unk68->unk4[10].x;
    y.min = arg1->unk68->unk4[9].y - 0x10;
    y.max = arg1->unk68->unk4[10].y + 0x60;
    func_8011E2B4_ovl3(&g, n, 8, arg1->unk62, &x, &y);
    *arg0 = g;
}
#else
void func_801210C4_ovl3(s32 *arg0, Obj *arg1) {
    Range x;
    Range y;
    s32 g;
    s32 i;
    s32 n;

    g = *arg0;
    n = arg1->unk61;
    for (i = 0; i < 8; i++) {
        func_80120D98_ovl3(&g, arg1, D_800F6130[n + i], i * 16 - 16, 1);
    }
    x.min = arg1->unk68->unk4[9].x;
    x.max = arg1->unk68->unk4[10].x;
    y.min = arg1->unk68->unk4[9].y - 0x10;
    y.max = arg1->unk68->unk4[10].y + 0x60;
    func_8011E2B4_ovl3(&g, n, 8, arg1->unk62, &x, &y);
    *arg0 = g;
}
#endif
