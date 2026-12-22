#include "common.h"

typedef struct Game {
    char pad0[0x104];
    s32 unk104;
    char pad108[0xC];
    s16 unk114;
} Game;

extern Game D_800A9478;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3();
#endif
s32 func_8010BDF0_ovl3(s32);

s32 func_8010B1C8_ovl3(s32 arg0) {
    if (func_801091F0_ovl3() == 0xE) {
        return arg0 >= 5 ? 5 : 0;
    }
    if (D_800A9478.unk104 & 2) {
        return arg0 & ~1;
    }
    if (D_800A9478.unk104 & 0x10000) {
        if (D_800A9478.unk114 < 5) {
            return arg0;
        }
        return func_8010BDF0_ovl3(arg0) & 0xFF;
    }
    return arg0;
}
