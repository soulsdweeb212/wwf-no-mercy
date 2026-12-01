#include "common.h"

typedef struct {
    char pad0[0xAA];
    s16 unkAA;
    s16 unkAC;
    char padAE[0x40];
    u8 unkEE;
} Man;

s32 func_8011CD3C(Man *arg0) {
    s32 v;

    if (!(arg0->unkEE & 4)) {
        v = arg0->unkAA;
    } else {
        v = arg0->unkAC;
    }
    return v;
}
