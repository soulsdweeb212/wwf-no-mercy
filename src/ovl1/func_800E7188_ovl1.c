#include "common.h"

s32 func_800DF3BC_ovl1(s32, s32);
extern s32 D_800F87EC;
extern s32 D_800F87F0;
extern s32 D_800F87F4;
extern s32 D_800F87F8;
extern s32 D_800F87FC;
extern s32 D_800F8800;

/* func_800E7188_ovl1 - name: fetchTextBanks()
 *
 * Fetches the six text banks, resources 0x6A to 0x6F, through overlay 1's cache (func_800DF3BC_ovl1) into D_800F87EC
 * to D_800F8800. Returns 0 as soon as one is not ready, -1 when all six are.
 *
 * Terms:
 *   text bank   a resource that starts with 16-bit offsets and holds texts after them (func_800E83A0_ovl1).
 */
s32 func_800E7188_ovl1(void) {
    s32 ret;

    ret = func_800DF3BC_ovl1(0x6A, 0);
    D_800F87EC = ret;
    if (ret == 0) {
        return 0;
    }
    ret = func_800DF3BC_ovl1(0x6B, 0);
    D_800F87F0 = ret;
    if (ret == 0) {
        return 0;
    }
    ret = func_800DF3BC_ovl1(0x6C, 0);
    D_800F87F4 = ret;
    if (ret == 0) {
        return 0;
    }
    ret = func_800DF3BC_ovl1(0x6D, 0);
    D_800F87F8 = ret;
    if (ret == 0) {
        return 0;
    }
    ret = func_800DF3BC_ovl1(0x6E, 0);
    D_800F87FC = ret;
    if (ret == 0) {
        return 0;
    }
    ret = func_800DF3BC_ovl1(0x6F, 0);
    D_800F8800 = ret;
    return -(ret != 0);
}
