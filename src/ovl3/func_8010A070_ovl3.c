#include "common.h"

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[0xA];
    s16 unk112;
} Game;

extern Game D_800A9478;

s32 func_8010A070_ovl3(s32 arg0, s32 arg1) {
    if (arg0 == arg1) {
        return 4;
    }
    if (arg0 >= 0) {
        if (arg0 >= D_800A9478.unk112 || arg1 < 0) {
            return 0;
        }
        if (arg1 < D_800A9478.unk112) {
            return -1;
        }
    }
    return 0;
}
