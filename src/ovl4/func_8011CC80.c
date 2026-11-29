#include "common.h"

f32 func_8011CC80(u8 *arg0, s32 arg1) {
    return (arg0[0xEE] & 4) ? 50.0f : *(f32 *)(arg0 + arg1 * 4 + 0x2C4);
}

