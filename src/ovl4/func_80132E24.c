#include "common.h"

typedef struct Man {
    char pad0[0xB4];
    s16 unkB4;
} Man;

s32 func_80132C30(Man *, s32, s32);

s32 func_80132E24(Man *man, u16 buttons) {
    man->unkB4--;
    if (func_80132C30(man, buttons, 1) == 1) {
        man->unkB4--;
    }
    return man->unkB4 < 0;
}
