#include "common.h"

typedef struct {
    u8 pad0[0x112];
    s16 unk112;
} Game;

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
extern Game D_800A9478;
s32 func_80145D98_ovl3(void);
s32 func_80145B2C_ovl3(u16 *, s32);
void func_80145504_ovl3(s32 *, s32 *, s32);

s32 func_80145E38_ovl3(void) {
    s32 points[16];
    s32 ids[16];
    u16 results[0x78];
    s32 ret = 0;
    s32 i;
    s32 best;
    s32 top;

    if (func_80145D98_ovl3() != 0) {
        for (i = 0; i < 0x78; i++) {
            results[i] = D_800A84F0.unk8[i].unk2;
        }
        ret = func_80145B2C_ovl3(results, 0);
        if (ret != 0) {
            ret |= (((1 << (D_800A9478.unk112 + 1)) - 1) & ~ret) << 16;
        } else {
            ret = func_80145B2C_ovl3(results, 1) << 16;
        }
    } else {
        func_80145504_ovl3(ids, points, D_800A9478.unk112);
        best = 0;
        top = points[0];
        for (i = 0; i < D_800A9478.unk112; i++) {
            if (points[i] >= top) {
                ret |= 1 << ids[i];
            } else if (points[i] >= best) {
                best = points[i];
                ret |= 1 << (ids[i] + 16);
            }
        }
    }
    return ret;
}
