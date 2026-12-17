#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF3BC_ovl1 and D_800F87EC, the table of the six banks */
s32 func_800DF3BC_ovl1(s32, s32);
extern s32 D_800F87EC;
extern s32 D_800F87F0;
extern s32 D_800F87F4;
extern s32 D_800F87F8;
extern s32 D_800F87FC;
extern s32 D_800F8800;
#endif
#ifdef TARGET_PC
/* PC: D_800F87F0 to D_800F8800 are the second to sixth entries of the table D_800F87EC (port_decls.h). */
#define D_800F87F0 D_800F87EC[1]
#define D_800F87F4 D_800F87EC[2]
#define D_800F87F8 D_800F87EC[3]
#define D_800F87FC D_800F87EC[4]
#define D_800F8800 D_800F87EC[5]
#endif

/* func_800E7188_ovl1 - name: fetchTextBanks()
 *
 * Fetches the six text banks, resources 0x6A to 0x6F, through overlay 1's cache (func_800DF3BC_ovl1) into D_800F87EC
 * to D_800F8800. Returns 0 as soon as one is not ready, -1 when all six are.
 *
 * Terms:
 *   text bank   a resource that starts with 16-bit offsets and holds texts after them (func_800E83A0_ovl1).
 */
#ifdef TARGET_PC
/* PC: the banks' addresses are pointers; the N64 holds each one in the s32 ret on its way to its place. */
s32 func_800E7188_ovl1(void) {
    u8 *bank;

    bank = func_800DF3BC_ovl1(0x6A, 0);
    D_800F87EC[0] = bank;
    if (bank == NULL) {
        return 0;
    }
    bank = func_800DF3BC_ovl1(0x6B, 0);
    D_800F87F0 = bank;
    if (bank == NULL) {
        return 0;
    }
    bank = func_800DF3BC_ovl1(0x6C, 0);
    D_800F87F4 = bank;
    if (bank == NULL) {
        return 0;
    }
    bank = func_800DF3BC_ovl1(0x6D, 0);
    D_800F87F8 = bank;
    if (bank == NULL) {
        return 0;
    }
    bank = func_800DF3BC_ovl1(0x6E, 0);
    D_800F87FC = bank;
    if (bank == NULL) {
        return 0;
    }
    bank = func_800DF3BC_ovl1(0x6F, 0);
    D_800F8800 = bank;
    return -(bank != NULL);
}
#else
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
#endif
