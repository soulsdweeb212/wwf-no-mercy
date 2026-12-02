#include "common.h"

typedef struct S800A93C8 {
    char pad0[0x50];
    s32 unk50;
} S800A93C8;

extern S800A93C8 D_800A93C8;
extern s32 D_800F295C;
extern s32 D_801056D0;
extern s16 D_801066D8;
extern u16 D_801066E0;
extern u16 D_80133C44;
extern u16 D_80133C80;

void func_8010DDCC_ovl2(void) {
    if ((D_80133C44 & 0xF0) == 0x40) {
        if (D_800A93C8.unk50 >= -8 && D_800A93C8.unk50 <= 0) {
            D_801066E0 = D_80133C80;
        } else {
            D_801066E0 = 0;
        }
    } else if (D_801066D8 >= 0x808) {
        D_801066E0 = 0;
    } else if (D_800F295C == 0 && D_801056D0 == 0) {
        D_801066E0 = D_80133C80;
    }
}
