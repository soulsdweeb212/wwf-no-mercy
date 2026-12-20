#include "common.h"

#ifdef TARGET_PC
/* PC: the display-list cursor is a Gfx ** (pc_rules.md 3.12), as func_800F13C4_ovl1's definition takes it and the
 * caller func_800F1B90_ovl1 passes it; the N64 keeps the command's address in an s32. */
void func_800F13C4_ovl1(Gfx **, s32, s32, s32, s32);
void func_800F1B00_ovl1(Gfx **gfx, s32 x, s32 y, s32 cell, u8 *size) {
    Gfx *g = *gfx;
    s32 u = (cell & 0xF0) * 2 + 0x10;
    s32 v = ((cell << 5) & 0x1E0) + 0x10;

    func_800F13C4_ovl1(&g, x - (size[0] - 1) * 16 + u, x - (size[1] - 1) * 16 + v, y, y + 0x10);
    *gfx = g;
}
#else
void func_800F13C4_ovl1(s32 *, s32, s32, s32, s32);

void func_800F1B00_ovl1(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4) {
    s32 pad[8];
    s32 g = *arg0;
    s32 u = (arg3 & 0xF0) * 2 + 0x10;
    s32 v = ((arg3 << 5) & 0x1E0) + 0x10;

    func_800F13C4_ovl1(&g, arg1 - (arg4[0] - 1) * 16 + u, arg1 - (arg4[1] - 1) * 16 + v, arg2, arg2 + 0x10);
    *arg0 = g;
}
#endif
