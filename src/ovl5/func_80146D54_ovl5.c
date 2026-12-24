#include "common.h"

typedef struct {
    f32 eyeX, eyeY, eyeZ;
    f32 atX, atY, atZ;
} Camera;

extern u8 D_8016D8F8;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8016D8F0, a FrameRecord */
extern s32 D_8016D8F0;
#endif

void func_80146E04_ovl5(Camera *camera);
void func_80146E38_ovl5(Camera *camera);
void func_8000E538(void *, f32 fovy, f32 aspect, f32 near, f32 far, f32 scale, f32, f32, f32, f32, f32, f32);

void func_80146D54_ovl5(void) {
    Camera camera;

    switch (D_8016D8F8) {
        case 0:
            func_80146E04_ovl5(&camera);
            break;
        case 1:
            func_80146E38_ovl5(&camera);
            break;
    }
    func_8000E538(&D_8016D8F0, 33.0f, 4.0f / 3.0f, 100.0f, 4000.0f, 1.0f, camera.eyeX, camera.eyeY, camera.eyeZ, camera.atX, camera.atY, camera.atZ);
}
