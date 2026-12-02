#include "common.h"

s32 func_80036CD0(s32, s16 **, s32);
extern s32 D_8008D324;

void func_8002B340(void) {
    s16 *sp10;

    do {
        func_80036CD0(D_8008D324 + 8, &sp10, 1);
        func_80036CD0(D_8008D324 + 8, NULL, 0);
    } while (*sp10 != 1);
}
