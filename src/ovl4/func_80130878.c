#include "common.h"

typedef struct Man {
    char pad0[0x30A];
    s16 unk30A;
} Man;

extern s16 D_8015A700[];

/* the animation id of the man's move n */
s32 func_80130878(Man *man, s32 n) {
    n += 0x3322;
    return D_8015A700[man->unk30A] + n;
}
