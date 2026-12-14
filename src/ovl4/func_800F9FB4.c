#include "common.h"

typedef struct WSub {
    u8 pad0[0x3C];
    u16 unk3C;
} WSub;
typedef struct W {
    u8 pad0[0x82];
    u16 unk82;
    u8 pad84[0x9E - 0x84];
    s16 unk9E;
    u8 padA0[0xB0 - 0xA0];
    s16 unkB0;
    u8 padB2[0xEE - 0xB2];
    u8 unkEE;
    u8 padEF[0x2E4 - 0xEF];
    SLOT_OF(WSub) unk2E4;
} W;
typedef struct Ctl {
    u8 pad0[0x2444];
    s32 unk2444;
} Ctl;
typedef struct St {
    u8 pad0[0x20];
    s32 unk20;
    u8 pad24[0x48 - 0x24];
    s32 unk48;
    s16 unk4C;
    u8 pad4E[0x68 - 0x4E];
    f32 unk68;
    u8 pad6C[0x88 - 0x6C];
    SLOT_OF(Ctl) unk88;
} St;
extern St *D_8015A6F0;
extern W *D_8016B8E8;
extern s8 D_80159510;
extern s8 D_80159624;
extern f64 D_8014F2F0;
void func_800FA5E0(s16);
void func_800FA7C8(s16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FA920 */
void func_800FA920(s16);
#endif
void func_800FCEB4(s32);
s32 func_8012DFF4(void);
s32 func_8012E040(s32);

void func_800F9FB4(void) {
    s32 pick;

    if (func_8012E040(D_8015A6F0->unk20)) {
        if (D_8015A6F0->unk4C >= 100) {
            if (func_8012E040(400)) {
                pick = D_80159624;
            } else {
                pick = func_8012DFF4() % 3;
            }
        }
        if (D_8015A6F0->unk4C < 100) {
            if (func_8012E040(400)) {
                pick = D_80159510;
            } else {
                pick = func_8012DFF4() % 3;
            }
        }
        if (D_8016B8E8->unk82 & 4) {
            if (pick == 2) {
                switch (func_8012DFF4() % 2) {
                case 1:
                    pick = 1;
                    break;
                case 0:
                    pick = 0;
                    break;
                }
            }
        }
        if (D_8016B8E8->unkEE & 4) {
            if (D_8016B8E8->unkB0 > 300 && pick == 2 && (SLOT_PTR(WSub, D_8016B8E8->unk2E4)->unk3C & 0x200) &&
                func_8012E040((SLOT_PTR(Ctl, D_8015A6F0->unk88)->unk2444 & 0x8000) ? 0x1C2 : 200)) {
                func_800FCEB4(0x41);
            } else if (D_8015A6F0->unk68 > D_8014F2F0) {
                func_800FCEB4(0x30);
            } else if (D_8015A6F0->unk48 == 0x13) {
                func_800FCEB4(0x37);
            } else if (func_8012E040(0)) {
                func_800FCEB4(1);
            } else {
                func_800FCEB4(2);
            }
        } else {
            switch (pick) {
            case 0:
                func_800FA5E0(D_8016B8E8->unk9E);
                break;
            case 1:
                func_800FA7C8(D_8016B8E8->unk9E);
                break;
            case 2:
                func_800FA920(D_8016B8E8->unk9E);
                break;
            }
        }
    }
}
