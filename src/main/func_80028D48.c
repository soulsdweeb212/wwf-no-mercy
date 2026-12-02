#include "common.h"

typedef struct Snd {
    char pad0[0x40];
    s32 unk40;
    char pad44[0x50];
    s32 unk94;
    char pad98[0x25];
    u8 unkBD;
    char padBE[0x1B];
    s8 unkD9;
    s8 unkDA;
} Snd;

void func_80028D48(Snd *snd) {
    snd->unkD9 = 0;
    snd->unk94 = snd->unk40;
    snd->unkDA = snd->unkBD & 0x40;
}
