#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { s16 x, y, z; } Vec3s;
typedef struct Wall {
    Vec3s v[4];
    Vec3 unk18;             /* normal */
    char pad24[8];
    SLOT_OF(struct Wall) unk2C;     /* next */
} Wall;
typedef struct { Wall *first; Wall *last; } Seg;
typedef struct {
    Seg *unk0;
    Seg **unk4[4];          /* NULL-terminated wall lists, one per side */
} Area;

extern Area *D_8014DA6C[];
extern s32 D_80159628;

f32 func_8012E0F0(f32);
s32 func_8012EC28(Vec3 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EC5C */
Vec3 *func_8012EC5C(Vec3s *, Vec3 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F000 */
f32 func_8012F000(Vec3 *, Vec3 *, Vec3 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F050 */
s32 func_8012F050(Vec3 *, Vec3 *, Wall *, Vec3 *, f32 *, s32);
#endif

f32 func_8012DDD8(f32 x, f32 z, Seg ***out) {
    Vec3 p;
    Vec3 q;
    Vec3 c;
    s32 i;
    Area *area;
    Wall *wall;
    Wall *hit;

    p.x = x;
    p.z = z;
    q = p;
    p.y = 10000.0f;
    q.y = -10000.0f;
    if (D_80159628 < 10) {
        i = 0;
    } else {
        i = D_80159628 - 9;
    }
    hit = NULL;
    if (D_8014DA6C[i] != NULL) {
        area = D_8014DA6C[i];
        while (area->unk0 != NULL || area->unk4[0] != NULL) {
            if (area->unk0 != NULL) {
                wall = area->unk0->first;
                while (1) {
                    if (func_8012F050(&p, &q, wall, NULL, NULL, 0) != 0) {
                        hit = wall;
                        break;
                    }
                    if (wall == area->unk0->last) {
                        break;
                    }
                    wall = SLOT_PTR(struct Wall, wall->unk2C);
                }
                if (hit != NULL) {
                    break;
                }
            }
            area++;
        }
    }
    if (hit != NULL) {
        if (out != NULL) {
            *out = area->unk4[func_8012EC28(&p)];
        }
        p.y = 0.0f;
        return func_8012E0F0(func_8012F000(func_8012EC5C(hit->v, &c), &hit->unk18, &p));
    }
    if (out != NULL) {
        *out = NULL;
    }
    return 0.0f;
}
