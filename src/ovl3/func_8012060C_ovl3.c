#include "common.h"

#ifdef TARGET_PC
/* PC: port_decls.h's MenuRange, the type of func_8011CE80_ovl3's x and y there. */
typedef MenuRange Range;
#else
typedef struct {
    s32 min;
    s32 max;
} Range;
#endif

typedef struct {
    s16 x, y, z;
    u16 flag;
} Pos;

typedef struct {
    u16 unk0;
    u8 unk2[4];
    u16 unk6;
} Team;

#ifdef TARGET_PC
/* PC: a text's entry is port_decls.h's TextSlot, which func_8011CE80_ovl3 takes there. */
typedef TextSlot Tex;
#else
typedef struct Tex Tex;
#endif

u8 *func_80112F1C_ovl3(s32);
u8 *func_800DDAE4_ovl1(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares these three */
Tex *func_800DF3BC_ovl1(u8 *, s32);
Tex *func_800DF4D0_ovl1(s32, s32);
void func_8011CE80_ovl3(s32 *, Tex *, Range *, Range *, s32, s32);
#endif

/* func_8012060C_ovl3 - name: drawTeamTexts(gfx, points, y, team, number)
 *
 * Draws three texts of a team's line (inferred) at the height y: func_80112F1C_ovl3's text for number, the team's
 * name (func_800DDAE4_ovl1 of +0x0), and its count +0x6 as digits (func_800DF4D0_ovl1) when not 0.
 */
#ifdef TARGET_PC
/* PC: the cursor is a Gfx * (pc_rules 3.12), an s32 on the N64; the two names go to func_800DF3BC_ovl1 as texts' keys
 * (port_decls.h, MenuKey). */
void func_8012060C_ovl3(Gfx **arg0, Pos *arg1, Range *arg2, Team *arg3, s32 arg4) {
    Range x;
    Gfx *g;
    Tex *tex;

    g = *arg0;
    tex = func_800DF3BC_ovl1(menu_key_text(func_80112F1C_ovl3(arg4)), 0x30);
    if (tex != NULL) {
        x.min = arg1[0].x;
        x.max = arg1[10].x;
        func_8011CE80_ovl3(&g, tex, &x, arg2, 0, 0x20);
    }
    tex = func_800DF3BC_ovl1(menu_key_text(func_800DDAE4_ovl1(arg3->unk0, 0)), 0x30);
    if (tex != NULL) {
        x.min = arg1[6].x;
        x.max = arg1[7].x;
        func_8011CE80_ovl3(&g, tex, &x, arg2, 0, 0x40);
    }
    if (arg3->unk6 != 0) {
        tex = func_800DF4D0_ovl1(arg3->unk6, 0x8B0);
        if (tex != NULL) {
            x.min = arg1[8].x;
            x.max = arg1[9].x;
            func_8011CE80_ovl3(&g, tex, &x, arg2, 0, 0x20);
        }
    }
    *arg0 = g;
}
#else
void func_8012060C_ovl3(s32 *arg0, Pos *arg1, Range *arg2, Team *arg3, s32 arg4) {
    Range x;
    s32 g;
    Tex *tex;

    g = *arg0;
    tex = func_800DF3BC_ovl1(func_80112F1C_ovl3(arg4), 0x30);
    if (tex != NULL) {
        x.min = arg1[0].x;
        x.max = arg1[10].x;
        func_8011CE80_ovl3(&g, tex, &x, arg2, 0, 0x20);
    }
    tex = func_800DF3BC_ovl1(func_800DDAE4_ovl1(arg3->unk0, 0), 0x30);
    if (tex != NULL) {
        x.min = arg1[6].x;
        x.max = arg1[7].x;
        func_8011CE80_ovl3(&g, tex, &x, arg2, 0, 0x40);
    }
    if (arg3->unk6 != 0) {
        tex = func_800DF4D0_ovl1(arg3->unk6, 0x8B0);
        if (tex != NULL) {
            x.min = arg1[8].x;
            x.max = arg1[9].x;
            func_8011CE80_ovl3(&g, tex, &x, arg2, 0, 0x20);
        }
    }
    *arg0 = g;
}
#endif
