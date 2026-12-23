#include "common.h"

#ifdef TARGET_PC
/* PC: func_80107200_ovl5 returns 1 when the scene is over, else 0. The N64 function is void, but nothing after its
 * jal writes v0, so its caller func_80106798_ovl5 hands that result on to overlay 1; the PC returns it. */
s32 func_80107200_ovl5(void);

s32 func_801067FC_ovl5(void) {
    s32 frameResult = func_80107200_ovl5();
    return frameResult;
}
#else
void func_80107200_ovl5(void);

/* Only calls func_80107200_ovl5. */
void func_801067FC_ovl5(void) {
    func_80107200_ovl5();
}
#endif
