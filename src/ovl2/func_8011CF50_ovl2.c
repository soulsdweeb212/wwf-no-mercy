#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    u8 *unk0;
    u8 pad4[0xE8];
    s16 unkEC;
    s16 unkEE;
    u8 unkF0;
    u8 unkF1;
    u8 unkF2;
    u8 unkF3;
} Spr;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

void func_8011C440_ovl2(Gfx **, Spr *);
void func_8011CB80_ovl2(Gfx **, Spr *, s32);
void func_8011CDE4_ovl2(Spr *);
extern u8 D_800F3DA0[];
extern u8 D_80131360[];

/* func_8011CF50_ovl2 - name: buildModelList(gfx, model)
 *
 * Builds a scene model's display list: the common set-up list D_800F3DA0, then the model (func_8011C440_ovl2 for
 * kinds 3 and up while its frame counter runs, else its colour (func_8011CDE4_ovl2) and func_8011CB80_ovl2), then the
 * list D_80131360 and the end.
 */
void func_8011CF50_ovl2(Gfx **arg0, Spr *arg1) {
    Gfx *g = *arg0;

    GW(g++, 0xDE000000, D_800F3DA0);
    if (*arg1->unk0 >= 3) {
        if (arg1->unkEC >= 0) {
            func_8011C440_ovl2(&g, arg1);
        }
    } else {
        func_8011CDE4_ovl2(arg1);
        GW(g++, 0xFB000000, (arg1->unkF0 << 24) | (arg1->unkF1 << 16) | (arg1->unkF2 << 8) | arg1->unkF3);
        func_8011CB80_ovl2(&g, arg1, 0);
    }
    GW(g++, 0xDE000000, D_80131360);
    GW(g++, 0xDF000000, 0);
    *arg0 = g;
}
