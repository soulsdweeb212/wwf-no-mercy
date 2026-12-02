#include "common.h"

struct E { u16 id; u16 x; };
struct G { struct E e[9]; u16 n; u8 pad[0x12]; };
struct H { u16 n; u8 pad[0x36]; };
extern struct G D_800A9990[12];
extern struct H D_800A99B4[12];
extern struct E D_800459A0;

struct E *func_8000A7D8(u32 a, s32 b) {
    if (a >= 12) {
        return &D_800459A0;
    }
    if (b < 0) {
        return &D_800459A0;
    }
    if (b < D_800A99B4[a].n) {
        return &D_800A9990[a].e[b];
    }
    return &D_800459A0;
}
