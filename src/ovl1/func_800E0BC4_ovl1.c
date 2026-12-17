#include "common.h"

typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
    u8 unk8;
} Tex;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E0230_ovl1 and func_800E0680_ovl1 */
void func_800E0230_ovl1(s32 *, s32, u16, s32, s32);
Tex *func_800E0680_ovl1(s32, s32 *, s32 *);
#endif

/* func_800E0BC4_ovl1 - name: setPictureImageFromRow(gfx, firstRow, key)
 *
 * As func_800E0958_ovl1, with the texels from the row firstRow on (width * firstRow * bitsPerTexel / 8 bytes in).
 */
#ifdef TARGET_PC
/* PC: the display list's cursor is a Gfx pointer (an s32 on the N64), the texels and the palette are pointers, and
 * the picture's header is a MenuPicture (port_decls.h). The N64 moves the texels' address by
 * width * firstRow * bitsPerTexel / 8 bytes, and so does the PC. */
MenuPicture *func_800E0BC4_ovl1(Gfx **gfx, s32 firstRow, MenuKey key) {
    u8 *texels;
    u16 *palette;
    Gfx *g;
    MenuPicture *picture;

    g = *gfx;
    picture = func_800E0680_ovl1(key, &texels, &palette);
    if (picture == NULL) {
        return NULL;
    }
    texels += picture->width * firstRow * picture->bitsPerTexel / 8;
    func_800E0230_ovl1(&g, picture->bitsPerTexel == 8, picture->width, texels, palette);
    *gfx = g;
    return picture;
}
#else
Tex *func_800E0BC4_ovl1(s32 *arg0, s32 arg1, s32 arg2) {
    s32 x;
    s32 y;
    s32 g;
    Tex *t;

    g = *arg0;
    t = func_800E0680_ovl1(arg2, &x, &y);
    if (t == NULL) {
        return NULL;
    }
    x += t->unk4 * arg1 * t->unk8 / 8;
    func_800E0230_ovl1(&g, t->unk8 == 8, t->unk4, x, y);
    *arg0 = g;
    return t;
}
#endif
