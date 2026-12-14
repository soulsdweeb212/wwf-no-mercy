#include "common.h"

typedef struct Sub2E4 {
    u8 pad0[0x18];
    s8 unk18;
    u8 pad19[0x34 - 0x19];
    s32 unk34;
    s32 unk38;
} Sub2E4;
typedef struct Sub88 {
    u8 pad0[0x2738];
    s32 unk2738;
} Sub88;
typedef struct Actor {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[0x1C - 8];
    s32 unk1C;
    u8 pad20[4];
    s32 unk24;
    u8 pad28[0x48 - 0x28];
    s32 unk48;
    u8 pad4C[0x80 - 0x4C];
    u8 unk80;
    u8 pad81;
    u16 unk82;
    u16 pad84;
    u16 unk86;
    SLOT_OF(Sub88) unk88;
    u8 pad8C[0x9E - 0x8C];
    s16 unk9E;
    u8 padA0[0x2E4 - 0xA0];
    SLOT_OF(Sub2E4) unk2E4;
} Actor;

extern s32 D_80097EC0;
extern f64 D_8014FD60;
extern Actor *D_80159618;
extern s32 D_80159674;
extern Actor *D_8015A6F0;
extern s32 D_8016B580[];
extern s8 D_8016B718[];
extern Actor *D_8016B8E8;
extern s32 D_8016B9C0;

s8 func_800F0E0C(s32, s32);
s8 func_800F847C(s32);
void func_800FCEB4(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FD5FC */
f32 func_800FD5FC(s32, s32 *);
#endif
s32 func_800FFE6C(s32);
s32 func_80102BDC(void);
s32 func_8012E040(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E1E4 */
s32 func_8012E1E4(s32 *, s32 *);
#endif

void func_800FFB98(void) {
    s32 arg;
    u16 buttons;
    s32 idx;

    switch (D_8015A6F0->unk4) {
    case 0:
        if (D_8015A6F0->unk24 != 1) {
            if (D_8015A6F0->unk24 != 0x1C) {
                break;
            }
            return;
        }
        if (D_8015A6F0->unk48 == 0x1D) {
            return;
        }
        if (D_8015A6F0->unk48 == 3) {
            D_8015A6F0->unk4 = 1;
            return;
        }
        func_800FCEB4(0);
        return;
    case 1:
        if (D_8016B8E8->unk82 & 4) {
            func_800FCEB4(0);
            return;
        }
        if (D_8015A6F0->unk82 & 1) {
            if ((D_80159618->unk86 & 0x20) && func_80102BDC()) {
                func_800FCEB4(0x10);
                return;
            }
            if (((D_80097EC0 & 0x1000) || (D_8015A6F0->unk80 & 0x40))
                && (SLOT_PTR(Sub2E4, D_8016B8E8->unk2E4)->unk34 & 0x700000)
                && !func_800F0E0C(0x72, 5)
                && func_800FD5FC(func_8012E1E4(&D_80159674, &D_8016B9C0) / 2, &D_80159674) > D_8014FD60
                && D_8015A6F0->unk1C >= 2) {
                arg = 0x1C2;
                if (!(D_8015A6F0->unk80 & 0x40)) {
                    arg = 0x96;
                    if (SLOT_PTR(Sub2E4, D_8016B8E8->unk2E4)->unk18 == 2) {
                        arg = 0x1C2;
                    }
                }
                if (func_8012E040(arg)) {
                    func_800FCEB4(0x72);
                    return;
                }
            }
            if ((SLOT_PTR(Sub2E4, D_8016B8E8->unk2E4)->unk38 & 0x80000) && func_800F847C(0)) {
                idx = D_8016B8E8->unk9E;
                if (D_8016B718[idx] && D_8016B580[idx] == 0x116) {
                    arg = 1000;
                } else if (SLOT_PTR(Sub88, D_8015A6F0->unk88)->unk2738 & 0x8000) {
                    arg = 400;
                } else {
                    arg = 200;
                }
                if (func_8012E040(arg)) {
                    func_800FCEB4(0x5A);
                    return;
                }
            }
        }
        buttons = D_80159618->unk86;
        if (buttons & 0x20) {
            if (D_8015A6F0->unk82 & 1) {
                if (buttons & 0x40) {
                    func_800FCEB4(func_800FFE6C(1));
                } else {
                    func_800FCEB4(func_800FFE6C(0));
                }
            } else {
                break;
            }
        }
        return;
    default:
        return;
    }
    func_800FCEB4(0);
}
