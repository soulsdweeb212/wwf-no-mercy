#include "common.h"

s32 func_8000A7D0(s32);

/* arg0: list of conditions on the pair arg1, ended by 0; 0xFF starts a new kind */
s32 func_8013AF04_ovl3(u8 *arg0, s32 *arg1) {
    u8 *p = arg0;
    s32 kind = *p++;
    s32 ret = 0;

    while (*p != 0 && ret == 0) {
        if (*p == 0xFF) {
            kind = p[1];
            p += 2;
        }
        switch (kind) {
        case 10:
        case 22:
            if (arg1[0] == *p) {
                ret = 1;
            }
            break;
        case 9:
        case 11:
        case 23:
        case 25:
            if ((arg1[0] == p[0] && arg1[1] == p[1]) || (arg1[1] == p[0] && arg1[0] == p[1])) {
                ret = 1;
            }
            p++;
            break;
        case 12:
        case 24:
            if (arg1[0] == 0) {
                ret = 1;
            }
            if (func_8000A7D0(arg1[0]) == *p - 1) {
                ret = 1;
            }
            break;
        }
        p++;
    }
    return ret;
}
