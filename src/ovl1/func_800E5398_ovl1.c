#include "common.h"

s32 func_8000093C(s32);
s32 func_800E511C_ovl1();
extern s32 D_800457B0;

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
