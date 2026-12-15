/* func_800015A4 - name: setFramePerspNorm(frame, perspNorm)
 *
 * Stores the perspective scale in a frame record: *(s16 *)(frame + 4) = perspNorm.
 *
 * Terms:
 *   frame record  8 bytes describing one picture to draw. +0x00 the frame buffer (the memory the picture is drawn
 *                 into), given by the render thread func_80003138; +0x04 the perspective scale.
 *   perspNorm     a number that keeps 3D depth values in a range the RSP's integer maths can hold; the matrix maker
 *                 func_800359D0 (guPerspectiveF) works it out together with the camera's perspective matrix.
 *
 * func_80003050 hands the record to the render thread, and func_80002BB4 puts +0x04 into the display list
 * (gSPPerspNormalize, DB0E0000) and +0x00 into the colour image command. Callers: func_8000E098, func_8000E1D8 and
 * func_8000E538, right after func_80001580. Overlay 4 keeps its records in D_80158EB0 (8 bytes each; its
 * func_800E1E60 passes one to a camera set-up and to func_80003050), overlay 1 in D_801059E0. */
#include "common.h"

typedef struct Obj {
    char pad0[4];
    s16 unk4;
} Obj;

#ifdef TARGET_PC
/* PC: the record is port.h's FrameRecord, whose address takes 8 bytes. */
void func_800015A4(void *frame, s16 arg1) {
    ((FrameRecord *)frame)->perspNorm = arg1;
}
#else
void func_800015A4(Obj *obj, s16 arg1) {
    obj->unk4 = arg1;
}
#endif
