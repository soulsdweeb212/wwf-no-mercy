#include "common.h"

typedef struct E4_80018808 { s16 a; u8 b[2]; } E4;
void func_80018808(u8 *arg0, E4 *arg1, s16 *arg2, s8 *arg3) {
    s32 i;
    u8 *p;
    if (arg1 != NULL) {
        if (arg2 != NULL) {
            if (*arg3 != 0) {
                do {
                    if (*arg2 != 0) {
                        arg1->a = *arg2;
                        i = 0;
                        p = (u8 *)arg1;
                        do {
                            *(p + i + 2) = *(arg0 + i + 1);
                            i++;
                        } while (i < 2);
                        arg3++;
                    } else {
                        arg1->a = 0;
                        arg3++;
                    }
                    arg2++;
                    arg1++;
                } while (*arg3 != 0);
            }
        }
    }
}
