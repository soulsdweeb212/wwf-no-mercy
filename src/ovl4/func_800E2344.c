#include "common.h"

extern s16 D_801594D2;
extern s16 D_80144CB0;
extern char D_80158EC0[][0x14];
extern s16 D_8016B920[];
extern u32 D_80097EC0;
extern s32 D_800A5FB8[];
extern s16 D_80159074;
extern s8 D_800A98C0;
extern s16 D_800A8968;
extern f32 D_80159018;
extern f32 D_8015901C;
extern s16 D_80158EA0;
extern f64 D_8014E258;
extern s8 D_800A10CC[];

void func_800E2230(void *, s32);
s32 func_80116130(void);
s32 func_800EE594(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80011AE8, func_800ED8F8 and func_801161E8 */
s32 func_800ED8F8(u16);
s32 func_80011AE8(s16);
s8 func_801161E8(u16);
#endif
void func_800E28C0(void);
void func_800E30D8(void);
void func_800E38A4(s16, u16 *);
void func_800E4B60(s16, u16 *);
f32 func_8000567C(f32);

void func_800E2344(s16 arg0) {
    u16 sp10[4];
    u16 cnt;
    u32 i;
    s32 a1;
    s32 t;
    f64 k;

    cnt = 4;
    if (D_801594D2 == -1) {
        D_801594D2 = 0;
        D_80144CB0 = 0;
    } else {
        D_80144CB0 = 1;
        for (i = 0; i < 4; i++) {
            sp10[i] = i;
            if (D_8016B920[i] >= 0) {
                func_800E2230(D_80158EC0[i], i);
            }
        }
        a1 = func_80116130();
        cnt = 0;
        for (i = 0; i < 4; i++) {
            if (D_8016B920[i] >= 0 && (((a1 & 0xFFFF) >> i) & 1)) {
                sp10[cnt] = i;
                cnt++;
            }
        }
        if ((D_80097EC0 & 0x1C00000) && (D_800A5FB8[0x74 / 4] == 1 || D_800A5FB8[0x78 / 4] == 1 || D_800A5FB8[0x7C / 4] == 1)) {
            a1 = func_800EE594();
            cnt = 0;
            for (i = 0; i < 4; i++) {
                if (D_8016B920[i] >= 0 && (((a1 & 0xFFFF) >> i) & 1)) {
                    sp10[cnt] = i;
                    cnt++;
                }
            }
        }
        for (i = 0; i < cnt; i++) {
            if ((((a1 & 0xFFFF) >> sp10[i]) & 1) && (((a1 & 0xFFFF) >> func_800ED8F8(sp10[i])) & 1)) {
                t = func_80011AE8(sp10[i]);
                if ((D_801594D2 == 0) & ((u16)t != 0)) {
                    if ((u16)(t - 8) >= 4) {
                        D_801594D2 = t + 0x13;
                        D_801594D2 = (t + 0x13) | ((sp10[i] + 1) << 8);
                    }
                }
                D_800A10CC[sp10[i]] = func_801161E8(sp10[i]);
            }
        }
    }
    if (arg0 == 0) {
        if (D_80144CB0 != 0) {
            if (((((D_80159074 != 0 && D_800A98C0 == 0) || cnt >= 3) && !(D_80097EC0 & 0x10000) && (D_801594D2 & 0x3F) < 0x20)) || (D_80097EC0 & 0x80000)) {
                if (D_800A8968 < 0xA || D_800A8968 == 0x16) {
                    func_800E28C0();
                } else {
                    func_800E30D8();
                }
                D_801594D2 = 0;
                D_80159018 = 0.0f;
                D_80158EA0 = 0;
            } else if ((D_801594D2 & 0x3F) < 0x14 || !(D_801594D2 & 0x700) || (D_80097EC0 & 0x10000)) {
                func_800E38A4(D_801594D2, sp10);
                D_80159018 = 0.0f;
                D_80158EA0 = 0;
            } else {
                if (D_80158EA0 == 0) {
                    D_801594D2 = D_801594D2 | 0x40;
                }
                func_800E4B60(D_801594D2, sp10);
                D_801594D2 = 0;
                D_80158EA0 = 1;
            }
        } else {
            D_80159018 = 0.0f;
        }
        if (D_80159018 != D_8015901C) {
            k = D_8014E258;
            D_8015901C = D_8015901C + (D_80159018 - D_8015901C) * k;
            if (func_8000567C(D_8015901C) < k) {
                D_8015901C = 0.0f;
            }
        }
    }
}
