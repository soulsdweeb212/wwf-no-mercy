#include "common.h"

void func_8000E6C0(void);

/* func_800E2784_ovl1 - name: setVector(vec, x, y, z)
 *
 * Sets the three floats at vec to x, y and z (func_8000E6C0).
 *
 * Worth knowing:
 *   - The N64 C names no parameters: its caller's four arguments stay in a0 to a3 for func_8000E6C0. The floats travel
 *     in integer registers there, because a pointer comes first.
 */
void func_800E2784_ovl1(void) {
    func_8000E6C0();
}
