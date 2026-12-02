#include "common.h"

s32 func_8000093C(s32);
s32 func_8000A1BC(s32 *);
s32 func_8000A280();
extern s32 D_80091C84;
extern s32 D_8009EDD8;

void func_8000A5C4(void) {
    s32 *temp_a0;
    s32 var_s0;
    s32 var_s1;

    func_8000A280();
    var_s1 = 0;
    var_s0 = 0;
    do {
        temp_a0 = var_s0 + D_80091C84;
        var_s1 += 1;
        if (*temp_a0 != 0) {
            func_8000A1BC(temp_a0);
        }
        var_s0 += 0x1C;
    } while (var_s1 < 0x80);
    func_8000093C(D_8009EDD8);
    func_8000093C(D_80091C84);
}
