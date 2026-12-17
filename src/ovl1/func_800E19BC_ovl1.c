#include "common.h"

void func_8000E098(s32, f32, f32, f32, f32, f32, f32);

/* func_800E19BC_ovl1 - name: cameraInitBoth(frames)
 *
 * Gives both frame records the same starting camera (func_8000E098).
 */
void func_800E19BC_ovl1(s32 arg0) {
    func_8000E098(arg0, 0.0f, 400.0f, 500.0f, 0.0f, 150.0f, 0.0f);
    func_8000E098(arg0 + 8, 0.0f, 400.0f, 500.0f, 0.0f, 150.0f, 0.0f);
}
