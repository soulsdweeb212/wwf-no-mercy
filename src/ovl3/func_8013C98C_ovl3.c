#include "common.h"

s32 bcopy(s32, s32, s32);
s32 func_8000AE78(s32);
s32 func_8000B530(s32, s32);
s32 func_8000B5E8(s32);
extern s32 D_800F612C;
extern s32 D_80106148;
extern s32 D_80106618;

/* func_8013C98C_ovl3 - name: copyWrestlerData(from, to)
 *
 * Copies a wrestler's data from one place to another: his four costume records (0x4E bytes each, func_8000B530), his
 * record of 0xD8 bytes (func_8000B5E8) and his 0xA-byte row of D_800F612C. A negative from or to means the edit
 * buffers instead: D_80106618 (four costumes), D_80106148 and row 0 of D_800F612C.
 *
 * Worth knowing:
 *   - func_8013CAE4_ovl3 calls it three times to swap two wrestlers through the buffers.
 */
void func_8013C98C_ovl3(s32 arg0, s32 arg1) {
    s32 i;
    s32 src2;
    s32 dst3;
    s32 off;
    s32 src3;
    s32 src;
    s32 dst;
    s32 dst2;

    i = 0;
    off = 0;
    do {
        if (arg0 < 0) {
            src = D_80106618 + off;
        } else {
            src = func_8000B530(arg0, i);
        }
        if (arg1 < 0) {
            dst = D_80106618 + off;
        } else {
            dst = func_8000B530(arg1, i);
        }
        bcopy(src, dst, 0x4E);
        i += 1;
        off += 0x4E;
    } while (i < 4);
    if (arg0 >= 0) {
        src2 = func_8000B5E8(arg0);
    } else {
        src2 = D_80106148;
    }
    if (arg1 >= 0) {
        dst2 = func_8000B5E8(arg1);
    } else {
        dst2 = D_80106148;
    }
    bcopy(src2, dst2, 0xD8);
    src3 = D_800F612C;
    if (arg0 >= 0) {
        src3 += func_8000AE78(arg0) * 0xA;
    }
    dst3 = D_800F612C;
    if (arg1 >= 0) {
        dst3 += func_8000AE78(arg1) * 0xA;
    }
    bcopy(src3, dst3, 0xA);
}
