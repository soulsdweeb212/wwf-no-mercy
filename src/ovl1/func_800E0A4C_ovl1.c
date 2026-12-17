#include "common.h"

typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
    u8 unk8;
} Tex;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E0454_ovl1 and func_800E0680_ovl1 */
void func_800E0454_ovl1(s32 *, s32, u16, s32, s32, s32);
Tex *func_800E0680_ovl1(s32, s32 *, s32 *);
#endif

/* func_800E0A4C_ovl1 - name: setPictureImageRows(gfx, rows, key, offset)
 *
 * As func_800E0958_ovl1 through func_800E0454_ovl1, which also takes a height (rows); the texels start offset bytes in.
 */
#ifdef TARGET_PC
/* PC: the display list's cursor is a Gfx pointer (an s32 on the N64), the texels and the palette are pointers, and
 * the picture's header is a MenuPicture (port_decls.h). The N64 adds offset (arg3) to the texels' address: the PC adds
 * it as bytes, as the N64 does. */
MenuPicture *func_800E0A4C_ovl1(Gfx **gfx, s32 rows, MenuKey key, s32 offset) {
    u8 *texels;
    u16 *palette;
    Gfx *g;
    MenuPicture *picture;

    g = *gfx;
    picture = func_800E0680_ovl1(key, &texels, &palette);
    if (picture == NULL) {
        return NULL;
    }
    func_800E0454_ovl1(&g, picture->bitsPerTexel == 8, picture->width, rows, texels + offset, palette);
    *gfx = g;
    return picture;
}
#else
Tex *func_800E0A4C_ovl1(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 x;
    s32 y;
    s32 g;
    Tex *t;

    g = *arg0;
    t = func_800E0680_ovl1(arg2, &x, &y);
    if (t == NULL) {
        return NULL;
    }
    func_800E0454_ovl1(&g, t->unk8 == 8, t->unk4, arg1, x + arg3, y);
    *arg0 = g;
    return t;
}
#endif
