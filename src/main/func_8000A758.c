#include "common.h"

struct E { u16 id; u16 x; };
struct G { struct E e[9]; u16 n; u8 pad[0x12]; };
struct H { u16 n; u8 pad[0x36]; };
extern struct G D_800A9990[12];
#ifdef TARGET_PC
/* PC: D_800A99B4[i].n is the count at +0x24 of row i of D_800A9990 (struct G.n; pc_rules 3.8). */
#define D_800A99B4 D_800A9990
#else
extern struct H D_800A99B4[12];
#endif
extern struct E D_800459A0;
extern u16 D_800BD4D0[];
extern u8 D_800A9358[];

s32 func_8000A690(s32 a, s32 b);

s32 func_8000A6DC(s32 a);

s32 func_8000A758(s32 a) {
    s32 i, j;
    for (i = 11; i >= 0; i--) {
        for (j = 0; j < D_800A99B4[i].n; j++) {
            if (D_800A9990[i].e[j].id == a) {
                return (i << 8) + j;
            }
        }
    }
    return -1;
}

