#include "common.h"

typedef struct Man {
    char pad0[0x2EF];
    u8 unk2EF;
} Man;

s32 func_80130170(Man *man) {
    return man->unk2EF - 0x14 < 0x1CU;
}
