#include "common.h"

typedef struct Gfx Gfx;

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[0xA];
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
    u8 pad11A[0x276];
    u8 unk390[0x10];
} Game;

typedef struct {
    u8 pad0[0x42];
    u8 unk42[16][0x18];
} Match;

typedef struct {
    s8 x;
    s8 y;
    u16 flags;
} Spot;

extern Game D_800A9478;
extern Match D_800A8788;
extern Spot D_80148CF8[];
extern Spot D_80148D04[];
extern Spot D_80148D14[];
extern Spot D_80148D24[];
extern Spot D_80148D38[];
extern Spot D_80148D4C[];
extern Spot D_80148D58[];
extern Spot D_80148D6C[];
extern Spot D_80148D84[];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3, func_8010AE4C_ovl3, func_8010AE88_ovl3, func_8011298C_ovl3 and func_800DD740_ovl1 */
s32 func_801091F0_ovl3(void);
u8 *func_8010AE4C_ovl3(s32);
s32 func_8010AE88_ovl3(s32);
u8 *func_8011298C_ovl3(s32, s32);
u8 *func_800DD740_ovl1(s32);
#endif
void func_801158A8_ovl3(Gfx **, u8 *, s32, s32, s32, s32);

/* func_80115E0C_ovl3 - name: drawSideNames(gfx, x, y)
 *
 * Draws the names of the match's sides around (x, y): in game mode 0xF the two entrants' names and under them the
 * wrestlers' or teams' names (func_8010AE4C_ovl3, or func_8011298C_ovl3 of two func_8010AE88_ovl3 names); otherwise up
 * to five names placed by one of nine tables of spots chosen by the rule flags (D_80148CF8 to D_80148D84).
 *
 * Terms:
 *   game mode   func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   rule flags  the s32 at D_800A9478 + 0x104; bit 1 (2) is read as two slots a side, a team match (inferred).
 */
void func_80115E0C_ovl3(Gfx **arg0, s32 x, s32 y) {
    Gfx *g = *arg0;
    Spot *p;
    u8 *name;
    u8 *name2;
    s32 flags;
    s32 i;
    s32 n;

    if (func_801091F0_ovl3() == 0xF) {
        p = D_80148D4C;
        if (D_800A9478.unk112 == 2) {
            name = D_800A8788.unk42[D_800A9478.unk116];
            name2 = D_800A8788.unk42[D_800A9478.unk118];
        } else {
            name = D_800A8788.unk42[D_800A9478.unk390[D_800A9478.unk116]];
            name2 = D_800A8788.unk42[D_800A9478.unk390[D_800A9478.unk118]];
        }
        func_801158A8_ovl3(&g, name, x + p[0].x, y + p[0].y, 0x96, 0x11);
        func_801158A8_ovl3(&g, name2, x + p[1].x, y + p[1].y, 0x96, 0x21);
        if (D_800A9478.unk104 & 1) {
            name = func_8010AE4C_ovl3(0);
            name2 = func_8010AE4C_ovl3(1);
        } else {
            name = func_8011298C_ovl3(func_8010AE88_ovl3(0), func_8010AE88_ovl3(1));
            name2 = func_8011298C_ovl3(func_8010AE88_ovl3(2), func_8010AE88_ovl3(3));
        }
        func_801158A8_ovl3(&g, name, x + p[0].x, y + p[0].y + p[0].flags, 0xAC, 0x10);
        func_801158A8_ovl3(&g, name2, x + p[1].x, y + p[1].y + p[1].flags, 0xAC, 0x20);
    } else {
        flags = D_800A9478.unk104;
        if (flags & 0x80) {
            if (flags & 1) {
                p = D_80148D58;
            } else if (flags & 8) {
                p = D_80148D84;
            } else {
                p = D_80148D6C;
            }
        } else if (flags & 0x11) {
            p = D_80148CF8;
        } else if (flags & 2) {
            p = D_80148D24;
        } else if (flags & 4) {
            p = D_80148D04;
        } else if (flags & 8) {
            p = D_80148D14;
        } else {
            p = D_80148D38;
        }
        for (i = 0; i < 5; i++, p++) {
            if (p->flags == 0) {
                break;
            }
            if ((flags & 0x80) && i == 0) {
                func_801158A8_ovl3(&g, func_800DD740_ovl1(0xF0EF), x + p->x, y + p->y, 0x96, p->flags);
            } else {
                if (flags & 0x80) {
                    n = i - 1;
                } else {
                    n = i;
                }
                func_801158A8_ovl3(&g, func_8010AE4C_ovl3(n), x + p->x, y + p->y, 0x96, p->flags);
            }
        }
    }
    *arg0 = g;
}
