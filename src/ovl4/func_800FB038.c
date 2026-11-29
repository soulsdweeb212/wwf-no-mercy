#include "common.h"

typedef struct { s16 a, b, c, d, e, f; } Res;
extern Res D_801594E0[];
extern u8 D_8016B658[][0x30];
extern u8 D_8016B940[][0x20];
extern u8 D_80159630[][0x10];
extern u8 D_8016B620[][0xC];
extern u8 D_8016B300[][0x10];
extern u8 D_80159680[][0x10];
extern u8 D_80145FB0[], D_80146010[], D_80146050[], D_80146070[], D_80146088[], D_801460A8[];
s16 func_800FB184(s32, s32, void *, void *);

void func_800FB038(s32 i) {
    D_801594E0[i].a = func_800FB184(i, 0xC, D_8016B658[i], D_80145FB0);
    D_801594E0[i].b = func_800FB184(i, 8, D_8016B940[i], D_80146010);
    D_801594E0[i].c = func_800FB184(i, 4, D_80159630[i], D_80146050);
    D_801594E0[i].d = func_800FB184(i, 3, D_8016B620[i], D_80146070);
    D_801594E0[i].e = func_800FB184(i, 4, D_8016B300[i], D_80146088);
    D_801594E0[i].f = func_800FB184(i, 4, D_80159680[i], D_801460A8);
}
