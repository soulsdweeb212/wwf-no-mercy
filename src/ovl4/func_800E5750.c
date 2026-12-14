#include "common.h"

#ifdef TARGET_PC /* on PC, the record has port.h's type */
s32 func_8000FE4C(void *, s32, s32, s32, s32);
#else
s32 func_8000FE4C(s32 *, s32, s32, s32, s32);
#endif
extern s16 D_80158F12;
#ifdef TARGET_PC
/* PC: D_80158F13 is the second byte of the s16 D_80158F12, which holds its low byte on the N64. The PC has the
 * low byte first, and the compiler takes two names for two objects, so the PC takes it from the number. */
#define D_80158F13 ((u8)D_80158F12)
#else
extern u8 D_80158F13;
#endif
#ifdef TARGET_PC /* on PC, port.h's record; D_80158F2C is its work field */
extern SceneNode D_80158F18;
#else
extern s32 D_80158F18;
extern s32 *D_80158F2C;
#endif

s32 func_800E5750(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 sum;

    if (D_80158F12 < 0xFF) {
        sum = D_80158F12 + (arg3 & 0xFF);
        D_80158F12 = sum;
        if (sum >= 0x100) {
            D_80158F12 = 0xFF;
        }
        func_8000FE4C(&D_80158F18, arg0 & 0xFF, arg1 & 0xFF, arg2 & 0xFF, (s32) D_80158F13);
#ifdef TARGET_PC
        D_80158F18.work->key &= ~0x80;
#else
        *D_80158F2C &= ~0x80;
#endif
        return 1;
    }
    return 0;
}
