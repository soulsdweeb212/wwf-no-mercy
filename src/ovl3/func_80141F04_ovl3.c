#include "common.h"

#ifdef TARGET_PC
/* PC: the type of func_80141AA0_ovl3's definition, which reads one parameter and returns an s8. */
s8 func_80141AA0_ovl3(s32 arg0);
#else
s32 func_80141AA0_ovl3();
#endif
s32 func_80141D0C_ovl3(s32, s32);

/* func_80141F04_ovl3 - name: refreshPartColour(part)
 *
 * Copies the first colour of part from the looks (func_80141AA0_ovl3) to overlay 1's figure (func_80141D0C_ovl3).
 *
 * Worth knowing:
 *   - The N64 C calls func_80141AA0_ovl3 with no argument; a0 still holds part there (the jal's delay slot copies it
 *     to s0 only).
 */
void func_80141F04_ovl3(s32 arg0) {
#ifdef TARGET_PC
    /* PC: the N64 call passes func_80141AA0_ovl3 no argument, but a0 still holds arg0 there (the jal's delay slot only
     * copies it to s0), so the PC passes arg0. */
    func_80141D0C_ovl3(arg0, func_80141AA0_ovl3(arg0));
#else
    func_80141D0C_ovl3(arg0, func_80141AA0_ovl3());
#endif
}
