#include "common.h"

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

#ifdef TARGET_PC
void func_8012ECA0(void *arg0, void *arg1, void *arg2) {
    /* PC: port_decls.h declares the vectors void *, because each caller has a type of its own for them. */
    Vec3 *a = arg0;
    Vec3 *b = arg1;
    Vec3 *c = arg2;

#else
void func_8012ECA0(Vec3 *a, Vec3 *b, Vec3 *c) {
#endif
    c->x = b->x - a->x;
    c->y = b->y - a->y;
    c->z = b->z - a->z;
}
