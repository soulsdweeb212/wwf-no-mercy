#include "common.h"

#ifdef TARGET_PC
/* PC: a row of D_8013046C is port_decls.h's SceneRow, 0x30 bytes, and this file steps from row to row. */
typedef SceneRow Evt;
#else
typedef struct {
    u8 unk0;
    s8 unk1;
    u8 pad2[4];
    u16 unk6;
    u8 pad8[0x14];
} Evt;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD5A4_ovl1 */
void func_800DD5A4_ovl1(s32, s32, s32, s32, s32);
#endif
void func_800E1FE0_ovl1(s32, s32);
void func_800E61FC_ovl1(s32, s32, s32, s32, s32, s32);
s32 func_80106E20_ovl2(void);
void func_80118094_ovl2(s32);
void func_801181EC_ovl2(s32, Evt *);
void func_801182BC_ovl2(s32);
void func_80118324_ovl2(s32, s32, s32);
void func_8011DC30_ovl2(s32);
extern s32 D_800F295C;
extern s32 D_801056D0;
extern u16 D_8012FAF4[];
extern u16 D_8012FB7C[];
extern s32 D_8014B6A0;
extern s32 D_8014B6A8;
extern s16 D_8014B728;
extern s16 D_8014B72A;
extern s16 D_8014B72E;
extern s32 D_8015C8D8;
extern s16 D_8015C8E0;
extern s32 D_8015C8E4;
extern s32 D_8015CCC8;
extern s32 D_8015CCE0;
extern s32 D_8015CCE8;
extern s32 D_8015CD10;
extern Evt *D_8016CDB8;

/* func_80118390_ovl2 - name: updateSceneEvents()
 *
 * Runs the opening's per-frame events: music and sounds at the frames the tables D_8012FAF4 and D_8012FB7C name, the
 * scene's caption (func_800DD5A4_ovl1 with the key 0xF511) and the switch to the next scene.
 */
