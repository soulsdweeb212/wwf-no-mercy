#include "common.h"

typedef struct {
    s16 id;
    u8 unk2;
    u8 unk3;
    u8 unk4[8];
} Entry;

typedef struct {
    u8 pad0[0x100];
    s8 unk100;
    u8 pad101[3];
    s32 unk104;
    u16 unk108;
    u8 pad10A[8];
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
    u8 pad11A[0xE];
    Entry unk128[0x32];
} S800A9478;

extern S800A9478 D_800A9478;

s32 func_8010ABA0_ovl3(void) {
    s32 n = 0;
    s32 i;

    for (i = 0; i < 0x32; i++) {
        n += D_800A9478.unk128[i].id > 0;
    }
    return n;
}
