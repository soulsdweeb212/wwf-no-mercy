#include "common.h"

typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
    u8 unk8;
} Tex;

#ifdef TARGET_PC
/* PC: port_decls.h declares func_800E06D8_ovl1. func_8011CA60_ovl3 takes the cursor as a Gfx pointer, as its
 * definition does. */
void func_8011CA60_ovl3(Gfx **gfx, s32 *x, s32 *y, s32 s0, s32 t0, s32 s1, s32 t1);
#else
Tex *func_800E06D8_ovl1(s32 *, s32);
void func_8011CA60_ovl3(s32 *, s32 *, s32 *, s32, s32, s32, s32);
#endif

/* func_80122D88_ovl3 - name: drawPictureInRanges(gfx, id, x, y)
 *
 * Loads the picture of resource id (func_800E06D8_ovl1) and draws it whole over the span x by y
 * (func_8011CA60_ovl3); nothing when the picture is missing.
 *
 * Terms:
 *   x, y    ranges, two s32s each (min, max): the left and right, top and bottom edges on the screen.
 */
#ifdef TARGET_PC
/* PC: the cursor is a Gfx pointer (an s32 on the N64), and the picture's header is a MenuPicture (port_decls.h). */
void func_80122D88_ovl3(Gfx **gfx, s32 id, s32 *x, s32 *y) {
    Gfx *g;
    MenuPicture *picture;

    g = *gfx;
    picture = func_800E06D8_ovl1(&g, id);
    if (picture != NULL) {
        func_8011CA60_ovl3(&g, x, y, 0, 0, picture->width, picture->height);
    }
    *gfx = g;
}
#else
void func_80122D88_ovl3(s32 *arg0, s32 arg1, s32 *arg2, s32 *arg3) {
    s32 g;
    Tex *t;

    g = *arg0;
    t = func_800E06D8_ovl1(&g, arg1);
    if (t != NULL) {
        func_8011CA60_ovl3(&g, arg2, arg3, 0, 0, t->unk4, t->unk6);
    }
    *arg0 = g;
}
#endif
