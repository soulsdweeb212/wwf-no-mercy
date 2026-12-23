#include "common.h"

extern s16 D_80147950[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801084CC_ovl5 */
u8 *func_801084CC_ovl5(s32);
#endif

u8 func_8011BB20_ovl5(s32 arg0, s32 arg1, s32 arg2) {
#ifdef TARGET_PC
    /* PC: func_801084CC_ovl5 returns its Ovl5Resource, whose data starts at +8 on the N64. */
    u8 *p = func_801084CC_ovl5(D_80147950[arg0])->data + 2;
#else
    u8 *p = func_801084CC_ovl5(D_80147950[arg0]) + 10;
#endif
    s32 i;
    s32 n;

    while (arg1 != 0) {
        while (*p++ != 0) {
        }
        n = *p;
        p += 3;
        for (i = 0; i < n; i++) {
            while (*++p != 0) {
            }
            p += 3;
        }
        arg1--;
    }
    while (*p != 0) {
        p++;
    }
    p += 2;
    p += arg2 == 1;
    return *p;
}
