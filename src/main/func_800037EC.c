#include "common.h"

s32 func_80027494(s16);
s32 func_80027514(s16, s16, s16, s16, s16);
void func_800037BC(s32);
#ifdef TARGET_PC
/* PC: the argument is the address of the bank D_80062BFC, an s32 on the N64. */
void func_80027D38(void *);
#else
void func_80027D38(s32);
#endif
extern s16 D_80043626;
extern s32 D_80043620;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80062BFC */
extern s32 D_80062BFC;
#endif

s32 func_80003644(s16 a);

s32 func_8000367C(s16 a, s16 b, s16 c, s16 d, s16 e);

s32 func_800037EC(s16 a) {
    if (D_80043626 != 0) {
        return 0;
    } else {
        func_800037BC(0);
        func_80027D38(D_80062BFC);
        D_80043620 = func_80027494(a);
        return D_80043620;
    }
}
