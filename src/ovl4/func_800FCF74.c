#include "common.h"

s32 func_800FCEB4();
extern s32 *D_8015A6F0;

void func_800FCF74(s32 arg0) {
    if (*D_8015A6F0 != arg0) {
        func_800FCEB4();
    }
}
