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

void func_8010B254_ovl3(s32, s32, s32);

void func_8010B428_ovl3(s32 arg0, s32 i, s32 flags) {
    func_8010B254_ovl3(arg0, D_800A9478.unk128[i].id, D_800A9478.unk128[i].unk2 | flags);
}
