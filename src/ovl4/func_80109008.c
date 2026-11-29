#include "common.h"

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))
extern void *D_8015A6F0;
void func_800FCEB4(s32);
void func_80109008(void) {
    s32 s = F(D_8015A6F0, s32, 4);
    switch (s) {
    case 0:
        F(D_8015A6F0, s16, 0xC) = 0x20;
        F(D_8015A6F0, s32, 4) = F(D_8015A6F0, s32, 4) + 1;
        return;
    case 1:
        if (F(D_8015A6F0, s32, 0x24) == 0x15) {
            F(D_8015A6F0, s32, 4) = 2;
            return;
        }
        F(D_8015A6F0, s16, 0x86) = 0;
        func_800FCEB4(0);
        return;
    case 2:
        if (F(D_8015A6F0, s32, 0x24) != 0x15) {
            func_800FCEB4(F(D_8015A6F0, s16, 0x86));
            if (F(D_8015A6F0, s16, 0x86) == s) {
                F(D_8015A6F0, s32, 4) = 1;
            }
        }
        return;
    }
}
