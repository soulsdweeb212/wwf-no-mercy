#include "common.h"

s32 func_800E7698_ovl1(s32 arg0, s32 arg1, s32 arg2) {
    switch (arg0) {
    case 0x93:
    case 0x94:
    case 0x95:
    case 0x96:
        if (arg1 != 2 && arg2 != 1) {
            return 0;
        }
    }
    return -1;
}
