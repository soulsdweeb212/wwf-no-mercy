#include "common.h"

typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
    u8 unk8;
    u16 unkA;
} Tex;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF994_ovl1 and func_800E0760_ovl1 */
void func_800DF994_ovl1(s32 *, s32, u16, u16, u16 *, u16 *);
Tex *func_800E0760_ovl1(s32, s32);
#endif

/* func_800E0804_ovl1 - name: loadRowPicture(gfx, id, row)
 *
 * As func_800E06D8_ovl1, for a picture kept in a row of the third table (func_800E0760_ovl1).
 */
#ifdef TARGET_PC
/* PC: the display list's cursor is a Gfx pointer (an s32 on the N64), and the picture's header is a MenuPicture
 * (port_decls.h). The N64 passes the palette's end, where the texels start, as func_800DF994_ovl1's texels. */
MenuPicture *func_800E0804_ovl1(Gfx **gfx, MenuKey id, s32 row) {
    Gfx *g;
    MenuPicture *picture;
    u16 *palette;
    s32 paletteCount;

    g = *gfx;
    picture = (MenuPicture *)func_800E0760_ovl1(id, row);
    if (picture != NULL) {
        paletteCount = picture->paletteCount;
        palette = (u16 *)(picture + 1);
        func_800DF994_ovl1(&g, picture->bitsPerTexel == 8, picture->width, picture->height,
                           (u8 *)(palette + paletteCount), palette);
        *gfx = g;
        return picture;
    }
    return NULL;
}
#else
Tex *func_800E0804_ovl1(s32 *arg0, s32 arg1, s32 arg2) {
    s32 g;
    Tex *t;
    u16 *pal;
    s32 n;

    g = *arg0;
    t = func_800E0760_ovl1(arg1, arg2);
    if (t != NULL) {
        n = t->unkA;
        pal = (u16 *)((u8 *)t + 0x10);
        func_800DF994_ovl1(&g, t->unk8 == 8, t->unk4, t->unk6, pal + n, pal);
        *arg0 = g;
        return t;
    }
    return NULL;
}
#endif
