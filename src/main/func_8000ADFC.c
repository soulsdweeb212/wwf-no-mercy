#include "common.h"

#ifdef TARGET_PC
/* PC: func_8000A6DC's definition takes one parameter. It returns an s32 (-1 when it finds nothing); this file reads
 * it as a u32, as the N64 code does (srl), which gives the same byte below. */
u32 func_8000A6DC(s32 a);
#else
u32 func_8000A6DC();
#endif
u32 func_8000A758(s32);

#ifdef TARGET_PC
/* PC: the N64 calls func_8000A6DC with no argument, and arg0 is still in a0 (the test of bit 0x1000 writes v0 only):
 * the PC passes it. */
s32 func_8000ADFC(s32 arg0) {
    u32 val;

    if (arg0 & 0x1000) {
        val = func_8000A758(arg0 & 0xFFF) >> 8;
    } else {
        val = func_8000A6DC(arg0) >> 8;
    }
    return val & 0xFF;
}
#else
s32 func_8000ADFC(s32 arg0) {
    u32 val;

    if (arg0 & 0x1000) {
        val = func_8000A758(arg0 & 0xFFF) >> 8;
    } else {
        val = func_8000A6DC() >> 8;
    }
    return val & 0xFF;
}
#endif
