#include "common.h"

struct E { u16 id; u16 x; };
struct G { struct E e[9]; u16 n; u8 pad[0x12]; };
struct H { u16 n; u8 pad[0x36]; };
extern struct G D_800A9990[12];
extern struct H D_800A99B4[12];
extern struct E D_800459A0;
extern u16 D_800BD4D0[];
extern u8 D_800A9358[];

s32 func_8000A690(s32 a, s32 b) {
    s32 i;
    for (i = 0; i < 0x65; i++) {
        if (D_800BD4D0[i] == a && D_800A9358[i] == b) {
            return i;
        }
    }
    return 0;
}



