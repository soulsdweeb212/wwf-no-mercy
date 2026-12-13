#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 and func_8012FFF0 */
s32 func_8012F848(void *, s32, s32);
s32 func_8012FFF0(void *);
#endif
s32 func_80130180(void *);
s32 func_801301F4(void *, s32);
extern s16 D_8014DA98[];
void func_8013026C(u8 *arg0);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ECA0 and func_8012ECD4 */
s32 func_8012ECA0(void *, s32, void *);
f32 func_8012ECD4(void *);
#endif
f32 func_8012EEE4(void *, void *);
#ifdef TARGET_PC
/* PC: c is the address of a vector, as a and b are, and an s32 cannot hold it on PC. */
f32 func_8012F000(void *a, void *b, void *c) {
#else
f32 func_8012F000(void *a, void *b, s32 c) {
#endif
    f32 sp[4];
    f32 t;
    func_8012ECA0(a, c, sp);
    t = func_8012EEE4(sp, b);
    return t / func_8012ECD4(b);
}
