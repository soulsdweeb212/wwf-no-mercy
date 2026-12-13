#include "common.h"

typedef struct Vec3_8012EE14 { f32 x, y, z; } Vec3;

#ifdef TARGET_PC
void *func_8012EE14(void *arg0, void *arg1, void *arg2) {
    /* PC: port_decls.h declares the vectors void *, because each caller has a type of its own for them. */
    Vec3 *a = arg0;
    Vec3 *b = arg1;
    Vec3 *out = arg2;

#else
Vec3 *func_8012EE14(Vec3 *a, Vec3 *b, Vec3 *out) {
#endif
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
    return out;
}
