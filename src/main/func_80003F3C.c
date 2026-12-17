#include "common.h"

#ifdef TARGET_PC
/* PC: port_decls.h declares func_80003E90; func_80003EA4 with the types of its definition, which takes and returns
 * an s32 (docs/port.md, "Prototypes on PC"). */
s32 func_80003EA4(s32);
#else
s32 func_80003E90(s16);
s16 func_80003EA4(s16);
#endif
extern s16 D_80062FE6;
extern s16 D_80062FE8;

s16 func_80003F3C(void) {
    s16 ret;

    ret = func_80003EA4((s16) (func_80003E90(D_80062FE6) + 1));
    D_80062FE8 = ret;
    return ret;
}
