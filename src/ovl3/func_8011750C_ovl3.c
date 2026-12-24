#include "common.h"

typedef struct Gfx Gfx;

typedef struct {
    u8 pad0[0x380];
    u8 unk380[0x100];
} Game;

extern Game D_800A9478;
s32 func_8010AD64_ovl3(s32);
void func_800DD094_ovl1(Gfx **, s32, s16, s16, s32, u16, u16);

/* func_8011750C_ovl3 - name: drawWinsLine(gfx, packed, y, flags)
 *
 * Draws a line at height y for slot (packed >> 4) & 0xF: its name (func_8010AD64_ovl3), and unless flags has bits
 * 0x700, two numbers: packed & 0xF and D_800A9478 +0x380 [slot] (inferred: wins and losses).
 */
void func_8011750C_ovl3(Gfx **arg0, s32 arg1, s16 arg2, s32 arg3) {
    Gfx *g = *arg0;
    s32 n = (arg1 >> 4) & 0xF;
    s32 wins = arg1 & 0xF;

    func_800DD094_ovl1(&g, func_8010AD64_ovl3(n), 0x96, arg2, 0xFF, arg3, 0x20);
    if (!(arg3 & 0x700)) {
        func_800DD094_ovl1(&g, wins | 0xC0000000, 0x72, arg2, 0xFF, arg3 | 0x8C0, 0x120);
        func_800DD094_ovl1(&g, D_800A9478.unk380[n] | 0xC0000000, 0x17C, arg2, 0xFF, arg3 | 0xC0, 0x20);
    }
    *arg0 = g;
}
