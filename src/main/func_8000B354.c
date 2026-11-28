#include "common.h"

extern s32 func_800007D4();
extern void func_8000B168();
extern void func_8000B1C4();
extern void func_8000B834();
extern void func_8000B914();
extern void bzero();
extern s32 D_80047E98;
extern s32 D_80047E9C;

void func_8000B354(void) {
    s32 s1;
    s32 s0;
    s32 s2;
    s32 s3;
    s32 s4;

    s3 = func_800007D4(0x15F0);
    D_80047E98 = s3;
    s4 = func_800007D4(0xF30);
    D_80047E9C = s4;
    bzero(D_80047E98, 0x15F0);
    bzero(D_80047E9C, 0xF30);
    func_8000B168();
    for (s2 = 0; s2 < 0x12; s2++, s4 += 0xD8) {
        s1 = (s2 % 18) + 0xB01;
        for (s0 = 0; s0 < 4; s0++, s3 += 0x4E) {
            func_8000B834(s1, s0, s3);
        }
        func_8000B914(s1, s4);
    }
    func_8000B1C4();
}
