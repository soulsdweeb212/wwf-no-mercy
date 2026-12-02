#include "common.h"

typedef struct S800A1974 {
    char pad0[0x244E];
    u8 unk244E;
    char pad244F[0x13];
    u8 unk2462;
} S800A1974;

extern S800A1974 D_800A1974;

s32 func_80119240(void) {
    return D_800A1974.unk244E + D_800A1974.unk2462;
}
