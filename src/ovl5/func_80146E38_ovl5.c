#include "common.h"

typedef struct {
    f32 eyeX, eyeY, eyeZ;
    f32 atX, atY, atZ;
} Camera;

extern f32 D_8016D8FC;
extern Camera D_8016D900[3];

void func_80146E38_ovl5(Camera *camera) {
    D_8016D8FC += 0.05f;
    if (D_8016D8FC > 1.0f) {
        D_8016D8FC = 1.0f;
    }
    *camera = D_8016D900[0];
}
