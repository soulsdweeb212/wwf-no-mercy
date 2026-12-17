#include "common.h"

#ifdef TARGET_PC
/* PC: D_80069850 and D_80069890 are the projection and view matrices that func_800359D0 and func_80035040 fill. */
extern f32 D_80069850[4][4], D_80069890[4][4];
#else
extern char D_80069850[], D_80069890[];
#endif
extern float D_800698D0, D_800698D4, D_800698D8, D_800698DC, D_800698E0, D_800698E4;
#ifdef TARGET_PC
/* PC: func_800359D0's definition takes the near plane as a float (port_decls.h declares the other three). */
extern void func_800359D0(f32 mf[4][4], u16 *perspNorm, f32 fovy, f32 aspect, f32 near, f32 far, f32 scale);
#else
extern void func_80001580(int, char *, char *);
extern void func_800015A4(int, unsigned short);
extern void func_80035040(char *, float, float, float, float, float, float, int, float, int);
extern void func_800359D0(char *, unsigned short *, float, float, int, float, float);
#endif

/* func_8000E538 - name: cameraSetPerspective(frame, fovy, aspect, near, far, scale, eyeX, eyeY, eyeZ, atX, atY, atZ)
 *
 * Builds a frame record's projection (func_800359D0, guPerspectiveF) and view (func_80035040, guLookAtF, up 0, 1, 0)
 * and hands them to the record (func_80001580, func_800015A4). Keeps the eye and the target in D_800698D0 to
 * D_800698E4.
 *
 * Worth knowing:
 *   - The C declares near an int; it holds the float's bits (a3), which func_800359D0 takes as its float near.
 */
#ifdef TARGET_PC
/* PC: frame is the address of a frame record, an int on the N64. The fourth parameter is the near plane, a float: the
 * N64 receives its bits in a3 (the first parameter is an integer, so the next three travel in a1 to a3) and stores
 * them as func_800359D0's float near, so the C's int arg3 holds a float's bits. */
void func_8000E538(void *frame, float fovy, float aspect, float near, float far, float scale, float eyeX, float eyeY,
                   float eyeZ, float atX, float atY, float atZ) {
    unsigned short perspNorm;
    D_800698D0 = eyeX;
    D_800698D4 = eyeY;
    D_800698D8 = eyeZ;
    D_800698DC = atX;
    D_800698E0 = atY;
    D_800698E4 = atZ;
    func_800359D0(D_80069850, &perspNorm, fovy, aspect, near, far, scale);
    func_80035040(D_80069890, eyeX, eyeY, eyeZ, atX, atY, atZ, 0, 1.0f, 0);
    func_80001580(frame, D_80069850, D_80069890);
    func_800015A4(frame, perspNorm);
}
#else
void func_8000E538(int arg0, float arg1, float arg2, int arg3, float arg4, float arg5, float arg6, float arg7, float arg8, float arg9, float arg10, float arg11) {
    unsigned short sp28;
    D_800698D0 = arg6;
    D_800698D4 = arg7;
    D_800698D8 = arg8;
    D_800698DC = arg9;
    D_800698E0 = arg10;
    D_800698E4 = arg11;
    func_800359D0(D_80069850, &sp28, arg1, arg2, arg3, arg4, arg5);
    func_80035040(D_80069890, arg6, arg7, arg8, arg9, arg10, arg11, 0, 1.0f, 0);
    func_80001580(arg0, D_80069850, D_80069890);
    func_800015A4(arg0, sp28);
}
#endif
