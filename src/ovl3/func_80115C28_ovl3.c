#include "common.h"

typedef struct Gfx Gfx;

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[0xA];
    s16 unk112;
} Game;

extern Game D_800A9478;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
} Career;

extern Career D_800AA050;
extern s32 D_800457AC;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 and func_800DD740_ovl1 */
s32 func_801091F0_ovl3(void);
u8 *func_80113314_ovl3(s32);
u8 *func_800DD740_ovl1(s32);
#else
u8 *func_80113314_ovl3(s32);
#endif
void func_801158A8_ovl3(Gfx **, u8 *, s32, s32, s32, s32);

/* func_80115C28_ovl3 - name: drawMatchKind(gfx, x, y)
 *
 * Draws the name of the kind of match at (x, y): a character text chosen by the rule flags, the game mode and the
 * current record (func_80113314_ovl3), through func_801158A8_ovl3.
 *
 * Terms:
 *   game mode   func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   rule flags  the s32 at D_800A9478 + 0x104; bit 1 (2) is read as two slots a side, a team match (inferred).
 */
void func_80115C28_ovl3(Gfx **arg0, s32 x, s32 y) {
    Gfx *g = *arg0;
    u8 *text;

    if (D_800A9478.unk104 & 0x100000) {
        if (D_800A9478.unk104 & 1) {
            text = func_800DD740_ovl1(0xF0F0);
        } else {
            text = func_800DD740_ovl1(0xF0F1);
        }
    } else if (func_801091F0_ovl3() == 8 && (D_800A9478.unk104 & 0x200) && D_800457AC == 4) {
        text = func_800DD740_ovl1(0xF122);
    } else if (func_801091F0_ovl3() == 3 && D_800457AC == D_800A9478.unk112 - 2) {
        if (D_800AA050.unk34 >= 0) {
            text = func_80113314_ovl3((D_800AA050.unk34 & 0xFF) | 0x200);
        } else if (D_800A9478.unk104 & 0x40) {
            text = func_800DD740_ovl1(0xF11A);
        } else if (D_800A9478.unk104 & 1) {
            text = func_800DD740_ovl1(0xF118);
        } else {
            text = func_800DD740_ovl1(0xF119);
        }
    } else if (func_801091F0_ovl3() != 3 && D_800AA050.unk34 >= 0) {
        text = func_80113314_ovl3(D_800AA050.unk34 | 0x400);
    } else if (D_800A9478.unk104 & 0x40) {
        text = func_800DD740_ovl1(0xF0F5);
    } else if (D_800A9478.unk104 & 0x10) {
        text = func_800DD740_ovl1(0xF0F4);
    } else if (D_800A9478.unk104 & 1) {
        text = func_800DD740_ovl1(0xF0F0);
    } else if (D_800A9478.unk104 & 4) {
        text = func_800DD740_ovl1(0xF0F2);
    } else if (D_800A9478.unk104 & 0x200) {
        text = func_800DD740_ovl1(0xF0F6);
    } else if (D_800A9478.unk104 & 8) {
        text = func_800DD740_ovl1(0xF0F3);
    } else {
        text = func_800DD740_ovl1(0xF0F1);
    }
    if (text != NULL) {
        func_801158A8_ovl3(&g, text, x, y, 0x158, 3);
    }
    *arg0 = g;
}
