#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF3BC_ovl1 and func_800E0680_ovl1 */
void func_800DF3BC_ovl1(s32, s32);
void func_800E0680_ovl1(s32, s32, s32);
#endif

/* func_800F068C_ovl1 - name: findAnimFrame(frame, texels, palette)
 *
 * Frame frame of a 60-frame animation of pictures 0x193 to 0x1CE: asks the cache for the next frame's picture first
 * (func_800DF3BC_ovl1), then finds this one (func_800E0680_ovl1) and returns its header.
 *
 * Worth knowing:
 *   - Defined void on the N64: the callers read func_800E0680_ovl1's result, left in v0.
 */
#ifdef TARGET_PC
/* PC: texels and palette are where func_800E0680_ovl1 writes the addresses of the picture's texels and palette
 * (s32s on the N64). The N64 function is defined void, but func_800E0680_ovl1's result stays in v0 (no instruction
 * after that jal writes it), and the callers read it: the PC returns it. */
MenuPicture *func_800F068C_ovl1(s32 arg0, u8 **texels, u16 **palette) {
    s32 n = (arg0 + 1) % 60;
    MenuPicture *picture;

    func_800DF3BC_ovl1(n + 0x193, 0);
    picture = func_800E0680_ovl1(arg0 % 60 + 0x193, texels, palette);
    return picture;
}
#else
void func_800F068C_ovl1(s32 arg0, s32 arg1, s32 arg2) {
    s32 n = (arg0 + 1) % 60;

    func_800DF3BC_ovl1(n + 0x193, 0);
    func_800E0680_ovl1(arg0 % 60 + 0x193, arg1, arg2);
}
#endif
