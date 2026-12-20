#include "common.h"

extern u8 D_80097EC0[];
extern u16 D_800F8E94[];

/* func_800ECC70_ovl1 - name: matchOfCell(row, column)
 *
 * Returns the match number of cell (row, column) of the run kind's grid: D_800F8E90's row for run record +0x11, u16
 * number `row` from +4, plus column.
 *
 * Worth knowing:
 *   - The C names D_800F8E90 + 4 D_800F8E94 and indexes 14 u16 (0x1C bytes) per run kind.
 */
s32 func_800ECC70_ovl1(s32 arg0, s32 arg1) {
    return D_800F8E94[D_80097EC0[0x11] * 0xE + arg0] + arg1;
}
