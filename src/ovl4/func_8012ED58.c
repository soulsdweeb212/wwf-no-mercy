#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EF14 */
f32 func_8012EF14(s32, void *);
#endif
f32 func_8012E0F0(f32);
extern char D_8014D19C;
extern f64 D_80151108;
extern f64 D_80151110;

#ifdef TARGET_PC
/* PC: a is the address of a vector, which an s32 cannot hold on PC. */
s32 func_8012ED58(void *a) {
#else
#ifdef TARGET_PC
/* PC: a is the address of a vector, which an s32 cannot hold on PC. */
s32 func_8012ED58(void *a) {
#else
s32 func_8012ED58(s32 a) {
#endif
#endif
    f64 t;
    s32 r;
    r = 0xF00;
    t = func_8012E0F0(func_8012EF14(a, &D_8014D19C));
    if (D_80151108 < t) {
        r = 0x300;
    }
    if (t < D_80151110) {
        r = 0xC00;
    }
    return r;
}
