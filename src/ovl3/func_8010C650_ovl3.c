#include "common.h"

typedef struct { u16 n; u8 pad2[0x36]; } Stable;
extern Stable D_800A99B4[];
s32 func_8000AEC8(s32, s32);
s32 func_801373E4_ovl3(s32);
s32 func_801370FC_ovl3(s32);
s32 func_8010A908_ovl3(s32);

/* func_8010C650_ovl3 - name: countChoosable(kind)
 *
 * How many wrestlers of kind (D_800A99B4[kind]'s count, each by func_8000AEC8(kind, i)) pass func_801373E4_ovl3 and
 * func_801370FC_ovl3 and have a place (func_8010A908_ovl3 not negative).
 */
s32 func_8010C650_ovl3(s32 arg0) {
    s32 i;
    s32 n = 0;
    s32 id;

    for (i = 0; i < D_800A99B4[arg0].n; i++) {
        id = func_8000AEC8(arg0, i);
        if (func_801373E4_ovl3(id) != 0 && func_801370FC_ovl3(id) != 0) {
            n += func_8010A908_ovl3(id) >= 0;
        }
    }
    return n;
}
