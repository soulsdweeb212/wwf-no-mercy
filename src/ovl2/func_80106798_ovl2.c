#include "common.h"

void func_80106AB0_ovl2(void);

/* func_80106798_ovl2 - name: overlay2RunFrame()
 *
 * Overlay 2's third entry: overlay 1 calls the address 0x80106798 once a frame while overlay 2 is loaded in the second
 * slot, and this runs one frame of the opening's screens (func_80106AB0_ovl2).
 *
 * Worth knowing:
 *   - Declared void, but its caller func_800DAAE8_ovl1 reads the frame's result in v0: -1 when the screen is over,
 *     else 0. No instruction after the jal writes v0, so func_80106AB0_ovl2's result is what it reads.
 */
void func_80106798_ovl2(void) {
    func_80106AB0_ovl2();
}
