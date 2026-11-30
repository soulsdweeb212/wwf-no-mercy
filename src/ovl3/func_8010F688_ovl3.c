#include "common.h"

typedef struct { s16 id; s16 unk2; u8 unk4[8]; } Ent;
typedef struct { u8 pad0[0x128]; Ent ent[0x32]; } S800A9478;
typedef struct { u8 pad0[0xF8]; u8 unkF8[0x32][8]; } S80097EC0;
extern S800A9478 D_800A9478;
extern S80097EC0 D_80097EC0;
void bcopy(void *, void *, s32);

void func_8010F688_ovl3(s32 arg0, s32 arg1) {
    u8 *dst = D_800A9478.ent[arg0].unk4;

    bcopy(D_80097EC0.unkF8[arg1], dst, 8);
}
