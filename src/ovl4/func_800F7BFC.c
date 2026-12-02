#include "common.h"

typedef struct { u8 p0[8]; s32 f8; u8 p1[8]; s32 f14; s32 f18; u8 p2[0xB0]; s16 fCC; u8 p3[0x26]; u8 fF4; } C;
typedef struct { u8 p0[0x20]; s32 f20; u8 p1[0x3C]; f32 f60; u8 p2[8]; f32 f6C[1]; } A;
typedef struct { u8 p0[0x82]; u16 f82; u8 p1[0x1A]; s16 f9E; u8 p2[0x49]; u8 fE9; } B;
extern s16 D_80145784[], D_8014578C[];
extern f64 D_8014F1D0, D_8014F1D8;
extern C *D_80159618;
extern A *D_8015A6F0;
extern B *D_8016B8E8;
extern s8 D_8016B590, D_8016B9CE;
extern s32 func_8012E040(s32);
extern void func_800FCEB4(s32);

void func_800F7BFC(void) {
    s32 v;
    s32 a2;
    if (D_80159618->f8 == D_8016B8E8->f9E) {
        if (func_8012E040(D_8015A6F0->f20)) {
            if (D_8014F1D0 < D_8015A6F0->f60) {
                if (func_8012E040(D_80145784[D_8016B9CE])) {
                    func_800FCEB4(0x31);
                    return;
                }
            } else {
                a2 = (D_80159618->f14 == 10) ? ((D_80159618->fF4 & 0xB) != 0) : 1;
                if (D_8016B8E8->f82 & 2) {
                    v = 0x38;
                } else if (D_8016B8E8->fE9 & 1) {
                    if (func_8012E040(D_8015A6F0->f20)) v = 0x2D;
                    else v = 0x56;
                } else {
                    if (D_80159618->f14 == 10 && (D_8016B8E8->f82 & 1)) {
                        if (D_8015A6F0->f6C[D_80159618->fCC] < D_8014F1D8) {
                            func_800FCEB4(0x39);
                            return;
                        }
                        v = 0x3A;
                        if (D_80159618->f18 != 3) {
                            v = 0x56;
                            if (a2) {
                                if (!func_8012E040(D_8014578C[D_8016B590])) v = 0x56;
                                else v = 0x2F;
                            }
                        }
                    } else {
                        v = 0x56;
                        if (a2) {
                            if (!func_8012E040(D_8014578C[D_8016B590])) v = 0x56;
                            else v = 0x2F;
                        }
                    }
                }
                func_800FCEB4(v);
                return;
            }
        }
        func_800FCEB4(0x37);
    }
}
