#include "common.h"

/* func_801454E0_ovl3 - name: swapEntries(list, first, second)
 *
 * Swaps entries first and second of the s32 array list.
 */
#ifdef TARGET_PC
/* PC: list is the address of an array of s32s, which the N64 version takes in an s32 (port_decls.h declares this
 * function). */
void func_801454E0_ovl3(s32 *list, s32 first, s32 second) {
    s32 *a = &list[first];
    s32 *b = &list[second];
    s32 tmp = *a;

    *a = *b;
    *b = tmp;
}
#else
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
#endif
