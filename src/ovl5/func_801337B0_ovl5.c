#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 3 uses 0x801507E0 for a variable of its own; overlay 5's is D_801507E0_ovl5. */
#define D_801507E0 D_801507E0_ovl5
#endif

s32 func_80138FF4_ovl5();
extern s32 D_801507E0;

void func_801337B0_ovl5(void) {
    func_80138FF4_ovl5();
    D_801507E0 = 1;
}
