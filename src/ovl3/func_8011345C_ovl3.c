#include "common.h"

u8 *func_8000A888(s32, s32);

u8 *func_8011345C_ovl3(u8 *out, u8 *digits) {
    u8 *p = func_8000A888(((digits[0] - '0') << 8) + ((digits[1] - '0') << 4) + (digits[2] - '0'), 0);
    u8 c;

    while (TRUE) {
        c = *p++;
        if (c == 0) {
            return out;
        }
        *out++ = c;
    }
}
