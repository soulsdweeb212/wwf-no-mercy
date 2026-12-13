#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Man Man;
typedef struct Anim Anim;

u16 func_8012CB8C(Man *, Man *, Man *, f32, Anim *, Vec3 *, Vec3 *, u16, s32, s32);

#ifdef TARGET_PC
/* PC: port_decls.h declares the record void *, because each caller has a type of its own for it. */
u16 func_8012C928(void *man, f32 scale, u16 dirs, s32 parts) {
#else
u16 func_8012C928(Man *man, f32 scale, u16 dirs, s32 parts) {
#endif
    return func_8012CB8C(man, NULL, NULL, scale, NULL, NULL, NULL, dirs, parts, 1);
}
