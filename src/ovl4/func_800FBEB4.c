#include "common.h"

typedef struct Man {
    char pad0[0x60];
    s32 unk60;
    char pad64[0x3A];
    s16 unk9E;
} Man;
typedef struct Brain {
    char pad0[0x40];
    s16 unk40;
} Brain;

extern Brain *D_8015A6F0;
extern Man *D_8016B8E8;

s32 func_80138B14(s32);

s32 func_800FBEB4(void) {
    if (func_80138B14(D_8016B8E8->unk9E) == 0) {
        switch (D_8016B8E8->unk60) {
        case 0:
        case 1:
            if (D_8016B8E8->unk9E & 2) {
                return D_8015A6F0->unk40 != 0;
            }
            break;
        case 2:
        case 3:
            if (!(D_8016B8E8->unk9E & 2)) {
                return D_8015A6F0->unk40 != 2;
            }
            break;
        }
    }
    return 0;
}
