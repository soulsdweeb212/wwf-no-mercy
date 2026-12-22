#include "common.h"

extern u8 D_800F5384[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800F50CC, whose rows' +0x06 the N64 names D_800F50D2 */
extern u16 D_800F50D2[][6];
#endif

s32 func_80127880_ovl3(s32 arg0, s32 arg1) {
    switch (arg0) {
    case 2:
        return arg1 + 0xF1FC;
    case 3:
        return arg1 + 0xF23C;
    default:
#ifdef TARGET_PC
        /* PC: the text's id of picture show D_800F5384[arg1] (port_decls.h's PictureShow). */
        return D_800F50CC[D_800F5384[arg1]].unk6;
#else
        return D_800F50D2[D_800F5384[arg1]][0];
#endif
    }
}
