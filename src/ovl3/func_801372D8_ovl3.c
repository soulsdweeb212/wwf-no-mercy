#include "common.h"

typedef struct {
    s16 id;
    u8 slot;
    u8 pad[9];
} Entry;

typedef struct {
    u8 pad0[0x128];
    Entry unk128[0x32];
} S800A9478;

extern S800A9478 D_800A9478;

s32 func_801372D8_ovl3(s32 arg0) {
    s32 i;

    for (i = 3; i >= 0; i--) {
        if (D_800A9478.unk128[i].id == arg0) {
            return D_800A9478.unk128[i].slot;
        }
    }
    return 0;
}
