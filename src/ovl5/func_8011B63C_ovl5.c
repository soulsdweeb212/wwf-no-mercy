#include "common.h"

extern u8 D_8014C708[];   /* "Error" */
#ifdef TARGET_PC
/* PC: the N64 C calls func_80036AD0, func_8003D7C0 and bcopy without declaring them; these are their definitions' types
 * (port.h renames bcopy port_bcopy). port_decls.h declares func_801084CC_ovl5. */
s32 func_80036AD0(u8 *buf, u8 *fmt, ...);
s32 func_8003D7C0(u8 *text);
void *bcopy(const void *src, void *dst, s32 len);
#else
u8 *func_801084CC_ovl5(s32);
#endif

u8 *func_8011B63C_ovl5(s32 arg0, u8 *arg1, s32 arg2, s16 *arg3) {
    u8 *q = NULL;
#ifdef TARGET_PC
    /* PC: func_801084CC_ovl5 returns its Ovl5Resource, whose data starts at +8 on the N64. */
    u8 *p = func_801084CC_ovl5(0x4A54)->data;
#else
    u8 *p = func_801084CC_ovl5(0x4A54) + 8;
#endif
    s32 n = *p++;
    s32 i;

    if (arg0 < 0) {
        *arg1 = n;
        return arg1;
    }
    if (arg0 >= n) {
        func_80036AD0(arg1, D_8014C708);
        return arg1;
    }
    arg0++;
    while (arg0 != 0) {
        q = p++;
        while (*p != 0) {
            p++;
        }
        p++;
        for (i = 0; i < arg2; i++) {
            if (arg3[i] == *q) {
                break;
            }
        }
        if (i == arg2) {
            arg0--;
        }
    }
    *arg1 = q[0];
    bcopy(&q[1], arg1 + 1, func_8003D7C0(&q[1]) + 1);
    return arg1;
}
