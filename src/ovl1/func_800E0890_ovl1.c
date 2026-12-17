#include "common.h"

typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
    u8 unk8;
} Tex;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DFD84_ovl1 and func_800E0680_ovl1 */
void func_800DFD84_ovl1(s32 *, s32, u16, u16, s32, s32, s32, s32, s32, s32);
Tex *func_800E0680_ovl1(s32, s32 *, s32 *);
#endif

/* func_800E0890_ovl1 - name: loadPictureWrapped(gfx, key, cms, cmt, masks, maskt)
 *
 * As func_800E06D8_ovl1, with the texture's wrap modes and masks (func_800DFD84_ovl1).
 *
 * Terms:
 *   cms, cmt      how the texture repeats across and down (the N64's clamp, mirror and wrap modes).
 *   masks, maskt  how many bits of the texel coordinates repeat (the texture is 1 << mask texels wide or high).
 */
#ifdef TARGET_PC
/* PC: the display list's cursor is a Gfx pointer (an s32 on the N64), the texels and the palette are pointers, and
 * the picture's header is a MenuPicture (port_decls.h). The last four are the texture's wrap modes and masks, which
 * func_800DFD84_ovl1 puts into its SETTILE commands. */
MenuPicture *func_800E0890_ovl1(Gfx **gfx, MenuKey key, s32 cms, s32 cmt, s32 masks, s32 maskt) {
    u8 *texels;
    u16 *palette;
    Gfx *g;
    MenuPicture *picture;

    g = *gfx;
    picture = func_800E0680_ovl1(key, &texels, &palette);
    if (picture == NULL) {
        return NULL;
    }
    func_800DFD84_ovl1(&g, picture->bitsPerTexel == 8, picture->width, picture->height, texels, palette, cms, cmt,
                       masks, maskt);
    *gfx = g;
    return picture;
}
#else
Tex *func_800E0890_ovl1(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 x;
    s32 y;
    s32 g;
    Tex *t;

    g = *arg0;
    t = func_800E0680_ovl1(arg1, &x, &y);
    if (t == NULL) {
        return NULL;
    }
    func_800DFD84_ovl1(&g, t->unk8 == 8, t->unk4, t->unk6, x, y, arg2, arg3, arg4, arg5);
    *arg0 = g;
    return t;
}
#endif
