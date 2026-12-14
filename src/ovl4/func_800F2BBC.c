#include "common.h"

typedef struct Pl {
    char p0[0x82]; u16 u82; char p84[0x12]; u16 u96; char p98[6]; s16 u9E; char pA0[0x49]; u8 uE9; char pEA[4]; u8 uEE;
    char pEF[0x358 - 0xEF];
} Pl;
typedef struct Q { char p0[8]; s32 u8; char pC[0xDD]; u8 uE9; char pEA[4]; u8 uEE; } Q;
typedef struct R { char p0[0x20]; s32 u20; char p24[0x24]; s32 u48; char p4C[0x14]; f32 u60; } R;
extern Pl *D_8016B8E8, *D_8016B8EC;
extern Q *D_80159618;
extern R *D_8015A6F0;
extern s32 D_80097EC0, D_800A9950, D_8016B594;
#ifdef TARGET_PC
/* PC: D_800A9462 is inside the object at D_800A945C. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_800A945C[];
extern s8 D_8016B9E0, D_8016B9E1, D_8016B9CE;
#define D_800A9462 (*(s8 *)(D_800A945C + 0x6))
#else
extern s8 D_800A9462, D_8016B9E0, D_8016B9E1, D_8016B9CE;
#endif
extern s16 D_8014526C[], D_80145278[], D_801453F4[], D_80145400[], D_8014540C[], D_80145414[], D_801453E0[];
extern f64 D_8014EE40, D_8014EE48, D_8014EE78;
s32 func_800F4B30();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 and func_8012E040 */
s32 func_8012E040();
void func_800FCEB4();
#endif
void func_800FCFA4();
s8 func_800F0E0C();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800F0E78 */
s32 func_800F0E78();
#endif
s32 func_800F7AAC();
s32 func_800F64AC();
s32 func_800F6B20();
s32 func_800FABB4();
s32 func_800FADC8();

void func_800F2BBC(void) {
    s32 s2, s0, s1;
    s32 cnt, i, m;
    Pl *e;
    if (func_800F4B30()) return;
    if (!(D_8016B8E8->uE9 & 0x10) && !(D_80159618->uE9 & 0x10)) {
        if (D_8016B8E8->u96 & 0xC0) {
            if (func_8012E040(0x1F4)) func_800FCEB4(0x29);
            else func_800FCEB4(0x20);
            return;
        }
        func_800FCEB4(0x24);
        return;
    }
    if (D_80097EC0 & 0x2000) {
        e = D_8016B8EC;
        cnt = 0;
        for (i = 0; i < 4; i++, e++) {
            if (i != D_8016B8E8->u9E) {
                m = e->u82 & 4;
                cnt += m != 0;
            }
        }
        if (cnt == 3) {
            if (!func_800F0E0C(0x21, 0xA) && !func_800F0E0C(0x22, 0xA)) {
                func_800FCEB4(0x24);
                return;
            }
        }
    }
    if (D_800A9950 & 0x4000) s2 = D_80145400[D_8016B9E0] + 0x96;
    else s2 = D_80145400[D_8016B9E0];
    s0 = D_801453F4[D_8016B9E0];
    if (D_8016B8E8->uEE & 4) {
        s2 = (s32)(s2 * D_8014EE40);
        s0 = (s32)(s0 * D_8014EE40);
    }
    if (D_80159618->uEE & 4) {
        s2 = (s32)(s2 * D_8014EE48);
        s0 = (s32)(s0 * D_8014EE48);
    }
    if (D_8015A6F0->u48 == 0x26) {
        if (func_800F7AAC()) return;
    }
    if (func_800F0E78(D_8016B8E8->u9E, 0xD, 0xA, 1) && !(D_80159618->uEE & 4)) {
        func_800FCEB4(0x24);
        return;
    }
    s1 = func_800F64AC();
    if (func_8012E040(D_8015A6F0->u20)) {
        switch (D_8015A6F0->u48) {
        case 15:
            if (s1) s0 += 0xC8;
            if (func_8012E040(s0)) {
                if (func_800FABB4(D_8016B8E8->u9E)) return;
            }
            break;
        case 16: case 19:
            if (s1) s0 += 0x12C;
            if (func_8012E040(s0)) {
                if (func_800FADC8(D_8016B8E8->u9E)) return;
            }
            break;
        case 17: case 18:
            if (s1) s0 += 0xC8;
            s0 /= 2;
            s2 /= 2;
            break;
        case 11:
            s0 = 0;
            if (D_80159618->u8 == D_8016B8E8->u9E) {
                s2 = 0;
                if (D_8015A6F0->u60 < D_8014EE78) {
                    if (func_8012E040(D_8014540C[D_8016B9E1])) {
                        func_800FCEB4(0x2C);
                        return;
                    }
                }
            } else {
                s2 = 0;
            }
            break;
        default:
            if (s1) s0 += 0xC8;
            s0 /= 2;
            break;
        }
        if (func_8012E040(s0)) {
            if (func_8012E040(0x12C) && func_800F6B20(2)) return;
            if (func_800FADC8(D_8016B8E8->u9E)) return;
        }
        switch (D_800A9462) {
        case 1:
            cnt = D_8014526C[D_8016B9E0];
            s2 &= -(D_8016B594 - cnt > 0);
            break;
        case 2:
            cnt = D_80145278[D_8016B9E0];
            s2 &= -(D_8016B594 - cnt > 0);
            break;
        }
        if (func_8012E040(s2)) {
            if (!func_800F0E0C(0x21, 0xA) && !func_800F0E0C(0x22, 0xA)) {
                func_800FCEB4(0x24);
                return;
            }
        }
    }
    if (func_8012E040(D_80145414[D_8016B9CE]) && !(D_8016B8E8->uEE & 2)) {
        func_800FCEB4(0x31);
    } else {
        func_800FCFA4(D_801453E0);
    }
}
