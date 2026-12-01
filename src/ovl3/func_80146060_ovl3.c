#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    s8 unk2;
    u8 unk3[5];
} Res;

typedef struct {
    u8 pad0[8];
    Res unk8[0x78];
} Results;

extern Results D_800A84F0;
s32 func_801458B4_ovl3(u16 *, s32, s32, s32);
s32 func_80145B2C_ovl3(u16 *, s32);

/* n is never set: the ROM reads an uninitialised register */
s32 func_80146060_ovl3(s32 arg0, s32 arg1) {
    u16 results[0x78];
    s32 i;
    s32 n;
    s32 ret;

    if (D_800A84F0.unk8[n].unk2 != 0) {
        return 0;
    }
    for (i = 0; i < 0x78; i++) {
        results[i] = D_800A84F0.unk8[i].unk2;
    }
    func_801458B4_ovl3(results, arg0, arg1, 0);
    ret = func_80145B2C_ovl3(results, 0);
    ret |= (func_80145B2C_ovl3(results, 1) & 0xFF) << 8;
    results[n] = 0;
    func_801458B4_ovl3(results, arg0, arg1, 1);
    ret |= (func_80145B2C_ovl3(results, 0) & 0xFF) << 16;
    ret |= func_80145B2C_ovl3(results, 1) << 24;
    return ret;
}
