#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ECA0 */
void func_8012ECA0(s32, s32, f32 *);
#endif
void func_8012ED0C(f32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ED34 */
s32 func_8012ED34(f32, f32);
#endif

void func_8012EA74(s32 a, s32 b) {
    f32 v[4];
    func_8012ECA0(a, b, v);
    func_8012ED0C(v[0], v[2]);
}

