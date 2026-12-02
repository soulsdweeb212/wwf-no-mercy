#include "common.h"

typedef struct {
    u8 pad0[0x8C];
    u16 unk8C;
    u8 pad8E[0x9E - 0x8E];
    s16 unk9E;
    u8 padA0[0xEE - 0xA0];
    u8 unkEE;
} B;
typedef struct {
    u8 pad0[0x50];
    s16 unk50;
    u8 pad52[0x82 - 0x52];
    u16 unk82;
} D;
typedef struct {
    u8 pad0[0x14];
    s32 unk14;
} C;

s32 func_800F8C04(void);
void func_800F8F48(void);
s32 func_800F9288(void);
void func_800FCEB4(s32);
s32 func_8012E040(s32);
extern s32 D_80097EC0;
extern s16 D_80145808[];
extern u16 D_80145814[];
extern C *D_80159618;
extern D *D_8015A6F0;
extern s8 D_8016B718[];
extern B *D_8016B8E8;
extern s8 D_8016B93C;
extern s8 D_8016B9CE;

void func_800F89D0(void) {
    s32 chance;

    if ((D_8016B8E8->unk8C & 4) && !(D_80097EC0 & 0x100000) && func_800F9288()) {
        return;
    }
    if (!(D_8016B8E8->unkEE & 4)) {
        if (D_8015A6F0->unk50 >= 0x3D || D_80159618->unk14 == 0x2E) {
            chance = (s16)D_80145814[D_8016B9CE];
            if (D_8016B718[D_8016B8E8->unk9E] != 0) {
                chance /= 2;
            }
            if (func_8012E040(chance)) {
                if ((D_80097EC0 & 0x1000) && (D_8015A6F0->unk82 & 1) && func_8012E040(0x32)) {
                    func_800FCEB4(0x71);
                    return;
                }
                func_800FCEB4(0x31);
                return;
            }
        }
    }
    if (D_80159618->unk14 == 0x2E && !(D_80097EC0 & 0x100000) && !(D_8016B8E8->unkEE & 4) &&
        func_8012E040(D_80145808[D_8016B93C])) {
        func_800FCEB4(0x37);
        return;
    }
    if ((D_8015A6F0->unk82 & 1) && D_8016B718[D_8016B8E8->unk9E] != 0 && func_800F8C04()) {
        return;
    }
    if (D_8016B8E8->unkEE & 2) {
        func_800FCEB4(0x32);
        return;
    }
    func_800F8F48();
}
