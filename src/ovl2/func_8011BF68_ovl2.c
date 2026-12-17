#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF938_ovl1 and func_8011BF34_ovl2 */
s32 func_800DF938_ovl1(s32, s32);
s32 func_8011BF34_ovl2(s32);
#endif
extern u16 D_80131348[];

/* func_8011BF68_ovl2 - name: getModelFrame(frame, arg1)
 *
 * Finds which of the five ranges of D_80131348 frame falls in, and gives that frame's picture: from a bank of
 * pictures (func_800DF938_ovl1 gives frame - start of it), or for a range flagged 0x8000 a picture of its own
 * (asking for the next one too, so that it is cached). NULL when there is none.
 *
 * Worth knowing:
 *   - arg1 is not used (the assembly never reads a1).
 */
#ifdef TARGET_PC
/* PC: the pictures are pointers, which the N64 version keeps in s32s (port_decls.h declares this function with this
 * type). arg1 is not used, as on the N64 (the assembly never reads a1). */
u8 *func_8011BF68_ovl2(s32 arg0, s32 arg1) {
    s32 a = 0;
    s32 b;
    s32 r;
    u8 *p;
    s32 i;

    (void)arg1;
    for (i = 0; i < 10; i += 2) {
        if (arg0 < D_80131348[i + 3]) {
            a = D_80131348[i];
            b = D_80131348[i + 1];
            break;
        }
    }
    if (a == 0) {
        return NULL;
    }
    if (a & 0x8000) {
        r = (a & 0x7FFF) + arg0 - b;
        func_8011BF34_ovl2(r + 1);
        return func_8011BF34_ovl2(r);
    }
    p = func_8011BF34_ovl2(a);
    if (p == NULL) {
        return NULL;
    }
    return func_800DF938_ovl1(p, arg0 - b);
}
#else
s32 func_8011BF68_ovl2(s32 arg0, s32 arg1) {
    s32 a = 0;
    s32 b;
    s32 r;
    s32 p;
    s32 i;

    for (i = 0; i < 10; i += 2) {
        if (arg0 < D_80131348[i + 3]) {
            a = D_80131348[i];
            b = D_80131348[i + 1];
            break;
        }
    }
    if (a == 0) {
        return 0;
    }
    if (a & 0x8000) {
        r = (a & 0x7FFF) + arg0 - b;
        func_8011BF34_ovl2(r + 1);
        return func_8011BF34_ovl2(r);
    }
    p = func_8011BF34_ovl2(a);
    if (p == 0) {
        return 0;
    }
    return func_800DF938_ovl1(p, arg0 - b);
}
#endif
