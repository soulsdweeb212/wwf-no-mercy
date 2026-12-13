#include "common.h"

typedef struct St {
    u8 pad0[0x20];
    s32 unk20;
    u8 pad24[0x3E - 0x24];
    s16 unk3E;
    u8 pad40[0x60 - 0x40];
    f32 unk60;
    u8 pad64[0x90 - 0x64];
    f32 unk90;
} St;
typedef struct W {
    u8 pad0[0x14];
    s32 unk14;
    u8 pad18[0x60 - 0x18];
    s32 unk60;
    u8 pad64[0x124 - 0x64];
    f32 unk124;
} W;
extern St *D_8015A6F0;
extern W *D_8016B8E8;
extern W *D_80159618;
extern s8 D_8016B590;
extern s8 D_8016B93C;
extern s8 D_80159980;
extern s16 D_801459C0[];
extern s16 D_801459CC[];
extern f32 D_801459D4[];
extern f64 D_8014F7B8, D_8014F7C0, D_8014F7C8, D_8014F7D0, D_8014F7D8;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FBE54 */
s32 func_800FBE54(W *);
#endif
s32 func_800FBE84(W *, W *);
void func_800FCEB4(s32);
s32 func_8012E040(s32);

void func_800FBBC0(void) {
    s32 action;
    s32 base;
    s16 chance;

    if (func_8012E040(D_8015A6F0->unk20)) {
        if (D_8015A6F0->unk60 < D_8014F7B8 && D_80159618->unk14 == 0xCC &&
            func_8012E040(D_801459CC[D_8016B590])) {
            func_800FCEB4(7);
            return;
        }
        base = D_801459C0[D_8016B93C] * D_801459D4[D_80159980];
        chance = base;
        switch (D_80159618->unk14) {
        case 0xC6:
            if (D_8015A6F0->unk3E > 50) {
                chance = base + 300;
            }
            if (D_8015A6F0->unk3E < 20) {
                chance -= 150;
            }
            break;
        case 0xC4:
            chance = base + 300;
            break;
        }
        if (D_8016B8E8->unk60 == D_80159618->unk60) {
            if (func_8012E040(chance) && D_8015A6F0->unk60 < D_8014F7C0) {
                if (D_8015A6F0->unk60 < D_8014F7C8 && D_8015A6F0->unk90 < D_8014F7D0) {
                    func_800FCEB4(0x84);
                    return;
                }
                if (D_8015A6F0->unk3E < 20 || D_8015A6F0->unk3E > 80) {
                    action = 0x7E;
                    if (D_8015A6F0->unk90 > D_8014F7D8) {
                        action = 0x7C;
                        if (!(D_8016B8E8->unk124 < D_80159618->unk124)) {
                            action = 0x7D;
                        }
                    }
                    func_800FCEB4(action);
                    return;
                }
            }
        } else if (D_80159618->unk14 != 0xC4 && D_8016B8E8->unk124 < D_80159618->unk124) {
            if (func_800FBE84(D_8016B8E8, D_80159618)) {
                action = 0x82;
            } else {
                action = 0x7D;
            }
            func_800FCEB4(action);
            return;
        }
    }
    if (!func_800FBE54(D_8016B8E8)) {
        action = 0x7C;
    } else {
        action = 0x81;
    }
    func_800FCEB4(action);
}
