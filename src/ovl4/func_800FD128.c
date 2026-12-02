#include "common.h"

typedef struct Man {
    char pad0[0x120];
    f32 unk120;
    char pad124[4];
    f32 unk128;
} Man;

s32 func_800FD128(Man *man) {
    if (man->unk120 > 0.0f) {
        return man->unk128 > 0.0f ? 0 : 1;
    }
    return man->unk128 > 0.0f ? 3 : 2;
}
