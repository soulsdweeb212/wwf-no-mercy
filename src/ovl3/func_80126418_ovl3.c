#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Edge;

typedef struct {
    u8 pad0[2];
    s8 unk2;
    u8 pad3[3];
    s8 unk6;
    s8 unk7;
} Info;

void func_80126124_ovl3(s32 *, s32, Edge *, s32, s32);

/* func_80126418_ovl3 - name: drawBracketJoin(gfx, part, line, edge, info, flags)
 *
 * Draws the box at the join of a bracket line (inferred): edge gets the line's end on the side that it runs to, and
 * the entrant is the info's +6 or +7 for that side; the join is lit (0x200) when the info's +2 says that side won.
 */
void func_80126418_ovl3(s32 *arg0, s32 arg1, Edge *arg2, Edge *arg3, Info *arg4, s32 arg5) {
    s32 g;
    s32 n;

    g = *arg0;
    if ((arg2->unk0 < 0 && arg2->unk0 < arg2->unk4) || (arg2->unk0 > 0 && arg2->unk0 > arg2->unk4)) {
        arg3->unk0 = arg2->unk4;
        arg3->unk2 = arg2->unk2;
        arg3->unk4 = arg2->unk0;
        n = arg4->unk6;
        if (arg4->unk2 == 2) {
            arg5 |= 0x200;
        }
    } else {
        arg3->unk0 = arg2->unk0;
        arg3->unk2 = arg2->unk6;
        arg3->unk4 = arg2->unk4;
        n = arg4->unk7;
        if (arg4->unk2 == 1) {
            arg5 |= 0x200;
        }
    }
    func_80126124_ovl3(&g, arg1, arg3, n, arg5);
    *arg0 = g;
}
