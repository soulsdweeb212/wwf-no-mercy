#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
    s32 unk0;
    void *unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Img;

void func_800DB9E8_ovl1(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32, s32);

/* func_80107AD0_ovl2 - name: drawTextSized(gfx, text, x, y, width, height)
 *
 * Draws a drawn text (its slot in the text table) centred on (x, y), height pixels high and width * 1.5 wide, narrower
 * when the text itself is narrower (func_800DB9E8_ovl1).
 *
 * Worth knowing:
 *   - Its record type Img is the drawn text's slot, an entry of the text table D_80091C84 (image at +0x04, pitch +0x0C,
 *     height +0x0E, width +0x10).
 */
void func_80107AD0_ovl2(Gfx **arg0, Img *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    Gfx *g = *arg0;
    s32 w;

    if (arg1->unk10 < arg4) {
        w = arg4 * 480 / 320 * arg1->unk10 / arg4;
    } else {
        w = arg4 * 480 / 320;
    }
    func_800DB9E8_ovl1(&g, arg1->unk4, 0, arg2 - w / 2, arg3 - arg5 / 2, arg1->unk10, arg1->unkE, w, arg5, arg1->unkC);
    *arg0 = g;
}
