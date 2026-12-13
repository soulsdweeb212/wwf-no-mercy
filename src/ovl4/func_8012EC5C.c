#include "common.h"

typedef struct Vec3s_8012EC5C { s16 x, y, z; } Vec3s;
typedef struct Vec3_8012EC5C { f32 x, y, z; } Vec3;

#ifdef TARGET_PC
void *func_8012EC5C(void *arg0, void *arg1) {
    /* PC: port_decls.h declares the vectors void *, because each caller has a type of its own for them. */
    Vec3s *in = arg0;
    Vec3 *out = arg1;

#else
Vec3 *func_8012EC5C(Vec3s *in, Vec3 *out) {
#endif
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    return out;
}
