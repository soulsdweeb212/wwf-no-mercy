#include "common.h"

typedef struct St {
    u8 pad0[0x60];
    f32 unk60;
    u8 pad64[0x80 - 0x64];
    u8 unk80;
} St;
typedef struct W {
    u8 pad0[0x60];
    s32 unk60;
    u8 pad64[0x82 - 0x64];
    u16 unk82;
    u8 pad84[0xE9 - 0x84];
    u8 unkE9;
} W;
extern s32 D_800A9950;
extern St *D_8015A6F0;
extern W *D_8016B8E8;
extern W *D_80159618;
extern s8 D_8016B9E0;
extern s16 D_80145548[];
extern f64 D_8014EF48;
s32 func_800F0E0C(s32, s32);
s32 func_800F4B30(void);
s32 func_800FBEB4(void);
void func_800FCEB4(s32);
s32 func_8012E040(s32);

void func_800F473C(void) {
    if ((D_800A9950 & 0x400) && (D_8016B8E8->unkE9 & 0x10)) {
        func_800FCEB4(0x21);
        return;
    }
    if (func_800F4B30()) {
        return;
    }
    if (D_8016B8E8->unk60 == D_80159618->unk60) {
        if (D_8015A6F0->unk60 < D_8014EF48) {
            if (func_8012E040(0x12C)) {
                func_800FCEB4(6);
                return;
            }
            if ((D_8016B8E8->unk82 & 2) && (D_8015A6F0->unk80 & 0x20) && func_800FBEB4()) {
                func_800FCEB4(0x3C);
                return;
            }
            if (func_8012E040(0x12C)) {
                if (func_8012E040(D_80145548[D_8016B9E0]) && !(s8)func_800F0E0C(0x21, 10) && !(s8)func_800F0E0C(0x22, 10)) {
                    func_800FCEB4(0x23);
                    return;
                }
                if (!(s8)func_800F0E0C(0x23, 10) && !(s8)func_800F0E0C(0x24, 10)) {
                    func_800FCEB4(0x21);
                    return;
                }
            }
            if (func_8012E040(0x96)) {
                func_800FCEB4(0x38);
            }
        } else {
            if (func_8012E040(D_80145548[D_8016B9E0]) && !(s8)func_800F0E0C(0x21, 10) && !(s8)func_800F0E0C(0x22, 10)) {
                func_800FCEB4(0x23);
                return;
            }
            if (func_8012E040(0x96)) {
                func_800FCEB4(0x38);
                return;
            }
            if (!(s8)func_800F0E0C(0x23, 10) && !(s8)func_800F0E0C(0x24, 10)) {
                func_800FCEB4(0x21);
            }
        }
    } else {
        if (func_8012E040(D_80145548[D_8016B9E0]) && !(s8)func_800F0E0C(0x21, 10) && !(s8)func_800F0E0C(0x22, 10)) {
            func_800FCEB4(0x23);
            return;
        }
        if (D_8016B8E8->unkE9 & 0x10) {
            func_800FCEB4(0x21);
        }
    }
}
