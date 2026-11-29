#include "common.h"

typedef struct {
    u8 pad0[0x14];
    u8 *unk14;
    u8 unk18;
    u8 pad19[0x1810 - 0x19];
} Slot;
extern Slot D_80091D9C[];

/* Average of a float (as an integer) over the four slots in use; 0x7FFFFFFF when none is. */
s32 func_800DA3F4_ovl1(void) {
    s32 ret = 0x7FFFFFFF;
    s32 sum = 0;
    s32 n = 0;
    s32 i;
    Slot *s;

    for (i = 0; i < 4; i++) {
        s = &D_80091D9C[i];
        if (!(s->unk18 & 0x80)) {
            if (s->unk14 != NULL) {
                n++;
                sum += (s32)*(f32 *)(s->unk14 + 0x28);
            }
        }
    }
    if (n != 0) {
        ret = sum / n;
    }
    return ret;
}
