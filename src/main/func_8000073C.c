#include "common.h"

typedef struct { s32 a, b, c, d, e, f, g, h, i; } Q;
#ifdef TARGET_PC
/* PC: the program holds every overlay's code already, and each variable is a C variable of its own, so nothing is
 * copied to the overlay's N64 address. The port gives the overlay's variables the values they start with. */
void func_8000073C(Q q) {
    port_overlay_load((const s32 *)&q);
}
#else
void func_8000062C(s32, s32, s32);
void osInvalDCache(s32, s32);
void func_800343C0(s32, s32);
void bzero(s32, s32);
void func_8000073C(Q q) {
    s32 d = q.b - q.a;
    func_800343C0(q.d, q.e - q.d);
    osInvalDCache(q.f, q.g - q.f);
    func_8000062C(q.a, q.c, d);
    bzero(q.h, q.i - q.h);
}
#endif
