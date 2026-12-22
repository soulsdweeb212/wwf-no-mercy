#include "common.h"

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

extern u8 *D_800F6130;
#ifdef TARGET_PC
/* PC: the cursor is a Gfx * (pc_rules 3.12), which these two take by its address, as their definitions do. */
void func_80120D98_ovl3(Gfx **, Obj *, s32, s32, s32);
void func_8011E2B4_ovl3(Gfx **, s32, s32, s32, Range *, Range *);
#else
void func_80120D98_ovl3(s32 *, Obj *, s32, s32, s32);
void func_8011E2B4_ovl3(s32 *, s32, s32, s32, Range *, Range *);
#endif

#ifdef TARGET_PC
/* PC: the cursor is a Gfx * (pc_rules 3.12), an s32 on the N64 (the functions it calls write a whole pointer through &g). */
void func_801210C4_ovl3(Gfx **arg0, Obj *arg1) {
    Range x;
    Range y;
    Gfx *g;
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
