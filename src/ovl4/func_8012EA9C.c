#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ECA0 and func_8012ED34 */
void func_8012ECA0(s32, s32, f32 *);
void func_8012ED34(f32, f32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EF14 */
f32 func_8012EF14(void *);
#endif
f32 func_8012E0F0(f32);
extern char D_8014D19C;
extern f64 D_80151108;
extern f64 D_80151110;

#ifdef TARGET_PC
/* PC: a and b are the addresses of two vectors of three floats, which an s32 cannot hold on PC. The N64 function
 * returns nothing, but func_8012ED34, its last call, leaves its result in v0, and the callers read it there: in the
 * asm only the epilogue follows that jal. The PC returns it. */
s32 func_8012EA9C(void *a, void *b) {
    f32 v[4];
    func_8012ECA0(a, b, v);
    return func_8012ED34(v[0], v[2]);
}
#else
void func_8012EA9C(s32 a, s32 b) {
    f32 v[4];
    func_8012ECA0(a, b, v);
    func_8012ED34(v[0], v[2]);
}
#endif



