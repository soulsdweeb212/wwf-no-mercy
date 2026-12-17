#include "common.h"

typedef struct {
    u8 pad0[4];
    u16 unk4;
    u8 pad6[2];
    u8 unk8;
} Unk800E0680;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF994_ovl1 and func_800E0680_ovl1 */
void func_800DF994_ovl1(s32 *, s32, u16, s32, s32, s32);
Unk800E0680 *func_800E0680_ovl1(s32, s32 *, s32 *);
#endif

/* func_800E0AF0_ovl1 - name: loadPictureRows(gfx, firstRow, rows, key)
 *
 * As func_800E06D8_ovl1, loading rows rows of texels from the row firstRow on.
 */
#ifdef TARGET_PC
/* PC: the display list's cursor is a Gfx pointer (an s32 on the N64), the texels and the palette are pointers, and
 * the picture's header is a MenuPicture (port_decls.h). It loads rows rows from the row firstRow on: the N64 moves the
 * texels' address by width * firstRow * bitsPerTexel / 8 bytes, and so does the PC. */
MenuPicture *func_800E0AF0_ovl1(Gfx **gfx, s32 firstRow, s32 rows, MenuKey key) {
    u8 *texels;
    u16 *palette;
    Gfx *g;
    MenuPicture *picture;

    g = *gfx;
    picture = func_800E0680_ovl1(key, &texels, &palette);
    if (picture == NULL) {
        return NULL;
    }
    texels += (picture->width * firstRow * picture->bitsPerTexel) / 8;
    func_800DF994_ovl1(&g, picture->bitsPerTexel == 8, picture->width, rows, texels, palette);
    *gfx = g;
    return picture;
}
#else
Unk800E0680 *func_800E0AF0_ovl1(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 sp18;
    s32 sp1C;
    s32 sp20;
    Unk800E0680 *p;

    sp20 = *arg0;
    p = func_800E0680_ovl1(arg3, &sp18, &sp1C);
    if (p == NULL) {
        return NULL;
    }
    sp18 += (p->unk4 * arg1 * p->unk8) / 8;
    func_800DF994_ovl1(&sp20, p->unk8 == 8, p->unk4, arg2, sp18, sp1C);
    *arg0 = sp20;
    return p;
}
#endif
