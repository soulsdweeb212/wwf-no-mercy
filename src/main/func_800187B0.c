#include "common.h"

struct S8 { s16 a, b, c, d; };
void func_800187B0(struct S8 *arg0, s16 *arg1, s8 *arg2) {
    if (arg0 != 0) {
        if (arg1 != 0) {
            while (*arg2 != 0) {
                if (*arg1 != 0) {
                    arg0[*arg2].a = *arg1;
                }
                arg2++;
                arg1++;
            }
        }
    }
}
