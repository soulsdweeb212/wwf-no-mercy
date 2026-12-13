#include "common.h"

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;
typedef struct W {
    char pad0[0x82];
    u16 unk82;
    char pad84[0x78];
    Vec3 pos;
    s32 unk108;
    s32 unk10C;
} W;
f32 func_8012E0F0(f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
s32 func_8012E13C(s32, s32);
#endif
void func_8012E374(Vec3 *, Vec3 *, s32, Vec3 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ECA0 */
void func_8012ECA0(Vec3 *, Vec3 *, Vec3 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131BD0 */
void func_80131BD0(W *, Vec3 *);
#endif

void func_80137B6C(W *arg0, W *arg1, s32 arg2) {
    Vec3 push;
    Vec3 diff;
    Vec3 dest;
    Vec3 *pos1;
    Vec3 *pos0;
    f32 ax;
    s32 dir;
    s32 angle;

    if (arg1->unk82 & 1) {
        ax = func_8012E0F0(arg0->pos.x);
        if (func_8012E0F0(arg0->pos.z) <= ax) {
            dir = (arg0->pos.x < 0.0f) ? 3 : 1;
        } else {
            dir = (arg0->pos.z < 0.0f) ? 2 : 0;
        }
        push.x = 0.0f;
        push.z = 0.0f;
        push.y = 0.0f;
        switch (dir) {
            case 0:
                push.z = 2.5f;
                break;
            case 1:
                push.x = 2.5f;
                break;
            case 2:
                push.z = -2.5f;
                break;
            case 3:
                push.x = -2.5f;
                break;
        }
        func_80131BD0(arg0, &push);
        func_80131BD0(arg1, &push);
        angle = (arg2 & 0x100) ? 11 : 0;
        if (arg2 & 0x200) {
            angle = -11;
        }
        if (angle != 0) {
            arg0->unk10C = func_8012E13C(arg0->unk10C, angle);
            arg1->unk10C = func_8012E13C(arg1->unk10C, angle);
            pos1 = &arg1->pos;
            pos0 = &arg0->pos;
            func_8012ECA0(pos1, pos0, &diff);
            func_8012E374(pos1, &diff, angle, &dest);
            dest.y = arg0->pos.y;
            func_8012ECA0(pos0, &dest, &push);
            func_80131BD0(arg0, &push);
        }
    }
}
