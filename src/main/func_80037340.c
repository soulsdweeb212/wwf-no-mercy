#include "common.h"

/* identical to func_800276F0 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
typedef s32 M2C_UNK;
M2C_UNK func_80036B60(M2C_UNK *, M2C_UNK *, M2C_UNK);
M2C_UNK func_80036E00(M2C_UNK *, M2C_UNK, M2C_UNK);
extern s32 D_800537B0;
extern M2C_UNK D_8008E730;
extern M2C_UNK D_800BD930;

/* Initializes the controller/Pak message queue. */
void func_80037340(void) {
    D_800537B0 = 1;
    func_80036B60(&D_800BD930, &D_8008E730, 1);
    func_80036E00(&D_800BD930, 0, 0);
}
