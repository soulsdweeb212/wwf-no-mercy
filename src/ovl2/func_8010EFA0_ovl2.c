#include "common.h"

typedef struct Src {
    char pad0[4];
    u16 unk4;
} Src;

Src *func_8010EF5C_ovl2();

s32 func_8010EFA0_ovl2(void) {
    return func_8010EF5C_ovl2()->unk4 & 0xF0;
}
