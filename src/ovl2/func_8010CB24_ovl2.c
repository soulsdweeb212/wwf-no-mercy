#include "common.h"

#ifdef TARGET_PC
/* PC: the N64 function is void and calls func_8010CAFC_ovl2 without an argument, which reads index from a0, where the
 * caller put it (the jal's delay slot only copies it to s0); and it leaves func_8000A830's result in v0, which its
 * caller func_801075DC_ovl2 reads (nothing after that jal writes v0). The PC passes index and returns the result. */
s32 func_8010CAFC_ovl2(s32 index);
s32 func_8010CB10_ovl2(s32 index);

u8 *func_8010CB24_ovl2(s32 index) {
    s32 id = func_8010CAFC_ovl2(index);
    s32 costume = func_8010CB10_ovl2(index);
    u8 *record = func_8000A830(id, costume);
    return record;
}
#else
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
#endif
