#include "common.h"

void func_801097E8_ovl3(s32 lo, s32 hi, s16 *pos, s16 *speed) {
    if (*pos < lo || *pos > hi) {
        if (*pos < lo) {
            *speed += 8;
            *pos += *speed;
            if (*pos >= lo) {
                *pos = lo;
                *speed = 0;
            }
        } else {
            *speed -= 8;
            *pos += *speed;
            if (*pos <= hi) {
                *pos = hi;
                *speed = 0;
            }
        }
    } else {
        *speed = 0;
    }
}
