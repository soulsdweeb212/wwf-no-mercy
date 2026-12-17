#include "common.h"

typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
    u8 unk8;
} Tex;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF994_ovl1 and func_800E0680_ovl1 */
void func_800DF994_ovl1(s32 *, s32, u16, u16, s32, s32);
Tex *func_800E0680_ovl1(s32, s32 *, s32 *);
#endif

/* func_800E06D8_ovl1 - name: loadPicture(gfx, key)
 *
 * Finds the picture key and writes, at the display list *gfx, the commands that load its palette and texels
 * (func_800DF994_ovl1); moves *gfx past them. Returns the picture's header, or NULL (nothing written) when it is not
 * loaded yet.
 */
#ifdef TARGET_PC
/* PC: the display list's cursor is a Gfx pointer (an s32 on the N64), the texels and the palette are pointers, and
 * the picture's header is a MenuPicture (port_decls.h). */
MenuPicture *func_800E06D8_ovl1(Gfx **gfx, MenuKey key) {
    u8 *texels;
    u16 *palette;
    Gfx *g;
    MenuPicture *picture;

    g = *gfx;
    picture = func_800E0680_ovl1(key, &texels, &palette);
    if (picture != NULL) {
        func_800DF994_ovl1(&g, picture->bitsPerTexel == 8, picture->width, picture->height, texels, palette);
        *gfx = g;
        return picture;
    }
    return NULL;
}
#else
Tex *func_800E06D8_ovl1(s32 *arg0, s32 arg1) {
    s32 x;
    s32 y;
    s32 g;
    Tex *t;

    g = *arg0;
    t = func_800E0680_ovl1(arg1, &x, &y);
    if (t != NULL) {
        func_800DF994_ovl1(&g, t->unk8 == 8, t->unk4, t->unk6, x, y);
        *arg0 = g;
        return t;
    }
    return NULL;
}
#endif
