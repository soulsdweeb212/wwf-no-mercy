#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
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
} Tex;

void func_800DACD8_ovl1(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32);

/* func_800EFFD4_ovl1 - name: drawCentredLines(gfx, lines, count)
 *
 * Draws count text lines centred on the screen, 16 apart, ending at y 0x68.
 */
void func_800EFFD4_ovl1(Gfx **arg0, Tex **arg1, s32 arg2) {
    Gfx *g;
    s32 i;
    s32 y;

    g = *arg0;
    y = 0x68 - arg2 * 0x10;
    for (i = 0; i < arg2; y += 0x10, i++) {
        func_800DACD8_ovl1(&g, arg1[i]->unk4, 0, (0x1E0 - arg1[i]->unkC) / 2, y, arg1[i]->unkC, arg1[i]->unkE, arg1[i]->unkC, arg1[i]->unkE);
    }
    *arg0 = g;
}
