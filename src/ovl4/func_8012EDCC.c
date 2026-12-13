#include "common.h"

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ECD4 */
f32 func_8012ECD4();
#endif

void func_8012EDCC(Vec3 *a) {
    f32 length;

#ifdef TARGET_PC /* on PC, the argument is passed: on the N64, a is still in a0 at the call */
    length = func_8012ECD4(&a->x);
#else
    length = func_8012ECD4();
#endif
    a->x /= length;
    a->y /= length;
    a->z /= length;
}
