#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000E098 */
void func_8000E098(s32, f32, f32, f32, f32, f32, f32);
#endif

/* func_800E19BC_ovl1 - name: cameraInitBoth(frames)
 *
 * Gives both frame records the same starting camera (func_8000E098).
 */
#ifdef TARGET_PC
/* PC: frames is the address of overlay 1's two frame records (port.h's FrameRecord), an s32 on the N64, where the
 * second record lies 8 bytes on. */
void func_800E19BC_ovl1(FrameRecord *frames) {
    func_8000E098(&frames[0], 0.0f, 400.0f, 500.0f, 0.0f, 150.0f, 0.0f);
    func_8000E098(&frames[1], 0.0f, 400.0f, 500.0f, 0.0f, 150.0f, 0.0f);
}
#else
void func_800E19BC_ovl1(s32 arg0) {
    func_8000E098(arg0, 0.0f, 400.0f, 500.0f, 0.0f, 150.0f, 0.0f);
    func_8000E098(arg0 + 8, 0.0f, 400.0f, 500.0f, 0.0f, 150.0f, 0.0f);
}
#endif
