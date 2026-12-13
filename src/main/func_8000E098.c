#include "common.h"

extern char D_80069850[], D_80069890[];
extern float D_800698D0, D_800698D4, D_800698D8, D_800698DC, D_800698E0, D_800698E4;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001580, func_800015A4 and func_80035040 */
extern void func_80001580(int, char *, char *);
extern void func_800015A4(int, unsigned short);
extern void func_80035040(char *, float, float, float, float, float, float, int, float, int);
#endif
extern void func_800359D0(char *, unsigned short *, float, float, float, float, float);

#ifdef TARGET_PC
/* PC: arg0 is the address of a frame record, an int on the N64. */
void func_8000E098(void *arg0, float arg1, float arg2, float arg3, float arg4, float arg5, float arg6) {
#else
void func_8000E098(int arg0, float arg1, float arg2, float arg3, float arg4, float arg5, float arg6) {
#endif
    unsigned short sp28;
    D_800698D0 = arg1;
    D_800698D4 = arg2;
    D_800698D8 = arg3;
    D_800698DC = arg4;
    D_800698E0 = arg5;
    D_800698E4 = arg6;
    func_800359D0(D_80069850, &sp28, 33.0f, 1.3333334f, 16.0f, 8192.0f, 1.0f);
#ifdef TARGET_PC
    /* PC: the matrix is 4 x 4 floats. */
    func_80035040((f32 (*)[4])D_80069890, arg1, arg2, arg3, arg4, arg5, arg6, 0.0f, 1.0f, 0.0f);
#else
    func_80035040(D_80069890, arg1, arg2, arg3, arg4, arg5, arg6, 0, 1.0f, 0);
#endif
    func_80001580(arg0, D_80069850, D_80069890);
    func_800015A4(arg0, sp28);
}
