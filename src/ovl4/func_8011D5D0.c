#include "common.h"

typedef struct P {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x84];
    s16 unkA0;
    char padA2[0x36];
    u16 unkD8;
    char padDA[0xF];
    u8 unkE9;
    char padEA[7];
    u8 unkF1;
    char padF2[0x266];
} P;
extern P D_80159990[];
extern s32 D_80097EC0;
extern s32 D_800AA050[];
extern u16 D_801465C0[];
extern s32 D_80159628;
extern u8 D_8016B599;
extern u16 D_8016B650;
extern s32 D_8016B930[2];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(P *, s32);
#endif
s32 func_800EE064(s32);

s32 func_8011D5D0(s32 arg0, s32 arg1) {
    s32 cond;
    s32 ok;
    s32 time;

    if (func_800EE064(arg0) != 0) {
        return 0;
    }
    if (D_8016B599 & 0x40) {
        return 0;
    }
    if (D_80159990[arg0].unkA0 != -1) {
        return 0;
    }
    if (D_80159990[arg0].unkE9 & 2) {
        if (D_80097EC0 & 0x20000) {
            cond = D_800AA050[11];
        } else {
            cond = D_800AA050[arg1 + 10];
        }
        ok = 0;
        if (D_8016B650 & D_801465C0[arg1]) {
            if (cond == 0) {
                ok = 1;
            } else if (cond & 0x100) {
                time = D_8016B930[0] * 60 + D_8016B930[1];
                ok = time >= (cond & 0xFF);
            } else if (cond & 0x200) {
                ok = D_80159628 == (cond & 0xFF);
            }
        }
        if (ok != 0) {
            D_8016B650 &= ~D_801465C0[arg1];
            D_80159990[arg0].unkA0 = D_80159990[arg1].unkD8;
            D_80159990[arg1].unkF1 |= 8;
            func_800EB6D4(&D_80159990[arg0], 0xA3);
            D_80159990[arg0].unk18 = 13;
            return 1;
        }
    }
    return 0;
}
