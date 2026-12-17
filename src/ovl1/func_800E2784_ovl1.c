#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000E6C0 */
void func_8000E6C0(void);
#endif

/* func_800E2784_ovl1 - name: setVector(vec, x, y, z)
 *
 * Sets the three floats at vec to x, y and z (func_8000E6C0).
 *
 * Worth knowing:
 *   - The N64 C names no parameters: its caller's four arguments stay in a0 to a3 for func_8000E6C0. The floats travel
 *     in integer registers there, because a pointer comes first.
 */
#ifdef TARGET_PC
/* PC: the N64 version takes no parameters and passes its caller's a0 to a3 on to func_8000E6C0 unchanged (asm: no
 * instruction before the jal writes them): a vector and three floats, whose bits travel in a1 to a3 on the N64
 * (func_800E6274_ovl1 calls it so). The PC version takes them and passes them on. */
void func_800E2784_ovl1(void *vec, f32 x, f32 y, f32 z) {
    func_8000E6C0(vec, x, y, z);
}
#else
void func_800E2784_ovl1(void) {
    func_8000E6C0();
}
#endif
