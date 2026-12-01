#include "common.h"

s32 func_8000AFC4(s32);
extern s32 D_8015B80C;

s32 func_8013702C_ovl3(s32 arg0) {
    switch (D_8015B80C) {
    case 4:
        return -1;
    default:
        return func_8000AFC4(arg0);
    }
}
