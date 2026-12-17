#include "common.h"

typedef struct {
    u8 pad0[0x252];
    u16 unk252;
    f32 unk254;
    f32 unk258;
    f32 unk25C;
    s32 unk260;
    s16 unk264;
    s16 unk266;
    s16 unk268;
    u16 unk26A;
    s16 unk26C;
    s16 unk26E;
    u8 pad270[0x39];
    s8 unk2A9;
    u8 pad2AA[0x3E];
    s8 unk2E8;
    u8 pad2E9[9];
    s16 unk2F2;
    s16 unk2F4;
    s16 unk2F6;
    s16 unk2F8;
    s16 unk2FA;
    s16 unk2FC;
    s16 unk2FE;
    s16 unk300;
    u16 unk302;
    u8 pad304[4];
    s32 unk308;
    s16 unk30C;
    u8 pad30E[0xA];
} Obj;

typedef struct {
    u8 unk0[0x2A];
} Unk80106380;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000ADC8 and func_80011A54 */
s32 func_8000ADC8(s16, s32);
s16 func_80011A54(s16);
#endif
void func_80012994(s16, s16, s16);
void func_8001A5C4(s16, Unk80106380 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80024F84 and func_800E609C_ovl1 */
void func_80024F84(s16, s16, s32, s32);
s32 func_800E609C_ovl1(Obj *, s16);
#endif
void func_8010F570_ovl2(s32, s32);
void func_8010F6EC_ovl2(s32);
void func_8010F794_ovl2(s32, Obj *);
void func_8010FCB4_ovl2(s32);
extern s32 D_80104CD8[];
extern s32 D_801056E0;
extern Obj *D_80106128;
extern Unk80106380 D_80106380[];
extern s32 D_80106620[];
extern s32 D_801066DC;

/* func_8010FD18_ovl2 - name: runWrestlerScript(wrestler, arg1, arg2)
 *
 * One frame of a wrestler's part in a scripted screen, by the scene's state D_801056E0 and the wrestler's step
 * D_80106620[wrestler] (inferred).
 *
 * Worth knowing:
 *   - This file declares func_800E609C_ovl1's second parameter s16; its definition takes an int. The value passed,
 *     the wrestler's +0x2F2, is 16 bits either way.
 */
void func_8010FD18_ovl2(s32 arg0, s32 arg1, s32 arg2) {
    Obj *o = &D_80106128[arg0];
    s32 v;
    s32 w;

    func_8010F6EC_ovl2(arg0);
    o->unk268 = arg1;
    o->unk26E = arg2;
    func_8010FCB4_ovl2(arg0);
    switch (D_801056E0) {
    case -4:
        o->unk300 = 2;
        switch (D_80106620[arg0]) {
        case 6:
            if (D_80106620[arg0] == D_801066DC) {
                switch (o->unk2A9 - 1) {
                case 0x1B:
                    v = 0x3200;
                    break;
                case 0x1D:
                    v = 0x3201;
                    break;
                default:
                    v = func_8000ADC8(o->unk264, 0x7F);
                    break;
                }
                if (o->unk2FE != (v & 0xFFFF)) {
                    o->unk2FE = v;
                } else if (o->unk2F6 >= o->unk2FA) {
                    func_8010F570_ovl2(arg0, 0);
                    o->unk2FE = -9;
                    o->unk300 = 0;
                    D_80106620[arg0]++;
                }
            } else {
                o->unk2FE = -5;
            }
            break;
        case 3:
        case 4:
        case 8:
            if (D_80106620[arg0] == D_801066DC) {
                if (o->unk2A9 - 1 == 0x1D) {
                    v = 0x3202;
                } else {
                    v = func_8000ADC8(o->unk264, 0x80);
                }
                o->unk2FE = v;
            }
            break;
        case 0:
        case 1:
        case 2:
        case 7:
            o->unk2FE = -5;
            break;
        case 5:
            break;
        }
        break;
    case -10:
        func_8010F794_ovl2(arg0, o);
        break;
    case -11:
        o->unk300 = 2;
        switch (D_80106620[arg0]) {
        case 4:
            o->unk2FE = 0xE2;
            D_80106620[arg0]++;
            break;
        case 5:
            if (o->unk2F6 >= o->unk2FA) {
                if (o->unk252 & 1) {
                    o->unk300 = 0;
                    o->unk2FE = -8;
                    D_80106620[arg0]++;
                } else {
                    func_8010F570_ovl2(arg0, 0);
                    o->unk2FE = 0xE1;
                    o->unk300 = 0;
                    D_80106620[arg0] = 7;
                }
            }
            break;
        case 6:
            if (o->unk2F6 >= o->unk2FA) {
                func_8010F570_ovl2(arg0, 0);
                o->unk2FE = -9;
                o->unk300 = 0;
                D_80106620[arg0] = 7;
            }
            break;
        case -10:
            o->unk2FE = -5;
            break;
        default:
            o->unk2FE = 0xE1;
            break;
        }
        break;
    case -14:
        o->unk300 = 2;
        switch (D_80104CD8[arg0]) {
        case -3:
        case 0:
            o->unk2FE = -5;
            break;
        case -1:
            o->unk2FE = 0xE2;
            D_80104CD8[arg0] = -2;
            break;
        case -2:
            if (o->unk2F6 >= o->unk2FA) {
                func_8010F570_ovl2(arg0, 0);
                o->unk2FE = -9;
                o->unk300 = 0;
                D_80104CD8[arg0] = -3;
            }
            break;
        default:
            o->unk2FE = D_80104CD8[arg0];
            break;
        }
        break;
    case -9:
    case -8:
    case -5:
    case -3:
        w = D_80104CD8[arg0];
        o->unk300 = 2;
        o->unk2FE = w;
        break;
    }
    if (o->unk2F2 != o->unk2FE) {
        o->unk2F2 = o->unk2FE;
        o->unk2F6 = 0;
        o->unk302 = o->unk2F4;
    }
    if (arg1 >= 0 && o->unk266 >= 0) {
        if (o->unk2FC == 0) {
            if (o->unk308 == 0x80) {
                func_8001A5C4(arg0, &D_80106380[arg0]);
                o->unk2F4 = func_800E609C_ovl1(o, o->unk2F2);
                o->unk2FA = func_80011A54(o->unk2F4);
                if (D_801056E0 == -13 && arg0 != 0) {
                    o->unk2F6 = D_80106128->unk2F6;
                } else {
                    o->unk2F6 = 0;
                }
                o->unk2F8 = o->unk2F6;
                func_80012994(arg0, o->unk2F4, o->unk2F6);
                o->unk30C = 1;
            }
            o->unk308 = 4;
        }
    } else {
        o->unk308 = 0x80;
    }
    if (o->unk2A9 != 0) {
        func_80024F84(arg0, arg0, o->unk2A9 - 1, 0);
    } else {
        func_80024F84(arg0, arg0, -1, 0);
    }
}
