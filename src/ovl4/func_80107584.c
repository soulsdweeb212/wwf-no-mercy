#include "common.h"

typedef struct Brain {
    char pad0[0x3C];
    s16 unk3C;
    s16 unk3E;
} Brain;

extern f64 D_801503F0;
extern Brain *D_8015A6F0;

f32 func_80107584(Brain *brain) {
    f32 ret;

    if (brain->unk3C >= 0x81) {
        ret = 0.55f;
    } else {
        ret = 0.75f;
        if (brain->unk3C >= 0x41) {
            ret = 0.65f;
        }
    }
    return ret + (D_8015A6F0->unk3E * 0x10 / 100 - 8) * D_801503F0;
}
