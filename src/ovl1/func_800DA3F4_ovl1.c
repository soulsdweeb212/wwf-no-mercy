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

/* func_800DA3F4_ovl1 - name: averageWrestlerDepth()
 *
 * The average, as a whole number, of the float at +0x28 of node 1's work block over the four wrestlers' rows of scene
 * nodes (D_80091CC0) whose node 1 is shown and has a work block; 0x7FFFFFFF when none has. The code names node 1 of
 * the first row D_80091D9C and steps 0x1810 bytes (one row of 28 nodes) from wrestler to wrestler.
 *
 * Worth knowing:
 *   - A node is hidden when bit 7 of its byte at +0x18 is set.
 *   - Each float is cut to a whole number before it is added.
 *   - That the float is a depth is inferred from func_80002400, which sorts the draw list D_80060BA0 by the float at
 *     +0x28 of its entries.
 */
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
