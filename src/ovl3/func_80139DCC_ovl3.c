#include "common.h"

typedef struct S800AA050 {
    char pad0[0x38];
    s8 unk38;
} S800AA050;

extern S800AA050 D_800AA050;
extern s16 D_801581C0;
extern s16 D_801595B2;
extern s32 D_8015B9E0;

s32 func_801391B0_ovl3(s32);
void func_8013922C_ovl3(s32);
s32 func_8013A0A4_ovl3(s32);

void func_80139DCC_ovl3(void) {
    func_8013922C_ovl3(D_800AA050.unk38);
    func_801391B0_ovl3(0);
    func_8013A0A4_ovl3(0x643);
    D_801595B2 = 0;
    D_801581C0 = 0;
    D_8015B9E0 = 0x413;
}
