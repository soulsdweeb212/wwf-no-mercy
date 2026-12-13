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

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA9C */
void func_8012EA9C(s32 a, s32 b);
#endif

void func_8012ED50(void);

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ED58 */
s32 func_8012ED58(void);
#endif

f32 *func_8012EE4C(f32 *a, f32 s, f32 *o) {
    o[0] = a[0] * s;
    o[1] = a[1] * s;
    o[2] = a[2] * s;
    return o;
}
