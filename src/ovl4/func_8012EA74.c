#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ECA0 */
void func_8012ECA0(s32, s32, f32 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ED0C and func_8012ED34 */
void func_8012ED0C(f32, f32);
s32 func_8012ED34(f32, f32);
#endif

#ifdef TARGET_PC
/* PC: a and b are the addresses of two vectors of three floats, which an s32 cannot hold on PC. The N64 function
 * returns nothing, but func_8012ED0C, its last call, leaves a float in f0, and the callers read it there: in the asm
 * only the epilogue follows that jal. The PC returns it. */
f32 func_8012EA74(void *a, void *b) {
    f32 v[4];
    func_8012ECA0(a, b, v);
    return func_8012ED0C(v[0], v[2]);
}
#else
void func_8012EA74(s32 a, s32 b) {
    f32 v[4];
    func_8012ECA0(a, b, v);
    func_8012ED0C(v[0], v[2]);
}
#endif

