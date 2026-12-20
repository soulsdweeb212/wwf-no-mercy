#include "common.h"

extern u8 D_80097EC0[];
#ifdef TARGET_PC
/* PC: D_800F8E94 is +4 of the table of u16 at D_800F8E90, the only variable there (docs/port.md, "Names inside other
 * objects"). */
extern u16 D_800F8E90[];
#define D_800F8E94 (&D_800F8E90[2])
#else
extern u16 D_800F8E94[];
#endif

s32 func_800ECC70_ovl1(s32 arg0, s32 arg1) {
    return D_800F8E94[D_80097EC0[0x11] * 0xE + arg0] + arg1;
}
