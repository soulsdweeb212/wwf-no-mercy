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

    length = func_8012ECD4();
    a->x /= length;
    a->y /= length;
    a->z /= length;
}
