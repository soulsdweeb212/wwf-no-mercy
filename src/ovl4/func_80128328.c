#include "common.h"

typedef struct Man {
    char pad0[0x78];
    s32 unk78;
    char pad7C[0x72];
    u8 unkEE;
} Man;

s32 func_80128328(Man *man, Man *other) {
    s32 ret;

    if (other->unkEE & 4) {
        ret = 0x5A;
    } else {
        ret = 0x96;
        if (man->unk78 & 4) {
            ret = 0xD2;
        }
    }
    return ret;
}
