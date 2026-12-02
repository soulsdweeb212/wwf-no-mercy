#include "common.h"

typedef struct Camera {
    s32 unk0;
    f32 unk4;
    f32 unk8;
    s32 unkC;
    f32 unk10;
    f32 unk14;
} Camera;

void func_80146E04_ovl5(Camera *camera) {
    camera->unk0 = 0;
    camera->unkC = 0;
    camera->unk4 = 200.0f;
    camera->unk8 = -1280.0f;
    camera->unk10 = 200.0f;
    camera->unk14 = -780.0f;
}
