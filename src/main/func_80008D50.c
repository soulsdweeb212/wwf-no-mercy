#include "common.h"

extern u8 D_80063560[];
extern u8 D_80069660;
extern s32 D_8004597C;
extern s32 D_800A8958[];
extern u16 D_800BD900[];

u8 *func_80008D50(s32 i) {
    return D_80063560 + i * 0xC0;
}



typedef struct {
    u8 *str;
    u8 pad[0xE];
    u16 flags;
    u16 cnt;
    s32 sum;
} S8694;

