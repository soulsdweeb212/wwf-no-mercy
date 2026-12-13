#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ECA0 and func_80131BD0 */
extern void func_8012ECA0(void *a, void *b, void *c);
extern void func_80131BD0(void *a, void *b);
#endif
extern s32 func_8012E0DC(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E294 */
extern s32 func_8012E294(s32);
#endif
typedef struct { f32 x, y, z; } Vec3;

void func_800EBBB4(u8 *arg0);

void func_800EBB28(u8 *arg0, void *arg1, void *arg2, s32 arg3) {
    Vec3 v;
    func_8012ECA0(arg1, arg2, &v);
    if (arg3 != 0) {
        f32 d = (f32) arg3;
        v.x /= d;
        v.y /= d;
        v.z /= d;
    }
    *(Vec3 *)(arg0 + 0x288) = v;
}

