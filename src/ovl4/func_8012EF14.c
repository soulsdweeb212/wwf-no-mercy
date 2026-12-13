#include "common.h"

typedef struct Vec3_8012EF14 { f32 x, y, z; } Vec3;

void func_8012EDCC(Vec3 *);

#ifdef TARGET_PC
f32 func_8012EF14(void *arg0, void *arg1) {
    /* PC: port_decls.h declares the vectors void *, because each caller has a type of its own for them. */
    Vec3 *a = arg0;
    Vec3 *b = arg1;
#else
f32 func_8012EF14(Vec3 *a, Vec3 *b) {
#endif
    Vec3 u = *a;
    Vec3 v = *b;

    func_8012EDCC(&u);
    func_8012EDCC(&v);
    return u.x * v.x + u.y * v.y + u.z * v.z;
}
