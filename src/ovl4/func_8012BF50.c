#include "common.h"

typedef struct { f32 x, y, z; } Vec3f;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C474 and func_80131BD0 */
s32 func_8012C474(void *, s32, f32, s32, s32, s32);
void func_80131BD0(void *, Vec3f *);
#endif

s32 func_8012BF50(void *arg0, Vec3f *arg1, s32 arg2) {
    Vec3f v;
    s32 r;
    if (arg1 == NULL) {
        v.x = 0.0f; v.y = 0.0f; v.z = 0.0f;
    } else {
        v = *arg1;
    }
    func_80131BD0(arg0, &v);
    r = func_8012C474(arg0, 0, 0, 0, arg2, 0);
    v.x = -v.x; v.y = -v.y; v.z = -v.z;
    func_80131BD0(arg0, &v);
    return r;
}

