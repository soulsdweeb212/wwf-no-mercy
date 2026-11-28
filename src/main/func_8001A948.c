#include "common.h"

extern u8 D_800A8BD4[];
s32 func_8001A948(s16 arg0) {
    if (D_800A8BD4[arg0 * 0x270] & 0x10) return 0;
    return 1;
}

typedef struct { u32 w0, w1; } G;
extern u16 D_80047EB2;

struct E { u8 p0[2]; s16 x; u8 p1[11]; u8 y; };
struct V { u8 pad[2]; s8 n; u8 pad2[0x11]; struct E *e; };
