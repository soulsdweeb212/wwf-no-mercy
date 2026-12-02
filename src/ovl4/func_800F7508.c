#include "common.h"

typedef struct Man {
    char pad0[0xEE];
    u8 unkEE;
} Man;
typedef struct Brain {
    char pad0[0x20];
    s32 unk20;
    char pad24[0x3C];
    f32 unk60;
} Brain;

extern s32 D_801456F4[];
extern s32 D_80145708[];
extern f64 D_8014F170;
extern Brain *D_8015A6F0;
extern Man *D_8016B8E8;

void func_800FCEB4(s32);
void func_800FCFA4(void *);
s32 func_8012E040(s32);

void func_800F7508(void) {
    if (D_8016B8E8->unkEE & 2) {
        func_800FCEB4(0x32);
        return;
    }
    if (D_8014F170 < D_8015A6F0->unk60) {
        if (func_8012E040(D_8015A6F0->unk20) != 0) {
            func_800FCFA4(D_801456F4);
        }
    } else if (func_8012E040(D_8015A6F0->unk20) != 0) {
        func_800FCFA4(D_80145708);
    }
}
