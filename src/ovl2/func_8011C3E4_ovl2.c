#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011C274_ovl2, and these two are rows 4 and 10 of D_801318A0 */
void func_8011C274_ovl2(s32 *, s32, s32 *);
extern s32 D_801318E0[];
extern s32 D_80131940[];
#else
#define D_801318E0 (&D_801318A0[4])
#define D_80131940 (&D_801318A0[10])
#endif

/* func_8011C3E4_ovl2 - name: drawTwoPartModel(gfx, frame)
 *
 * Draws the model D_801318E0 (row 4 of D_801318A0) for frames below 0x13, and from 0x13 on the model D_80131940 (row
 * 10) at frame - 0x13 (drawModel, func_8011C274_ovl2).
 */
#ifdef TARGET_PC
/* PC: the display-list cursor is a Gfx * (the N64 keeps it in an s32), and the two shapes are rows of D_801318A0
 * (port_decls.h's SceneModelShape). */
void func_8011C3E4_ovl2(Gfx **gfx, s32 frame) {
    Gfx *g = *gfx;

    if (frame >= 0x13) {
        func_8011C274_ovl2(&g, frame - 0x13, D_80131940);
    } else {
        func_8011C274_ovl2(&g, frame, D_801318E0);
    }
    *gfx = g;
}
#else
void func_8011C3E4_ovl2(s32 *arg0, s32 arg1) {
    s32 g = *arg0;

    if (arg1 >= 0x13) {
        func_8011C274_ovl2(&g, arg1 - 0x13, D_80131940);
    } else {
        func_8011C274_ovl2(&g, arg1, D_801318E0);
    }
    *arg0 = g;
}
#endif
