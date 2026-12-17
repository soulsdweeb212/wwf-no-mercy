#include "common.h"

typedef struct Tex {
    char pad0[4];
    u16 unk4;
    char pad6[2];
    u8 unk8;
} Tex;
typedef struct { u32 w0, w1; } Gfx;

void func_800E0230_ovl1(Gfx **, s32, u16, s32, s32);
Tex *func_800E0660_ovl1(s32, s32 *, s32 *);

/* func_800E09D8_ovl1 - name: setPictureImageOf(gfx, picture)
 *
 * As func_800E0958_ovl1, for a picture header the caller already has.
 */
Tex *func_800E09D8_ovl1(Gfx **arg0, s32 arg1) {
    s32 image;
    s32 palette;
    Gfx *g = *arg0;
    Tex *tex;

    tex = func_800E0660_ovl1(arg1, &image, &palette);
    func_800E0230_ovl1(&g, tex->unk8 == 8, tex->unk4, image, palette);
    *arg0 = g;
    return tex;
}
