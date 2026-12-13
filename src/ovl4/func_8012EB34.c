#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    Vec3 d;     /* b - a */
    Vec3 len;   /* lengths in the planes yz, xz, xy */
    Vec3 ang;   /* angles in the planes zy, xz, xy */
} Delta;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ECA0, func_8012ED0C and func_8012ED34 */
Vec3 *func_8012ECA0(Vec3 *, Vec3 *, Vec3 *);
f32 func_8012ED0C(f32, f32);
s32 func_8012ED34(f32, f32);
#endif

f32 func_8012EB34(Vec3 *a, Vec3 *b, Delta *out) {
    Delta t;

    func_8012ECA0(a, b, &t.d);
    t.len.x = func_8012ED0C(t.d.y, t.d.z);
    t.len.y = func_8012ED0C(t.d.x, t.d.z);
    t.len.z = func_8012ED0C(t.d.x, t.d.y);
    t.ang.x = func_8012ED34(t.d.z, t.d.y);
    t.ang.y = func_8012ED34(t.d.x, t.d.z);
    t.ang.z = func_8012ED34(t.d.x, t.d.y);
    if (out != NULL) {
        *out = t;
    }
    return t.len.y;
}
