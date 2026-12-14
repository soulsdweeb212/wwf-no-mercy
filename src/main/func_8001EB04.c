#include "common.h"

#ifndef TARGET_PC /* on PC, the code uses D_800785B0 (port_decls.h), whose first unk18 field D_800785C8 is */
extern u8 D_800785C8;
#endif

s32 func_8001EB04(void) {
#ifdef TARGET_PC
    return (D_800785B0[0].unk18 >> 7) ^ 1;
#else
    return ((u8) D_800785C8 >> 7) ^ 1;
#endif
}
