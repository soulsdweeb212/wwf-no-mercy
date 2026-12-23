#include "common.h"

#ifdef TARGET_PC
/* PC: the N64 C calls func_8003D7C0 and bcopy without declaring them; these are their definitions' types (port.h
 * renames bcopy port_bcopy). port_decls.h declares func_801084CC_ovl5. */
s32 func_8003D7C0(u8 *text);
void *bcopy(const void *src, void *dst, s32 len);
#else
u8 *func_801084CC_ovl5(s32);
#endif

s32 func_8011B87C_ovl5(s32 arg0, u8 *arg1, s32 arg2, s16 *arg3) {
#ifdef TARGET_PC
    /* PC: func_801084CC_ovl5 returns its Ovl5Resource, whose data starts at +8 on the N64. */
    u8 *p = func_801084CC_ovl5(0x4A54)->data;
#else
    u8 *p = func_801084CC_ovl5(0x4A54) + 8;
#endif
    s32 n = *p++;
    s32 i;
    s32 j;
    s32 r;
    
    if (arg3 == NULL) {
        arg2 = 0;
    }
    r = 0;
    for (j = 0; j < n; j++) {
        if (arg0 == *p) {
            break;
        }
        for (i = 0; i < arg2; i++) {
            if (arg3[i] == *p) {
                break;
            }
        }
        if (i == arg2) {
            r++;
        }
        p++;
        while (*p != 0) {
            p++;
        }
        p++;
    }
    if (j != n) {
        *arg1 = *p++;
        bcopy(p, arg1 + 1, func_8003D7C0(p) + 1);
    }
    return r;
}
