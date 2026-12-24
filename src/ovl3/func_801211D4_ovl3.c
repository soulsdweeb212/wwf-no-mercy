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

typedef struct {
    u8 pad0[0xDA];
    struct {
        s16 unk0;
        u8 pad2[0x20];
    } unkDA[1];
} Save;

#ifdef TARGET_PC
/* PC: the 15 teams of 0x22 bytes at +0xD8 of D_800BD4D0 are D_800BD5A8, a variable of its own (as func_800E430C_ovl1
 * names it); the N64 reads the s16 at +2 of team k as D_800BD4D0.unkDA[k]. */
typedef struct {
    u8 pad0[2];
    s16 unk2; /* N64 +0x2 */
    u8 pad4[0x1E];
} Team;
extern Team D_800BD5A8[];
/* PC: the cursor is a Gfx * (pc_rules 3.12), which these two take by its address, as their definitions do. */
void func_8012C85C_ovl3(Gfx **, Obj *, s32, s32);
void func_8011E2B4_ovl3(Gfx **, s32, s32, s32, Range *, Range *);
#else
extern Save D_800BD4D0;
void func_8012C85C_ovl3(s32 *, Obj *, s32, s32);
void func_8011E2B4_ovl3(s32 *, s32, s32, s32, Range *, Range *);
#endif

/* func_801211D4_ovl3 - name: drawEntryList(gfx, part)
 *
 * Draws up to four entries from +0x61 on (func_8012C85C_ovl3, those whose word in D_800BD4D0's rows at +0xDA is not
 * 0) and, for five or more (+0x62), a scroll bar.
 */
#ifdef TARGET_PC
/* PC: the cursor is a Gfx * (pc_rules 3.12), an s32 on the N64 (the functions it calls write a whole pointer through &g). */
void func_801211D4_ovl3(Gfx **arg0, Obj *arg1) {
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
    for (i = 0; i < 4; i++) {
        if (D_800BD5A8[n + i].unk2 != 0) {
            func_8012C85C_ovl3(&g, arg1, n + i, 0x81);
        }
    }
    if (arg1->unk62 >= 5) {
        x.min = arg1->unk68->unk4[12].x;
        x.max = arg1->unk68->unk4[13].x;
        y.min = arg1->unk68->unk4[12].y - 0x26;
        y.max = y.min + 0x98;
        func_8011E2B4_ovl3(&g, n, 4, arg1->unk62, &x, &y);
    }
    *arg0 = g;
}
#else
void func_801211D4_ovl3(s32 *arg0, Obj *arg1) {
    Range x;
    Range y;
    s32 g;
    s32 i;
    s32 n;

    g = *arg0;
    n = arg1->unk61;
    for (i = 0; i < 4; i++) {
        if (D_800BD4D0.unkDA[n + i].unk0 != 0) {
            func_8012C85C_ovl3(&g, arg1, n + i, 0x81);
        }
    }
    if (arg1->unk62 >= 5) {
        x.min = arg1->unk68->unk4[12].x;
        x.max = arg1->unk68->unk4[13].x;
        y.min = arg1->unk68->unk4[12].y - 0x26;
        y.max = y.min + 0x98;
        func_8011E2B4_ovl3(&g, n, 4, arg1->unk62, &x, &y);
    }
    *arg0 = g;
}
#endif
