#include "common.h"

#ifdef TARGET_PC
/* PC: the s8 at D_800A84F0 + 0xA + 8 n is +0x2 of row n of D_800A84F8 (port_decls.h's SaveEntry), a variable of its
 * own. */
s8 func_8010A05C_ovl3(s32 arg0) {
    return D_800A84F8[arg0].unk2;
}
#else
extern s32 D_800A84F0;

s8 func_8010A05C_ovl3(s32 arg0) {
    return *(((s8 *)&D_800A84F0 + 0xA) + (arg0 * 8));
}
#endif
