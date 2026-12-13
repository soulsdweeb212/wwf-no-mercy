/* func_800015A4: stores the perspective normalisation value in a frame record. Suggested name:
 * setFramePerspNorm(frame, perspNorm).
 *
 *     *(s16 *)((u8 *)frame + 4) = perspNorm;
 *
 * A frame record is 8 bytes: +0x00 the frame buffer that the render thread func_80003138 gives it, +0x04 the u16
 * perspective normalisation. func_80003050 hands a record to the render thread, and func_80002BB4 puts +0x04 into the
 * display list as gSPPerspNormalize (DB0E0000) and +0x00 into the colour image command. The callers, func_8000E098,
 * func_8000E1D8 and func_8000E538, pass the perspNorm that func_800359D0 (guPerspectiveF) returned, right after
 * func_80001580. Overlay 4 keeps its records in D_80158EB0 (base + index * 8; its func_800E1E60 passes the same record
 * to a camera set-up and to func_80003050), overlay 1 in D_801059E0. */
#include "common.h"

typedef struct Obj {
    char pad0[4];
    s16 unk4;
} Obj;

#ifdef TARGET_PC
/* PC: port_decls.h declares the record void *, because each file reads it through a view of its own. */
void func_800015A4(void *frame, s16 arg1) {
    Obj *obj = frame;
#else
void func_800015A4(Obj *obj, s16 arg1) {
#endif
    obj->unk4 = arg1;
}
