#include "common.h"

s32 func_80029244();
extern s32 D_8008D2AC;

void func_80027AD8(s32 arg0) {
    func_80029244();
    if (D_8008D2AC == 0) {
        D_8008D2AC = arg0;
    }
}
