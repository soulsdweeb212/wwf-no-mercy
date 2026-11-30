#include "common.h"

extern u8 D_8014C708[];   /* "Error" */
u8 *func_801084CC_ovl5(s32);

u8 *func_8011B2CC_ovl5(s32 arg0, u8 *arg1) {
    u8 *p = func_801084CC_ovl5(0x4A55) + 8;
    s32 n = *p++;
    
    if (arg0 < 0) {
        *arg1 = n;
        return arg1;
    } 
    if (arg0 >= n) {
        func_80036AD0(arg1, D_8014C708);
        return arg1;
    }
    while (arg0 != 0) {
        p++;
        while (*p++ != 0) {
        }
        arg0--;
    }
    *arg1 = *p++;
    bcopy(p, arg1 + 1, func_8003D7C0(p) + 1);
    return arg1;
}
