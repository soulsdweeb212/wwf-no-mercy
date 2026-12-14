#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Vec3s { s16 x, y, z; } Vec3s;
typedef struct Wall {
    Vec3s unk0[4];
    Vec3 unk18;
    s16 unk24;
    u16 unk26;
    u16 unk28;
    s16 pad2A;
    SLOT_OF(struct Wall) unk2C;
} Wall;                         /* 0x30 */

f32 sqrtf(f32);
f32 func_8012E0F0(f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EC5C */
Vec3 *func_8012EC5C(Vec3s *, Vec3 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ECA0 */
void func_8012ECA0(Vec3 *, Vec3 *, Vec3 *);
#endif
Vec3 *func_8012EE4C(Vec3 *, f32, Vec3 *);
void func_8012EE80(Vec3 *, Vec3 *, Vec3 *);

s32 func_8012F328(Wall *wall, Vec3 *p) {
    Vec3 c;
    Vec3 d0;
    Vec3 d1;
    Vec3 d2;
    Vec3 d3;
    Vec3 v0;
    Vec3 v1;
    Vec3 v2;
    Vec3 v3;
    f32 area;
    f32 sum;

    func_8012EC5C(&wall->unk0[0], &v0);
    func_8012EC5C(&wall->unk0[1], &v1);
    func_8012EC5C(&wall->unk0[2], &v2);
    func_8012EC5C(&wall->unk0[3], &v3);
    func_8012ECA0(&v0, &v1, &d0);
    func_8012ECA0(&v0, &v2, &d1);
    func_8012ECA0(&v0, &v3, &d2);
    func_8012EE80(&d0, &d1, &c);
    func_8012EE4C(&c, 0.01f, &c);
    area = sqrtf(c.x * c.x + c.y * c.y + c.z * c.z);
    func_8012EE80(&d1, &d2, &c);
    func_8012EE4C(&c, 0.01f, &c);
    area += sqrtf(c.x * c.x + c.y * c.y + c.z * c.z);
    func_8012ECA0(p, &v0, &d0);
    func_8012ECA0(p, &v1, &d1);
    func_8012ECA0(p, &v2, &d2);
    func_8012ECA0(p, &v3, &d3);
    func_8012EE80(&d0, &d1, &c);
    func_8012EE4C(&c, 0.01f, &c);
    sum = sqrtf(c.x * c.x + c.y * c.y + c.z * c.z);
    func_8012EE80(&d1, &d2, &c);
    func_8012EE4C(&c, 0.01f, &c);
    sum += sqrtf(c.x * c.x + c.y * c.y + c.z * c.z);
    func_8012EE80(&d2, &d3, &c);
    func_8012EE4C(&c, 0.01f, &c);
    sum += sqrtf(c.x * c.x + c.y * c.y + c.z * c.z);
    func_8012EE80(&d3, &d0, &c);
    func_8012EE4C(&c, 0.01f, &c);
    sum += sqrtf(c.x * c.x + c.y * c.y + c.z * c.z);
    if (func_8012E0F0(area - sum) <= 1.0) {
        return 1;
    }
    return 0;
}
