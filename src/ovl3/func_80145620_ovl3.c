#include "common.h"

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[0xA];
    s16 unk112;
    u8 pad114[0x26C];
    u8 unk380[8];
} Game;

extern Game D_800A9478;
s32 func_8010A070_ovl3(s32, s32);

void func_80145620_ovl3(void) {
    s32 i;
    s32 j;

    for (i = 0; i < D_800A9478.unk112; i++) {
        D_800A9478.unk380[i] = 0;
        for (j = 0; j < D_800A9478.unk112; j++) {
            switch (func_8010A070_ovl3(j, i)) {
            case 1:
                D_800A9478.unk380[i] += 2;
                break;
            case 3:
                D_800A9478.unk380[i]++;
                break;
            }
        }
    }
}
