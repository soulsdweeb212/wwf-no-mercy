#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800173C0 */
void func_800173C0(s32);
#endif
extern s32 D_80097ED8;
extern s32 D_80097EDC;
extern s32 D_80104C20;
extern u16 D_8010663E;

s32 func_800EF190_ovl1(void) {
    s32 cur = D_80104C20;

    if (cur == D_80097EDC) {
        return -1;
    }
    if (D_8010663E & 0x8000) {
        D_80104C20 = D_80097EDC;
        D_80097ED8 += D_80097EDC - cur;
        return -1;
    }
    D_80104C20 = cur + 10;
    D_80097ED8 += 10;
    if ((D_80104C20 / 10) & 1) {
        func_800173C0(0x41F);
    }
    return 0;
}
