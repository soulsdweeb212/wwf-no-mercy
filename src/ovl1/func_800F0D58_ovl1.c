#include "common.h"

typedef struct Unk800F0BA4 {
    void *unk0;
    s32 unk4;
    char pad8[4];
    s16 unkC;
} Unk800F0BA4;

s32 func_800F0C50_ovl1(u8, s32, s32, s16);

/* func_800F0D58_ovl1 - name: drawFontText(slot)
 *
 * Draws each character of slot's text into its image (+4) with func_800F0C50_ovl1, moving right by each glyph's width.
 */
void func_800F0D58_ovl1(Unk800F0BA4 *data) {
    s32 w;
    s32 x;
    u8 *p;
    u8 c;

    p = data->unk0;
    c = *p;
    x = 0;
    while (c != 0) {
        p++;
        w = func_800F0C50_ovl1(c, data->unk4, x, data->unkC);
        c = *p;
        x += w;
    }
}
