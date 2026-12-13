#include "common.h"

typedef struct { s32 a, b, c, d, e, f, g, h, i; } Q;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000062C, func_800343C0 and osInvalDCache */
void func_8000062C(s32, s32, s32);
void osInvalDCache(s32, s32);
void func_800343C0(s32, s32);
#endif
void bzero(s32, s32);
void func_8000073C(Q q) {
    s32 d = q.b - q.a;
    func_800343C0(q.d, q.e - q.d);
    osInvalDCache(q.f, q.g - q.f);
    func_8000062C(q.a, q.c, d);
    bzero(q.h, q.i - q.h);
}
