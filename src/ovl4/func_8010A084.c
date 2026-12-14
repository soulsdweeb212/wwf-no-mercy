#include "common.h"

typedef struct E24 {
    char pad0[0x20];
    s32 unk20;
} E24;

typedef struct S6F0 {
    char pad0[0x12];
    s8 unk12;
    s8 unk13;
    char pad14[0x74];
    SLOT_OF(E24) unk88;
} S6F0;

extern S6F0 *D_8015A6F0;
extern s16 D_80145F18[];
s32 func_8012DFF4(void);
s32 func_8012E040(s32);

void func_8010A084(void)
{
    s32 i;
    s32 dir = -1;

    if (func_8012E040(400)) {
        for (i = 0; i < 4; i++) {
            if (SLOT_PTR(E24, D_8015A6F0->unk88)[D_80145F18[i]].unk20 & 0x8000) {
                dir = i;
                break;
            }
        }
    }
    if (dir == -1) {
        dir = func_8012DFF4() % 4;
    }
    switch (dir) {
    case 0:
        D_8015A6F0->unk12 = 0;
        D_8015A6F0->unk13 = 0x50;
        break;
    case 1:
        D_8015A6F0->unk12 = 0;
        D_8015A6F0->unk13 = -0x50;
        break;
    case 2:
        D_8015A6F0->unk12 = 0x50;
        D_8015A6F0->unk13 = 0;
        break;
    case 3:
        D_8015A6F0->unk12 = -0x50;
        D_8015A6F0->unk13 = 0;
        break;
    }
}
