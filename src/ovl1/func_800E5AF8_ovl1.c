#include "common.h"

#ifdef TARGET_PC
/* PC: D_80104BD4 holds an address (func_800E49FC_ovl1 sets it to a place in a buffer, func_800E5B04_ovl1 reads it as
 * u8 *), and this function returns it: pointers, s32s on the N64. */
extern u8 *D_80104BD4;

u8 *func_800E5AF8_ovl1(void) {
    return D_80104BD4;
}
#else
extern s32 D_80104BD4;

s32 func_800E5AF8_ovl1(void) {
    return D_80104BD4;
}
#endif
