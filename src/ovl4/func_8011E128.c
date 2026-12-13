#include "common.h"

typedef struct { f32 x, y, z; } Vec3f;
typedef struct { s16 x, y, z; } Vec3s;
typedef struct Tri {
    Vec3s v[4];
    Vec3f n;
} Tri;
typedef struct Man {
    char pad0[0xFC];
    Vec3f unkFC;
    char pad108[0x250];
} Man;                          /* 0x358 */
extern Man D_80159990[];
extern s32 D_80159628;
extern Tri **D_8014675C[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EC5C */
Vec3f *func_8012EC5C(Vec3s *, Vec3f *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EF94 */
void func_8012EF94(Vec3f *, Vec3f *, Vec3f *, Vec3f *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F050 */
s32 func_8012F050(Vec3f *, Vec3f *, Tri *, Vec3f *, f32 *, s32);
#endif

f32 func_8011E128(s32 arg0) {
    Man *man = &D_80159990[arg0];
    Vec3f v0;
    Vec3f v1;
    Vec3f v2;
    Vec3f top;
    Vec3f bottom;
    Tri **list;
    Tri *tri;
    f32 d;
    s32 i;

    if (D_80159628 < 10) {
        top = man->unkFC;
        bottom = man->unkFC;
        top.y += 1000.0;
        bottom.y -= 1000.0;
        list = D_8014675C[D_80159628];
        for (i = 0; (tri = list[i]) != NULL; i++) {
            func_8012EF94(func_8012EC5C(&tri->v[0], &v0), func_8012EC5C(&tri->v[1], &v1), func_8012EC5C(&tri->v[2], &v2), &tri->n);
            if (func_8012F050(&top, &bottom, tri, NULL, NULL, 0) != 0) {
                d = -(v0.x * tri->n.x) - v0.y * tri->n.y - v0.z * tri->n.z;
                return (-(tri->n.x * man->unkFC.x) - tri->n.z * man->unkFC.z - d) / tri->n.y;
            }
        }
    }
    return 0.0f;
}
