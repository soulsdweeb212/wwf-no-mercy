#include "common.h"

s32 func_80137D90(void *);
extern s8 D_8014DCA0[];
#ifdef TARGET_PC
/* PC: D_8014DCA1 is inside the object at D_8014DCA0. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
#define D_8014DCA1 (D_8014DCA0 + 1)
#else
extern s8 D_8014DCA1[];
#endif

s32 func_80137E74(u8 *arg0) {
    s32 a;
    s32 x;
    u8 v;
    if (func_80137D90(arg0)) {
        arg0[0xF2] &= 0xFA;
        return 0;
    }
    if (!(arg0[0xF4] & 0xE) && (*(u16 *)(arg0 + 0x82) & 2)) {
        a = *(u16 *)(arg0 + 0x9E) & 2;
        if (*(s32 *)(arg0 + 0x60) == D_8014DCA0[a] || *(s32 *)(arg0 + 0x60) == D_8014DCA1[a]) {
            arg0[0xF2] &= 0xFA;
            return 0;
        }
    }
    v = arg0[0xF2] | 1;
    arg0[0xF2] = v;
    x = v & 2;
    return x > 0;
}
