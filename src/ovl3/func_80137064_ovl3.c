#include "common.h"

s32 func_8000AFC4(s32);
extern s32 D_8015B80C;

s32 func_80137064_ovl3(s32 arg0) {
    if (D_8015B80C == 1 && func_8000AFC4(arg0) < 0) {
        return 0;
    }
    return -1;
}
