#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s16, s16, s32, s32, s32);

/* Draws one page (arg0) of the 5 x 5 icons whose ids are in arg1, or fades them out. */
s32 func_80119A60_ovl5(s8 arg0, s8 *arg1, u8 arg2) {
    s32 i;
    s32 j;
    s32 n;
    s32 count;
    s32 c;
    s32 y;

    if (arg2) {
        count = 0;
        for (i = 0; i < 5; i++) {
            y = i * 30 + 75;
            for (j = 0; j < 5; j++) {
                n = i * 5 + j;
                c = *(arg1 + n + arg0 * 25);
                if (c != -1 && n + arg0 * 25 < 100) {
                    func_801390A8_ovl5(1, n, j * 30 + 60, y, 28, 28, c * 2 + 0x4AAE,
                                       c * 2 + 0x4AAD, -1, -1, 0x1000);
                    func_801390A8_ovl5(1, n + 25, j * 30 + 60, y, 28, 28, 0x4A94, 0x4A93, n, -1, 0);
                    func_801409D4_ovl5(1, n, 0xA, -1000, 0, 0);
                    func_801409D4_ovl5(1, n + 25, 0xA, -2000, 0, 0);
                    func_801409D4_ovl5(1, n, 8, 0xFFAFAFAF, 0, 0);
                    func_801409D4_ovl5(1, n, 0x10, 10, 0, 1);
                    count++;
                }
            }
        }
    } else {
        count = 0;
        for (i = 0; i < 25; i++) {
            func_801409D4_ovl5(1, i, 0xF, 5, 0, 1);
        }
    }
    return count;
}
