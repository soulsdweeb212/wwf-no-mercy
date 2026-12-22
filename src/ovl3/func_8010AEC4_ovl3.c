#include "common.h"

#ifdef TARGET_PC /* PC: D_800A6028 is +0x70 of D_800A5FB8 (pc_rules 3.8; as func_800EC354_ovl1) */
extern s32 D_800A5FB8[];
#define D_800A6028 (&D_800A5FB8[0x70 / 4])
#else
extern s32 D_800A6028[];
#endif

s32 func_8010AEC4_ovl3(s32 i) {
    return D_800A6028[i];
}
