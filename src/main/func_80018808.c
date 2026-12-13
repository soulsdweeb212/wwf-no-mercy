#include "common.h"

typedef struct E4_80018808 { s16 a; u8 b[2]; } E4;
#ifdef TARGET_PC
/* PC: port_decls.h declares these parameters void *, because the callers have views of their own. */
void func_80018808(void *src, void *dst, void *ids, void *parts) {
    u8 *arg0 = src;
    s16 *arg2 = ids;
    E4 *arg1 = dst;
    s8 *arg3 = parts;
#else
void func_80018808(u8 *arg0, E4 *arg1, s16 *arg2, s8 *arg3) {
#endif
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
