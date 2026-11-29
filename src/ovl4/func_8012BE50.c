#include "common.h"

extern f32 func_8012EA74(void *, s32);
extern char D_8014D1A8[];

s32 func_8012BE50(s32 arg0, s32 arg1) {
    f32 t;
    s32 i;

    switch (arg1) {
    case 0:
        t = 43.840622f;
        break;
    case 1:
        t = 56.568542f;
        break;
    case 2:
        t = 73.53911f;
        break;
    case 3:
        t = 127.27922f;
        break;
    }
    for (i = 0; i < 4; i++) {
        if (func_8012EA74(D_8014D1A8 + i * 12, arg0) <= t) {
            return i;
        }
    }
    return -1;
}
