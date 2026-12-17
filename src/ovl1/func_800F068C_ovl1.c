#include "common.h"

void func_800DF3BC_ovl1(s32, s32);
void func_800E0680_ovl1(s32, s32, s32);

/* func_800F068C_ovl1 - name: findAnimFrame(frame, texels, palette)
 *
 * Frame frame of a 60-frame animation of pictures 0x193 to 0x1CE: asks the cache for the next frame's picture first
 * (func_800DF3BC_ovl1), then finds this one (func_800E0680_ovl1) and returns its header.
 *
 * Worth knowing:
 *   - Defined void on the N64: the callers read func_800E0680_ovl1's result, left in v0.
 */
void func_800F068C_ovl1(s32 arg0, s32 arg1, s32 arg2) {
    s32 n = (arg0 + 1) % 60;

    func_800DF3BC_ovl1(n + 0x193, 0);
    func_800E0680_ovl1(arg0 % 60 + 0x193, arg1, arg2);
}
