#include "common.h"

typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
    u8 unk8;
} Tex;
void func_800E0230_ovl1(s32 *, s32, u16, s32, s32);
Tex *func_800E0680_ovl1(s32, s32 *, s32 *);

/* func_800E0958_ovl1 - name: setPictureImage(gfx, key)
 *
 * Writes, at *gfx, the commands that load the picture key's palette and set its texels as the texture image, without
 * loading them (func_800E0230_ovl1). Returns the picture's header, or NULL.
 */
Tex *func_800E0958_ovl1(s32 *arg0, s32 arg1) {
    s32 x;
    s32 y;
    s32 g;
    Tex *t;

    g = *arg0;
    t = func_800E0680_ovl1(arg1, &x, &y);
    if (t == NULL) {
        return NULL;
    }
    func_800E0230_ovl1(&g, t->unk8 == 8, t->unk4, x, y);
    *arg0 = g;
    return t;
}
