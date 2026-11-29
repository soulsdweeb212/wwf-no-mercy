#include "common.h"

typedef struct C {
    s32 unk0;
    s32 unk4;
    char pad8[4];
    u16 unkC;
    char padE[5];
    u8 unk13;
    char pad14[4];
    s32 unk18;
    char pad1C[8];
    s32 unk24;
    char pad28[0x20];
    s32 unk48;
    char pad4C[0x14];
    f32 unk60;
} C;
typedef struct D {
    char pad0[0xEE];
    u8 unkEE;
    char padEF[0x1D];
    s32 unk10C;
} D;
extern f64 D_8014FD78;
extern f64 D_8014FD80;
extern D *D_80159618;
extern C *D_8015A6F0;
extern D *D_8016B8E8;
void func_800FCEB4(s32);
s32 func_8012E0DC(s32);
s32 func_8012E294(s32, s32);

void func_80100174(void) {
    switch (D_8015A6F0->unk4) {
        case 0:
            if (D_8015A6F0->unk48 != 3) {
                func_800FCEB4(0);
            }
            if (func_8012E0DC(func_8012E294(D_8016B8E8->unk10C, D_80159618->unk10C)) > 0x700) {
                D_8015A6F0->unk4++;
            }
            break;
        case 1:
            switch (D_8015A6F0->unk0) {
                case 17:
                    if (D_8015A6F0->unk60 < D_8014FD78) {
                        D_8015A6F0->unk18 = 15;
                        D_8015A6F0->unk4++;
                    }
                    break;
                case 16:
                case 18:
                    if (D_8015A6F0->unk60 < D_8014FD80) {
                        D_8015A6F0->unk18 = 3;
                        D_8015A6F0->unk4++;
                    }
                    break;
            }
            if (D_8015A6F0->unk48 != 3) {
                func_800FCEB4(0);
            }
            break;
        case 2:
            if (--D_8015A6F0->unk18 > 0) {
                if (D_8015A6F0->unk0 == 18 && (D_8016B8E8->unkEE & 4)) {
                    D_8015A6F0->unk13 = 0x50;
                } else {
                    D_8015A6F0->unkC = 0x8000;
                }
            }
            if (D_8015A6F0->unk24 != 1) {
                if (D_8015A6F0->unk24 == 11) {
                    D_8015A6F0->unk4++;
                } else {
                    func_800FCEB4(0);
                }
            }
            break;
        case 3:
            if (D_8015A6F0->unk24 == 11) {
                if (--D_8015A6F0->unk18 > 0) {
                    D_8015A6F0->unkC = 0x8000;
                }
            } else {
                func_800FCEB4(0);
            }
            break;
    }
}
