#include "common.h"

extern s32 D_80097EC0;
extern s8 D_8009FDEC[];
extern s32 D_800A9950;
extern s8 D_80146574[];
extern s32 D_801595F8[2];
extern u8 D_8016B599;
extern u16 D_8016B650;
extern s32 D_8016B930[2];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800173C0 */
void func_800173C0(s32);
#endif
void func_800DFED0(s16, s16);
void func_80111F18(void);
s32 func_80117438(s32, s32);
s32 func_8012E040(s32);
s32 func_80138E30(s32 *, s32);
void func_80138E80(s32 *, s32, s32);

s32 func_80116AC4(void) {
    s32 *timer;
    s32 *round;
    s32 n;
    s32 sec;
    s32 min;
    s32 left;

    func_80138E30(D_801595F8, 0x1E);
    timer = D_8016B930;
    if (func_80138E30(timer, 0x1E) != 0) {
        func_80111F18();
        if ((D_800A9950 & 0x200) && *timer >= 10) {
            n = 0x1F4;
            if (!(D_80097EC0 & 0x400000) || !(D_8016B650 & 0x400)) {
                if (D_80097EC0 & 0x400000) {
                    D_8016B650 |= 0x400;
                    n = 0xFA;
                }
                if (func_8012E040(n) != 0) {
                    D_8016B650 |= 0x30;
                }
            }
        }
    }
    if (D_8009FDEC[0x80] == 0) {
        round = D_8016B930;
        if (*round == 10000) {
            func_80138E80(round, 10000, 0);
        }
        timer = D_801595F8;
        if (*timer == 60) {
            func_80138E80(timer, 0, 0);
        }
        func_800DFED0(timer[1], *timer);
        return 0;
    }
    if (D_800A9950 & 0x80000) {
        left = D_80146574[D_8009FDEC[0x80]] - D_8016B930[0];
        min = left - 1;
        sec = 60 - D_8016B930[1];
        if (sec == 60) {
            sec = 0;
            min = left;
        }
        func_800DFED0(sec, min);
    } else {
        func_800DFED0(D_8016B930[1], D_8016B930[0]);
    }
    if (D_8016B930[0] == D_80146574[D_8009FDEC[0x80]]) {
        if (D_80097EC0 & 0x02000000) {
            D_8016B599 |= 0x10;
            return 1;
        }
        func_800173C0(1);
        return func_80117438(0x8000, 0);
    }
    return 0;
}
