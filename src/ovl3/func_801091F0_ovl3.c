#include "common.h"

typedef struct Game {
    char pad0[0x100];
    s8 unk100;
} Game;

extern Game D_800A9478;

s8 func_801091F0_ovl3(void) {
    return D_800A9478.unk100;
}
