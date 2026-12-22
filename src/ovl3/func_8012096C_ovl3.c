#include "common.h"

#ifdef TARGET_PC
/* PC: port_decls.h's MenuRange (two s32s), the type of func_8011CA60_ovl3's x and y below. */
typedef MenuRange Range;
#else
typedef struct {
    s32 min;
    s32 max;
} Range;
#endif

extern u16 D_800F612C[][2];
#ifdef TARGET_PC
/* PC: the cursor is a Gfx * (pc_rules 3.12), which func_8011CA60_ovl3 takes by its address, as its definition does.
 * port_decls.h declares func_800E0890_ovl1. */
void func_8011CA60_ovl3(Gfx **, Range *, Range *, s32, s32, s32, s32);
#else
s32 func_800E0890_ovl1(s32 *, s32, s32, s32, s32, s32);
void func_8011CA60_ovl3(s32 *, Range *, Range *, s32, s32, s32, s32);
#endif

#ifdef TARGET_PC
/* PC: the cursor is a Gfx * (pc_rules 3.12), an s32 on the N64; func_800E0890_ovl1 returns the picture's MenuPicture,
 * an address. */
void func_8012096C_ovl3(Gfx **arg0, s32 arg1, Range *arg2, Range *arg3) {
    Range x;
    Gfx *g;
    s32 n;
    s32 w;
    s32 i;

    g = *arg0;
    switch (arg1) {
    case 0x15:
        arg1 = 0;
        n = 3;
        w = 0x18;
        break;
    case 0x16:
        arg1 = 0;
        n = 2;
        w = 0x20;
        break;
    default:
        n = 1;
        w = 0x40;
        break;
    }
    for (i = 0; i < n; i++) {
        if (func_800E0890_ovl1(&g, D_800F612C[arg1 + i][0], 1, 0, 6, 0) != 0) {
            x.min = arg2->min + (arg2->max - arg2->min) * i / n;
            x.max = arg2->min + (arg2->max - arg2->min) * (i + 1) / n;
            func_8011CA60_ovl3(&g, &x, arg3, 0x40 - w, 0, w + 0x3F, 0x1F);
        }
    }
    *arg0 = g;
}
#else
void func_8012096C_ovl3(s32 *arg0, s32 arg1, Range *arg2, Range *arg3) {
    Range x;
    s32 g;
    s32 n;
    s32 w;
    s32 i;

    g = *arg0;
    switch (arg1) {
    case 0x15:
        arg1 = 0;
        n = 3;
        w = 0x18;
        break;
    case 0x16:
        arg1 = 0;
        n = 2;
        w = 0x20;
        break;
    default:
        n = 1;
        w = 0x40;
        break;
    }
    for (i = 0; i < n; i++) {
        if (func_800E0890_ovl1(&g, D_800F612C[arg1 + i][0], 1, 0, 6, 0) != 0) {
            x.min = arg2->min + (arg2->max - arg2->min) * i / n;
            x.max = arg2->min + (arg2->max - arg2->min) * (i + 1) / n;
            func_8011CA60_ovl3(&g, &x, arg3, 0x40 - w, 0, w + 0x3F, 0x1F);
        }
    }
    *arg0 = g;
}
#endif
