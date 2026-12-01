#include "common.h"

typedef struct {
    u8 pad0[0x48];
    s16 unk48;
    u16 unk4A;
    u8 pad4C[0x3C];
} Part;

extern u8 D_800A9468[];
extern u8 D_8015834C[];
extern s8 D_80158168;
extern s16 D_80159954;
extern Part *D_80159964;

void func_800E2E88_ovl1(void);
void func_8012EC60_ovl3(s32);

s32 func_8012EB48_ovl3(s32 arg0) {
    Part *p;
    s32 i;

    func_800E2E88_ovl1();
    for (i = 0; i < 7; i++) {
        D_8015834C[i] = D_800A9468[i];
    }
    D_80158168 = 1;
    switch (arg0) {
    case 0:
        p = &D_80159964[8];
        for (i = 0; i < 3; i++, p++) {
            p->unk4A |= 2;
        }
        break;
    case 1:
    case 2:
        func_8012EC60_ovl3(0x10);
        break;
    case 3:
        func_8012EC60_ovl3(0x11);
        break;
    }
    D_80159954 = 0;
    return 0x12;
}
