#include "common.h"

/* identical to func_800014AC in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern u8 D_80062BA8[8];
extern s32 D_80046860[];
extern s16 D_80047062;
extern u8 *D_80046858;
extern s16 D_80047060;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001E08 */
void func_80001E08(s32, s32, void *);
#endif
void func_8001C0F0(void *, s32, s32, f32);
void initIdentityMatrix4x4(void *);

/* func_80001580: stores the camera's combined view and projection matrix in D_80062BA8. Suggested name:
 * setViewProjMatrix(frame, proj, view).
 *
 *     func_80001E08(view, proj, D_80062BA8);    D_80062BA8 = view x proj (4x4 floats)
 *
 * The callers (func_8000E098, func_8000E1D8, func_8000E538, the camera set-ups) pass the projection D_80069850 that
 * func_800359D0 (guPerspectiveF) made and the view D_80069890 that func_80035040 (guLookAtF) made. The matrices act on
 * row vectors, so view x proj takes a point from the world into clip space. func_800022D8 multiplies each object's
 * matrix (+0x5C) by D_80062BA8 into the object's +0x9C; func_8000214C reads it too. The first parameter is not used
 * (the assembly never reads a0): the callers pass their frame record there, which func_800015A4 then writes. */
#ifdef TARGET_PC
/* PC: the three parameters are addresses, s32 on the N64: the frame record, which is not used, and two matrices. */
void func_80001580(void *arg0, void *arg1, void *arg2) {
    (void)arg0;
#else
void func_80001580(s32 arg0, s32 arg1, s32 arg2) {
#endif
    func_80001E08(arg2, arg1, D_80062BA8);
}



