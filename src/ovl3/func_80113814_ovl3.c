#include "common.h"

s32 func_80113644_ovl3(s32, s32);
s32 func_80113700_ovl3(s32, s32);

s32 func_80113814_ovl3(s32 arg0, s32 arg1) {
    arg0 &= 0xFF;
    switch (arg0) {
    case 0x40:
        return func_80113644_ovl3(arg0, arg1);
    case 0x44:
        return func_80113700_ovl3(3, arg1);
    case 0x45:
        return func_80113700_ovl3(4, arg1);
    case 0x48:
        return func_80113700_ovl3(6, arg1);
    case 0x49:
        return func_80113700_ovl3(5, arg1);
    default:
        return func_80113700_ovl3(2, arg1);
    }
}
