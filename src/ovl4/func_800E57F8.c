#include "common.h"

extern s32 func_8000FE4C(void *, s32, s32, s32, s32);
extern s16 D_80158F12;
#ifdef TARGET_PC /* on PC, port.h's record; D_80158F2C is its work field */
extern SceneNode D_80158F18;
#else
extern char D_80158F18[];
extern u32 *D_80158F2C;
#endif

s32 func_800E57F8(u8 a, u8 b, u8 c, u8 d) {
#ifdef TARGET_PC
    s32 *p;
#else
    u32 *p;
#endif
    u32 v;
    if (d < D_80158F12) {
        D_80158F12 = D_80158F12 - d;
#ifdef TARGET_PC
        func_8000FE4C(&D_80158F18, a, b, c, (u8)D_80158F12);
#else
        func_8000FE4C(D_80158F18, a, b, c, (u8)D_80158F12);
#endif
        return 1;
    }
#ifdef TARGET_PC
    p = &D_80158F18.work->key;
#else
    p = D_80158F2C;
#endif
    v = *p;
    D_80158F12 = 0;
    *p = v | 0x80;
    return 0;
}
