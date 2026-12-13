#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ECA0 */
void func_8012ECA0(s32, s32, f32 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ED0C */
void func_8012ED0C(f32, f32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ED34 */
s32 func_8012ED34(f32, f32);
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 */
void func_8012EA74(s32 a, s32 b);
#endif

s32 func_8012EC28(f32 *arg0) {
    s32 v = func_8012ED34(arg0[0], arg0[2]);
    v += 0x1200;
    return (v / 1024) & 3;
}
