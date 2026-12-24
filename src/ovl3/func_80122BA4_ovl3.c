#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80122B40_ovl3 and D_80148168, whose rows' codes the N64
                   * reaches from D_8014816A */
extern u16 D_8014816A[][2];
void func_80122B40_ovl3(s32 *, s32, s32, s32, s32);
#endif

/* func_80122BA4_ovl3 - name: drawTableCharInBox2(gfx, part, box, index, frame)
 *
 * func_80122B40_ovl3 with the row that the first u16 of entry index of D_8014816A names.
 *
 * Worth knowing:
 *   - No code of the developer program or the menus calls it (inferred from the C files of overlay 3).
 */
#ifdef TARGET_PC
/* PC: the cursor is a Gfx pointer, and the part and its box are pointers (each an s32 on the N64). The code of row
 * index is D_80148168[index * 2 + 1], which the N64 names D_8014816A[index][0]. */
void func_80122BA4_ovl3(Gfx **gfx, void *part, MenuPoint *box, u8 index, s32 frame) {
    Gfx *g = *gfx;
    u8 tableIndex = D_80148168[index * 2 + 1];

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
