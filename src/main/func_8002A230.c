#include "common.h"

u8 *func_8002A268(u8 *a0, u8 *a1);

u8 *func_8002A244(u8 *a0, u8 *a1);

u8 *func_8002A230(u8 *a0, u8 *a1) {
    u8 v = *a1;
    a0[0xD2] = 0;
    a0[0xD3] = v;
    return a1 + 1;
}
