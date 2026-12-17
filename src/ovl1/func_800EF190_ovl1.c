#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800173C0 */
void func_800173C0(s32);
#endif
extern s32 D_80097ED8;
extern s32 D_80097EDC;
extern s32 D_80104C20;
extern u16 D_8010663E;

/* func_800EF190_ovl1 - name: countScoreUp()
 *
 * Counts the shown score D_80104C20 up to D_80097EDC by 10 a frame, adding the same to D_80097ED8 and playing sound
 * 0x41F every other step; A jumps to the end. Returns -1 when done, 0 while counting.
 */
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
