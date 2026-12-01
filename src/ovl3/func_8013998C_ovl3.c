#include "common.h"

typedef struct {
    u8 pad0[0x2458];
    u8 unk2458;
    u8 unk2459;
    u8 unk245A;
    u8 pad245B[7];
    u8 unk2462;
} S800A1974;

extern S800A1974 D_800A1974;

s32 func_8013998C_ovl3(void) {
    s32 n = D_800A1974.unk2462;
    s32 r = ((n * (n + 1)) >> 1) * 10;

    if (n >= 50) {
        r += 5000;
    }
    if (n >= 70) {
        r += 8000;
    }
    if (n == 100) {
        r += 1000000;
    }
    r += D_800A1974.unk2458 * 300;
    r += D_800A1974.unk2459 * 200;
    r += D_800A1974.unk245A * 200;
    return r;
}
