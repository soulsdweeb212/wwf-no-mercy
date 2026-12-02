#include "common.h"

typedef struct S800BD4D0 {
    char pad0[0xD0];
    s8 unkD0;
} S800BD4D0;
typedef struct S8009ED0C {
    char pad0[0x10];
    s32 unk10;
} S8009ED0C;

extern S8009ED0C D_8009ED0C;
extern S800BD4D0 D_800BD4D0;

void func_80106830_ovl5(void) {
    D_800BD4D0.unkD0 = 0x1E;
    D_8009ED0C.unk10 = 4;
}
