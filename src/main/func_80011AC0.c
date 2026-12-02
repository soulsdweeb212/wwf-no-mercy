#include "common.h"

typedef struct Info {
    u16 unk0;
    s16 unk2;
} Info;

extern Info *D_8006A220;

u32 func_80011AC0(s32 arg0) {
    return D_8006A220[(s16) arg0 - 0x2DD9].unk0 >> 0xA;
}
