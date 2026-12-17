#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000093C */
s32 func_8000093C(s32);
#endif
s32 func_800E511C_ovl1();
#ifdef TARGET_PC
/* PC: D_800457B0 holds the address of the save's heap block (func_800E49FC_ovl1), an s32 on the N64. */
extern u8 *D_800457B0;
#else
extern s32 D_800457B0;
#endif

/* func_800E5398_ovl1 - name: freeSaveAgain()
 *
 * The same code as freeSave (func_800E4AC0_ovl1): frees the save's heap block (D_800457B0), clears its pointer, and
 * frees the Controller Pak's file list (func_800E511C_ovl1).
 *
 * Worth knowing:
 *   - No jal in the code reaches it, while func_800DA26C_ovl1 calls func_800E4AC0_ovl1 (inferred: unused, or called
 *     through a table).
 */
void func_800E5398_ovl1(void) {
    func_8000093C(D_800457B0);
    D_800457B0 = 0;
    func_800E511C_ovl1();
}
