#include "common.h"

typedef struct Info {
    u16 unk0;
    s16 unk2;
} Info;

extern Info *D_8006A220;
extern f64 D_80055BD0;

f32 func_80011A78(s32 arg0) {
    return (f32) (D_8006A220[(s16) arg0 - 0x2DD9].unk0 & 0x3FF) * D_80055BD0;
}
