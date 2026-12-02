#include "common.h"

typedef struct Man {
    char pad0[0xEE];
    u8 unkEE;
} Man;
typedef struct Brain {
    char pad0[0x60];
    f32 unk60;
} Brain;

extern f64 D_8014F820;
extern Man *D_80159618;
extern Brain *D_8015A6F0;
extern Man *D_8016B8E8;

void func_800F1EA4(void);
s32 func_800F2428(void);
s32 func_800F2B04(void);
void func_800FCEB4(s32);

void func_800FC5F4(void) {
    if (D_8016B8E8->unkEE & 4) {
        if (D_8014F820 < D_8015A6F0->unk60) {
            func_800FCEB4(0x30);
            return;
        }
        func_800FCEB4(2);
        return;
    }
    if (func_800F2B04() == 0 && (!(D_80159618->unkEE & 4) || func_800F2428() == 0)) {
        func_800F1EA4();
    }
}
