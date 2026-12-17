#include "common.h"

typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
    u8 unk8;
} Tex;
void func_800E0230_ovl1(s32 *, s32, u16, s32, s32);
Tex *func_800E0680_ovl1(s32, s32 *, s32 *);

/* func_800E0BC4_ovl1 - name: setPictureImageFromRow(gfx, firstRow, key)
 *
 * As func_800E0958_ovl1, with the texels from the row firstRow on (width * firstRow * bitsPerTexel / 8 bytes in).
 */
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
