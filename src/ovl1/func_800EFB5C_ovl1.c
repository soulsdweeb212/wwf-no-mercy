#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    s32 unk0;
    void *unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u16 unk12;
    u16 unk14;
} Line;

u16 func_80009934(s32, u16, s32);
void func_800DACD8_ovl1(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32);

/* func_800EFB5C_ovl1 - name: typeOutTextLines(gfx, lines, x, y, count, shown, centre)
 *
 * Draws count text lines (drawn text slots) one under another, 16 apart, showing only shown characters in all (the line
 * where they end cut by func_80009934); centre centres each line on the 480-pixel screen. Returns the characters of
 * all the lines.
 *
 * Worth knowing:
 *   - func_80009934 is defined void on the N64; the width read is what its last call left in v0.
 */
s32 func_800EFB5C_ovl1(Gfx **arg0, Line **arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    Gfx *g = *arg0;
    s32 n = 0;
    s32 i;
    s32 w;

    for (i = 0; i < arg4; i++, arg3 += 0x10) {
        if (arg5 >= n) {
            if (arg6 != 0) {
                arg2 = (0x1E0 - arg1[i]->unkC) / 2;
            }
            if (n + arg1[i]->unk14 < arg5) {
                w = arg1[i]->unkC;
            } else {
                w = func_80009934(arg1[i]->unk0, arg1[i]->unk12, arg5 - n + 1);
            }
            func_800DACD8_ovl1(&g, arg1[i]->unk4, 0, arg2, arg3, arg1[i]->unkC, arg1[i]->unkE, w, arg1[i]->unkE);
        }
        n += arg1[i]->unk14;
    }
    *arg0 = g;
    return n;
}
