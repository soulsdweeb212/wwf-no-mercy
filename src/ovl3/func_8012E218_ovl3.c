#include "common.h"

typedef struct {
    u8 pad0[3];
    u8 unk3;
    u8 pad4[8];
} Slot;

typedef struct {
    u8 pad0[0x128];
    Slot unk128[50];
} Game;

extern Game D_800A9478;
extern u8 D_8014FA0E[][6];

void func_8012E218_ovl3(u8 arg0) {
    s32 i;
    u8 *p = D_8014FA0E[arg0];

    for (i = 0; i < 50; i++) {
        if (i < 4) {
            D_800A9478.unk128[i].unk3 = p[i];
        } else {
            D_800A9478.unk128[i].unk3 = 0;
        }
    }
}
