#include "common.h"

extern s16 D_80076264[];
extern u8 D_8007626C[];
extern s16 D_80070D00[];
extern s32 func_800120DC(s16, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000CA18 */
extern s32 func_8000CA18(s16, s16, s16);
#endif
s16 func_80013F8C(s16 a);
u8 func_80013FA4(s16 a) { return D_8007626C[a]; }
