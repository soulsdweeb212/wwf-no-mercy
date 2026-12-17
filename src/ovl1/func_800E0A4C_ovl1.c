#include "common.h"

typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
    u8 unk8;
} Tex;
void func_800E0454_ovl1(s32 *, s32, u16, s32, s32, s32);
Tex *func_800E0680_ovl1(s32, s32 *, s32 *);

/* func_800E0A4C_ovl1 - name: setPictureImageRows(gfx, rows, key, offset)
 *
 * As func_800E0958_ovl1 through func_800E0454_ovl1, which also takes a height (rows); the texels start offset bytes in.
 */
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
