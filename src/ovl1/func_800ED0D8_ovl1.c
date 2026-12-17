#include "common.h"

void func_8000A470(s32);
#ifdef TARGET_PC
/* PC: func_800ECEF0_ovl1 returns a u16, as its definition does. */
u16 func_800ECEF0_ovl1(void);
#else
s32 func_800ECEF0_ovl1(void);
#endif
s32 func_800EEE28_ovl1(void);
extern s16 D_80097ED6;

/* func_800ED0D8_ovl1 - name: resumeRun()
 *
 * Loads the kept run (loadRun); when there is one, goes on with it (func_800EEE28_ovl1) and returns its next state;
 * else returns 0x16. Sets D_80097ED6 to 0 or 2.
 */
s32 func_800ED0D8_ovl1(void) {
    s32 ret = 0x16;

    if (func_800ECEF0_ovl1() != 0) {
        D_80097ED6 = 0;
        ret = func_800EEE28_ovl1();
        func_8000A470(6);
    } else {
        D_80097ED6 = 2;
    }
    return ret;
}
