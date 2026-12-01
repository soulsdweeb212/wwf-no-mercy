#include "common.h"

typedef struct {
    u8 unk0[0x74];
    s16 unk74;
    s16 unk76;
} Part;

s32 func_801412DC_ovl3(Part *arg0) {
    s32 n = arg0->unk76 - 8;

    if (n < arg0->unk74) {
        return n;
    }
    if (arg0->unk74 < 8) {
        return 0;
    }
    return arg0->unk74 - 4;
}
