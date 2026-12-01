#include "common.h"

void func_80137D84_ovl3(s16 *arg0) {
    if (arg0[0] >= 100) {
        arg0[0] = 99;
    }
    if (arg0[1] >= 100) {
        arg0[1] = 99;
    }
    if (arg0[2] >= 100) {
        arg0[2] = 99;
    }
    arg0[3] = arg0[0] + arg0[1] + arg0[2];
    arg0[4] = (arg0[3] != 0) ? arg0[0] * 100 / arg0[3] : 0;
}
