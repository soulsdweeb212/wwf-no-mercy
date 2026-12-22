#include "common.h"

extern u16 D_8014816A[][2];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80122B40_ovl3 */
void func_80122B40_ovl3(s32 *, s32, s32, s32, s32);
#endif

#ifdef TARGET_PC
/* PC: the cursor is a Gfx pointer, and the part and its box are pointers (each an s32 on the N64). */
void func_80122BA4_ovl3(Gfx **gfx, void *part, MenuPoint *box, u8 index, s32 frame) {
    Gfx *g = *gfx;
    u8 tableIndex = D_8014816A[index][0];

    func_80122B40_ovl3(&g, part, box, tableIndex, frame);
    *gfx = g;
}
#else
void func_80122BA4_ovl3(s32 *arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4) {
    s32 g;

    g = *arg0;
    func_80122B40_ovl3(&g, arg1, arg2, D_8014816A[arg3][0], arg4);
    *arg0 = g;
}
#endif
