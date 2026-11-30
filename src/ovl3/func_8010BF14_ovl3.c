#include "common.h"

typedef struct { s16 id; u8 pad2[0xA]; } Ent;
typedef struct { u8 pad0[0x128]; Ent ent[0x32]; } S800A9478;
extern S800A9478 D_800A9478;

s32 func_8010BF14_ovl3(s32 id) {
    s32 n = 0;
    s32 i;

    for (i = 0; i < 0x32; i++) {
        n += D_800A9478.ent[i].id == id;
    }
    return n == 4;
}
