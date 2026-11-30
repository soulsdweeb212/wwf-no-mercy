#include "common.h"

extern s16 D_80147950[];
extern u8 D_8014C708[];   /* "Error" */
extern u8 *D_8015044C;
extern u8 *D_80150450;
extern u8 *D_80150454;
u8 *func_801084CC_ovl5(s32);

u8 *func_8011BBD0_ovl5(s32 arg0, s32 arg1, s32 arg2, u8 arg3, u8 *arg4, s32 arg5, s16 *arg6) {
    u8 *p;
    s32 i;
    s32 j;
    s32 n;
    u8 *name;
    u8 id;
    u8 a;
    u8 b;
    u8 found;

    p = func_801084CC_ovl5(D_80147950[arg0]) + 10;
    if (arg6 == NULL) {
        arg5 = 0;
    }
    while (--arg1 != -1) {
        while (*p++ != 0) {
        }
        n = *p;
        p += 3;
        for (i = 0; i < n; i++) {
            p++;
            while (*p != 0) {
                p++;
            }
            p++;
            p++;
            p++;
        }
    }
    while (*p != 0) {
        p++;
    }
    p++;
    n = *p++;
    p++;
    p++;
    for (i = 0; i < n; i++) {
        id = *p++;
        name = p;
        while (*p != 0) {
            p++;
        }
        p++;
        a = *p++;
        b = *p++;
        if (a & arg3) {
            found = 0;
            if (arg6 != NULL) {
                for (j = 0; j < arg5; j++) {
                    if (arg6[j] == id) {
                        found = 1;
                        break;
                    }
                }
                for (j = 0; j < 0x16 && !found; j++) {
                    if (D_8015044C[j] == 0) {
                        break;
                    }
                    if (D_8015044C[j] == b) {
                        found = 1;
                    }
                }
                for (j = 0; j < 0x16 && !found; j++) {
                    if (D_80150450[j] == 0) {
                        break;
                    }
                    if (D_80150450[j] == b) {
                        found = 1;
                    }
                }
                for (j = 0; j < 0x16 && !found; j++) {
                    if (D_80150454[j] == 0) {
                        break;
                    }
                    if (D_80150454[j] == b) {
                        found = 1;
                    }
                }
            }
            if (!found) {
                if (--arg2 < 0) {
                    arg4[0] = id;
                    arg4[1] = b;
                    bcopy(name, arg4 + 2, func_8003D7C0(name) + 1);
                    return arg4;
                }
            }
        }
    }
    arg4[0] = 0;
    name = D_8014C708;
    bcopy(name, arg4 + 1, func_8003D7C0(name) + 1);
    return arg4;
}
