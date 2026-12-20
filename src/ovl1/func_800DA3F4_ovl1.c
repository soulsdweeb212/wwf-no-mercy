#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares D_80091CC0, the four wrestlers' rows of scene nodes */
typedef struct {
    u8 pad0[0x14];
    u8 *unk14;
    u8 unk18;
    u8 pad19[0x1810 - 0x19];
} Slot;
extern Slot D_80091D9C[];
#endif

/* Average of a float (as an integer) over the four slots in use; 0x7FFFFFFF when none is. */
#ifdef TARGET_PC
/* PC: the N64's D_80091D9C is node 1 of each wrestler's row of D_80091CC0 (it steps by 0x1810 bytes, one row), and
 * its field at +0x14 is the node's first work block, whose float at +0x28 it reads. */
s32 func_800DA3F4_ovl1(void) {
    s32 ret = 0x7FFFFFFF;
    s32 sum = 0;
    s32 n = 0;
    s32 i;
    SceneNode *node;

    for (i = 0; i < 4; i++) {
        node = &D_80091CC0[i][1];
        if (!(node->unk18 & 0x80)) {
            if (node->work != NULL) {
                n++;
                sum += (s32)node->work->unk28;
            }
        }
    }
    if (n != 0) {
        ret = sum / n;
    }
    return ret;
}
#else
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
#endif
