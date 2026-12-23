#include "common.h"

#ifdef TARGET_PC
/* PC: func_801067FC_ovl5 returns the frame's result (1 when the scene is over, else 0). The N64 entry is void, but
 * nothing after its jal writes v0, so overlay 1's caller func_800DAAE8_ovl1 reads that result; the PC returns it. */
s32 func_801067FC_ovl5(void);

s32 func_80106798_ovl5(void) {
    s32 frameResult = func_801067FC_ovl5();
    return frameResult;
}
#else
void func_801067FC_ovl5(void);

/* Only calls func_801067FC_ovl5. */
void func_80106798_ovl5(void) {
    func_801067FC_ovl5();
}
#endif
