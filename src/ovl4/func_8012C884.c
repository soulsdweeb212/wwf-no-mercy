#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Man Man;
typedef struct Anim Anim;

u16 func_8012CB8C(Man *, Man *, Man *, f32, Anim *, Vec3 *, Vec3 *, u16, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131BD0 */
void func_80131BD0(Man *, Vec3 *);
#endif

u16 func_8012C884(Man *man, s32 parts, Vec3 *move) {
    Vec3 back;
    u16 hits;

    func_80131BD0(man, move);
    hits = func_8012CB8C(man, NULL, NULL, 1.0f, NULL, NULL, NULL, 0, parts, 0);
    back.x = -move->x;
    back.y = -move->y;
    back.z = -move->z;
    func_80131BD0(man, &back);
    return hits;
}
