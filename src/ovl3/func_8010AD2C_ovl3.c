#include "common.h"

typedef struct Entry { char unk0[0xB]; u8 unkB; } Entry;    /* 0xC */
typedef struct Game {
    char pad0[0x104];
    s32 unk104;
    char pad108[0x18];
    Entry unk120[50];
} Game;

extern Game D_800A9478;

u8 func_8010AD2C_ovl3(s32 n) {
    if (D_800A9478.unk104 & 2) {
        return D_800A9478.unk120[n * 2].unkB;
    } else {
        return D_800A9478.unk120[n].unkB;
    }
}
