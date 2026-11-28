#include "common.h"

/* identical to func_800276F0 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
typedef s32 M2C_UNK;
M2C_UNK func_80036B60(M2C_UNK *, M2C_UNK *, M2C_UNK);
M2C_UNK func_80036E00(M2C_UNK *, M2C_UNK, M2C_UNK);
extern s32 D_80053460;
extern M2C_UNK D_8008E6E0;
extern M2C_UNK D_800A4020;

/* Initializes the controller/Pak message queue. */
void func_8002F380(void) {
    D_80053460 = 1;
    func_80036B60(&D_800A4020, &D_8008E6E0, 1);
    func_80036E00(&D_800A4020, 0, 0);
}
