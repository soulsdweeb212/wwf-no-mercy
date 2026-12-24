#include "common.h"

/* func_801454E0_ovl3 - name: swapEntries(list, first, second)
 *
 * Swaps entries first and second of the s32 array list.
 */
void func_801454E0_ovl3(s32 arg0, s32 arg1, s32 arg2) {
    s32 *a;
    s32 *b;
    s32 tmp;

    a = (arg1 * 4) + arg0;
    b = (arg2 * 4) + arg0;
    tmp = *a;
    *a = *b;
    *b = tmp;
}