void func_80118390_ovl2(void) {
    s32 n = (D_8015CCE0 - D_8015CD10) / 2;
    s32 r = -1;
    s32 y;

    if (D_8015C8E0 < 10) {
        func_800E61FC_ovl1(-1, 0, 0x3E8, 0, 0xFF, 0x80);
    } else if (D_8015C8E0 < 20) {
        func_800E61FC_ovl1(-1, 0, 0x1F4, -0x1F4, 0xFF, 0x60);
    } else {
        func_800E61FC_ovl1(-1, 0, 0x12C, 0, 0xFF, 0xC0);
    }
    if (D_8014B6A8 == D_8014B6A0) {
        func_801181EC_ovl2(n, D_8016CDB8);
    }
    func_801181EC_ovl2(-3, D_8016CDB8 + 1);
    D_8015CCC8 = n;
    switch (D_8016CDB8->unk0) {
    case 0x0:
        switch (D_8016CDB8->unk1) {
        case 0:
            D_8014B728 = 0;
            D_8015CCE8 = D_8015CD10;
            break;
        case 3:
            D_8014B728 = -1;
            D_8015CCE8 = D_8015CD10;
            if (D_8015C8D8 < 2 && n >= D_8012FAF4[D_8015C8D8 * 2]) {
                func_801182BC_ovl2(D_8012FAF4[D_8015C8D8 * 2 + 1]);
                if (D_8015C8D8 == 0) {
                    D_801056D0 = 0xFF;
                    D_8014B72A = 8;
                }
                D_8015C8D8++;
            }
            break;
        case 4:
            D_8014B728 = 0;
            if (D_8015C8D8 == 0) {
                D_801056D0 = 0xFF;
                D_8014B72A = 8;
                func_801182BC_ovl2(0x414);
                D_8015C8D8++;
            }
            break;
        case 5:
            if (D_8015C8D8 < 3 && n >= D_8012FB7C[D_8015C8D8 * 2]) {
                func_801182BC_ovl2(D_8012FB7C[D_8015C8D8 * 2 + 1]);
                D_8015C8D8++;
            }
            if (D_8015C8D8 == 3 && n >= 0xC2) {
                D_8014B728 = 1;
                D_8015CCE8 = D_8015CD10 + 0xC2;
                D_8015C8D8++;
            }
            break;
        }
        break;
    case 0x1:
        switch (D_8016CDB8->unk1) {
        case 2:
        case 3:
            switch (D_8015C8D8) {
            case 0:
                if (n >= 0xF) {
                    func_801182BC_ovl2(0x41E);
                    D_8015C8D8++;
                }
                break;
            case 1:
                if (n >= 0x1E) {
                    func_801182BC_ovl2(0x415);
                    func_800E1FE0_ovl1(0, D_8016CDB8->unk6 + 1);
                    D_800F295C = 0xA0;
                    D_8015C8D8++;
                }
                break;
            case 2:
                if (n >= 0x26) {
                    D_800F295C = 0;
                    D_8015C8D8++;
                }
                break;
            default:
                func_80118324_ovl2(D_8016CDB8->unk1 - 2, n - 0x26, 3);
                break;
            }
            break;
        case 1:
            if (D_8015C8D8 == 0) {
                func_801182BC_ovl2(0x41D);
                D_8015C8D8++;
            }
            break;
        }
        break;
    case 0x4:
        if (D_8016CDB8->unk1 != 0) {
            switch (D_8015C8D8) {
            case 0:
                func_801182BC_ovl2(0x41D);
                D_8015C8D8++;
                break;
            case 1:
                if (n >= 5) {
                    func_8011DC30_ovl2(0);
                    D_8015C8D8++;
                }
                break;
            case 2:
                if (n >= 0xF) {
                    func_801182BC_ovl2(0x41E);
                    D_8015C8D8++;
                }
                break;
            case 3:
                if (n >= 0x1E) {
                    func_801182BC_ovl2(0x415);
                    D_8015C8D8++;
                }
                break;
            default:
                func_80118324_ovl2(2, n - 0x26, 4);
                break;
            }
        }
        break;
    case 0xA:
        if (D_8015C8D8 == 0 && n >= 0x2D) {
            func_801182BC_ovl2(0x415);
            D_8015C8D8++;
        }
        break;
    case 0x9:
        if (D_8015C8D8 == 0) {
            func_8011DC30_ovl2(D_8016CDB8->unk1);
            D_8015C8D8++;
        }
        break;
    case 0x17:
        if (D_8015C8D8 == 0 && n >= 0x14) {
            func_800E1FE0_ovl1(0, D_8016CDB8->unk6 + 1);
            D_8015C8D8++;
        }
        break;
    case 0x19:
    case 0x27:
        if (D_8016CDB8->unk1 == 2) {
            if (D_8015C8D8 == 0) {
                func_801182BC_ovl2((D_8016CDB8->unk0 == 0x19) ? 0x414 : 0x415);
                D_8015C8D8++;
            } else {
                func_80118324_ovl2((D_8016CDB8->unk0 == 0x19) ? 3 : 4, n, 1);
            }
        }
        break;
    case 0x1C:
        if (D_8016CDB8->unk1 == 2) {
            if (D_8015C8D8 == 0) {
                func_801182BC_ovl2(0x418);
                D_8015C8D8++;
            }
        }
        break;
    case 0x1D:
        if (D_8015C8D8 == 0 && n >= 0x14) {
            func_8011DC30_ovl2(0);
            D_8015C8D8++;
        }
        break;
    case 0x2B:
        if (D_8016CDB8->unk1 == 2) {
            if (D_8015C8D8 == 0) {
                func_801182BC_ovl2(0x414);
                D_8015C8D8++;
            }
        }
        break;
    case 0x2E:
        if (D_8015C8D8 < 3 && n >= (D_8015C8D8 + 1) * 10) {
            if (D_8015C8D8 == 2) {
                D_800F295C = 0x80;
            }
            D_8015C8D8++;
            func_800E1FE0_ovl1(0, D_8016CDB8->unk6 + D_8015C8D8);
        }
        break;
    case 0x34:
        if (D_8015C8D8 == 0 && n >= 0xF) {
            func_800E1FE0_ovl1(0, D_8016CDB8->unk6 + 1);
            D_8015C8D8++;
        }
        break;
    case 0x81:
        if (D_8016CDB8->unk1 != 0) {
            D_8014B728 = 2;
            if (n < 0x28) {
                y = (0x14 - n % 0x14) * 0x30;
            } else if (n < 0x32) {
                y = (n - 0x28) * 0x18;
            } else {
                y = 0xF0;
            }
            func_800DD5A4_ovl1(0xF511, y, 0x78, 0x30, 0x801);
        } else {
            D_8014B728 = 0;
            D_8014B72E++;
        }
        break;
    case 0x82:
        D_8015C8E4 = 1;
        if (D_8016CDB8->unk1 == 0) {
            D_8015CCE8 = D_8015CD10;
        }
        switch (func_80106E20_ovl2()) {
        case 1:
            if (D_8014B72E < 10) {
                D_8014B72E++;
            }
            break;
        case -1:
            D_8014B6A0++;
            break;
        default:
            if (D_8014B72E != 0) {
                D_8014B72E--;
            }
            break;
        }
        break;
    case 0x83:
        D_8014B728 = -2;
        break;
    case 0x84:
        if (D_8015C8D8 == 0 && n >= 0xDC) {
            func_801182BC_ovl2(0x420);
            D_8015C8D8++;
        }
        break;
    }
    if (r != 0) {
        func_80118094_ovl2(r);
    }
}
