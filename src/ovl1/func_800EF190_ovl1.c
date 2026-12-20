#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800173C0 */
void func_800173C0(s32);
#endif
#ifdef TARGET_PC
/* PC: D_80097ED8 and D_80097EDC are the fields +0x18 and +0x1C of the run record D_80097EC0 (port_decls.h, RunRecord),
 * the only variable there. */
extern RunRecord D_80097EC0;
#define D_80097ED8 D_80097EC0.unk18
#define D_80097EDC D_80097EC0.unk1C
#else
extern s32 D_80097ED8;
extern s32 D_80097EDC;
#endif
extern s32 D_80104C20;
#ifdef TARGET_PC
/* PC: D_8010663E is a field of overlay 1's controller record D_80106638 (port_decls.h's PadRecord; docs/port.md,
 * "Names inside other objects"). */
#define D_8010663E D_80106638.pressed
#else
extern u16 D_8010663E;
#endif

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
