#include "common.h"

/* identical to func_800201EC in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
typedef s32 M2C_UNK;
M2C_UNK func_80034260(void);
extern s32 D_80053740;

/* Shuts down the audio stream subsystem once and clears the active flag. */
void func_80033ACC(void) {
    if (D_80053740 != 0) {
        func_80034260();
        D_80053740 = 0;
    }
}
