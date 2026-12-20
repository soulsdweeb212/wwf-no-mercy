#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD5A4_ovl1 */
void func_800DD5A4_ovl1(s32, s32, s32, s32, s32);
#endif
s32 func_800E88AC_ovl1(s32, s32);
s32 func_800E8A14_ovl1(s32);
void func_800E9EBC_ovl1(s32, s32, s32);
extern s32 D_8009ED18;
extern s32 D_800A93C4;
extern s32 D_800A9418;
#ifdef TARGET_PC
/* PC: D_800A958A is the field +0x112 of the record D_800A9478 (port_decls.h, MatchRules), the only variable there. */
extern MatchRules D_800A9478;
#define D_800A958A D_800A9478.unk112
#else
extern s16 D_800A958A;
#endif
extern s32 D_80106610;

/* func_800EA24C_ovl1 - name: runChosenListScreen()
 *
 * First asks question 0xF5C2 (askYesNo, with 0xF65B and 0xF65C above): no returns its answer, yes moves on (D_80106610
 * = 1). Then shows drawChosenList with D_8009ED18 as the frame and returns showMessage(0)'s answer.
 */
s32 func_800EA24C_ovl1(void) {
    s32 ret;
    s32 msg;
    s32 n;

    if (D_80106610 == 0) {
        func_800DD5A4_ovl1(0xF65B, 0xF0, 0x48, 0x8030, 0xC22);
        func_800DD5A4_ovl1(0xF65C, 0xF0, 0x60, 0x8030, 0xC22);
        ret = func_800E88AC_ovl1(0xF5C2, 7);
        if (ret != 0) {
            if (ret < 0) {
                return ret;
            }
            D_8009ED18 = 0;
            D_80106610 = 1;
        }
        return 0;
    } else {
        msg = (D_800A9418 & 1) ? 0 : 0xF65D;
        if (D_8009ED18 >= D_800A958A * 8 + 0x10 && D_8009ED18 < 0x80) {
            D_8009ED18 = 0x80;
        }
        if (D_800A93C4 >= 0 || D_8009ED18 < 0x80) {
            n = D_8009ED18;
        } else {
            n = 0x7F;
        }
        func_800E9EBC_ovl1(n, msg, 0);
        return func_800E8A14_ovl1(0);
    }
}
