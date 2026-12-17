#include "common.h"

s32 func_8000A830(s32, s32);
extern s32 D_800A4038;
extern s32 D_800A8958;

/* func_801089B4_ovl2 - name: slotWrestlerRecord(index)
 *
 * Returns the record that func_8000A830 finds for the wrestler and costume of index (D_800A4038[index],
 * D_800A8958[index]): the same as func_8010CB24_ovl2.
 *
 * Worth knowing:
 *   - Declared void, but func_8000A830's result is still in v0 when it returns, and its callers func_8010B130_ovl2 and
 *     func_8010B778_ovl2 read it and draw it as a text (func_800DD5A4_ovl1).
 */
void func_801089B4_ovl2(s32 arg0) {
    s32 offset;

    offset = arg0 * 4;
    func_8000A830(*(s32 *)((u8 *)&D_800A4038 + offset), *(s32 *)((u8 *)&D_800A8958 + offset));
}
