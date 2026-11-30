#include "common.h"

typedef struct {
    f32 eyeX, eyeY, eyeZ;
    f32 atX, atY, atZ;
} Camera;

extern u8 D_80147D00;
extern f32 D_8016D8FC;
extern Camera D_8016D900[3];

/* Pushes a camera on the three-entry history (all three entries the first time). */
void func_80146A14_ovl5(f32 eyeX, f32 eyeY, f32 eyeZ, f32 atX, f32 atY, f32 atZ) {
    s32 i;

    if (D_80147D00 != 0) {
        for (i = 0; i < 3; i++) {
            Camera *c = &D_8016D900[i];

            c->eyeX = eyeX;
            c->eyeY = eyeY;
            c->eyeZ = eyeZ;
            c->atX = atX;
            c->atY = atY;
            c->atZ = atZ;
        }
        D_80147D00 = 0;
    } else {
        D_8016D900[2] = D_8016D900[1];
        D_8016D900[1] = D_8016D900[0];
        D_8016D900[0].eyeX = eyeX;
        D_8016D900[0].eyeY = eyeY;
        D_8016D900[0].eyeZ = eyeZ;
        D_8016D900[0].atX = atX;
        D_8016D900[0].atY = atY;
        D_8016D900[0].atZ = atZ;
    }
    D_8016D8FC = 0.0f;
}
