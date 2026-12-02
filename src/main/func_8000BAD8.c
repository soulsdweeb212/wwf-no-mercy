#include "common.h"

s32 func_8000A958(s32, s32);
s8 func_8000A9A8(s32);
s16 func_8000AA80(s32, s32);
s8 func_8000AAF4(s32, s32);
s32 func_8000AE78(s32);
s32 func_8000B530(s32, s32);
s32 func_8000B5E8(s32);
void bcopy(s32, void *, s32);

void func_8000BAD8(s32 arg0, s32 arg1, u8 *arg2) {
    s32 entry;
    s32 data;

    if (func_8000AE78(arg0) != 0) {
        data = func_8000B5E8(arg0);
        entry = func_8000B530(arg0, arg1);
        *(s8 *)(arg2 + 1) = func_8000A9A8(func_8000A958(arg0, arg1));
        *(s16 *)(arg2 + 2) = func_8000AA80(arg0, arg1);
        *(s8 *)(arg2 + 0) = func_8000AAF4(arg0, arg1);
        bcopy(data, arg2 + 4, 0xB8);
        bcopy(data + 0xB8, arg2 + 0xBC, 0x20);
        bcopy(entry, arg2 + 0xDC, 0x15);
        bcopy(entry + 0x15, arg2 + 0xF1, 0xB);
        bcopy(entry + 0x31, arg2 + 0xFC, 0x17);
    }
}
