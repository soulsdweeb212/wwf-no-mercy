#include "common.h"

s32 func_8000A830(s32, s32);
s32 func_8010CAFC_ovl2();
s32 func_8010CB10_ovl2(s32);

/* func_8010CB24_ovl2 - name: wrestlerRecordOfIndex(index)
 *
 * Returns the record that func_8000A830 finds for the wrestler id D_800A4038[index] and costume D_800A8958[index]
 * (func_8010CAFC_ovl2, func_8010CB10_ovl2).
 *
 * Worth knowing:
 *   - Declared void with a call of func_8010CAFC_ovl2 without its argument: index is still in a0 there (the jal's
 *     delay slot only copies it to s0), and func_8000A830's result is left in v0, which func_801075DC_ovl2 reads.
 */
void func_8010CB24_ovl2(s32 arg0) {
    s32 first;

    first = func_8010CAFC_ovl2();
    func_8000A830(first, func_8010CB10_ovl2(arg0));
}
