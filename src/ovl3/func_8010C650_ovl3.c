#include "common.h"

typedef struct { u16 n; u8 pad2[0x36]; } Stable;
extern Stable D_800A99B4[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AEC8 */
s32 func_8000AEC8(s32, s32);
#endif
s32 func_801373E4_ovl3(s32);
s32 func_801370FC_ovl3(s32);
s32 func_8010A908_ovl3(s32);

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
