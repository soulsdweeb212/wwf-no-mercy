#include "common.h"

s32 func_8003D760(void) {
    return (*(volatile u32 *)0xA450000C >> 31) != 0 ? 1 : 0;
}
