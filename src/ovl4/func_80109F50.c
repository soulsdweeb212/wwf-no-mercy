#include "common.h"

typedef struct S6F0 {
    char pad0[4];
    s32 state;
    char pad8[4];
    u16 unkC;
    char padE[2];
    u16 unk10;
    char pad12[6];
    s32 unk18;
    char pad1C[8];
    s32 unk24;
    char pad28[0x1A];
    s16 unk42;
} S6F0;

extern S6F0 *D_8015A6F0;
void func_800FCEB4(s32);
s32 func_8012DFF4(void);
s32 func_8012E040(s32);

void func_80109F50(void)
{
    switch (D_8015A6F0->state) {
    case 0:
        switch (D_8015A6F0->unk42) {
        case 0:
        case 2:
            if (func_8012E040(500)) {
                D_8015A6F0->unk10 = 0x100;
            } else {
                D_8015A6F0->unk10 = 0x200;
            }
            break;
        case 1:
        case 3:
            if (func_8012E040(500)) {
                D_8015A6F0->unk10 = 0x800;
            } else {
                D_8015A6F0->unk10 = 0x400;
            }
            break;
        }
        D_8015A6F0->unk18 = func_8012DFF4() & 0xC;
        D_8015A6F0->unkC = D_8015A6F0->unk10;
        D_8015A6F0->state++;
        break;
    case 1:
        if (D_8015A6F0->unk24 == 1 && --D_8015A6F0->unk18 > 0) {
            D_8015A6F0->unkC = D_8015A6F0->unk10;
        } else {
            func_800FCEB4(0);
        }
        break;
    }
}
