#include "common.h"

typedef struct { f32 x, y, z; } Vec3f;
typedef struct {
    char pad0[0x60];
    s32 unk60;
    char pad64[0x14];
    s32 unk78;
    char pad7C[0x22];
    s16 unk9E;
    char padA0[0x5C];
    Vec3f pos;
    char pad108[4];
    s32 unk10C;
} Obj;
extern u16 D_80146590[][2];
extern f64 D_80150AC0;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131C40 */
f32 func_80131C40(Obj *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131BD0 */
void func_80131BD0(Obj *, Vec3f *);
#endif
void func_8012C044(Obj *, s32, f32);
void func_8012C974(Obj *, Obj *, s32, f32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
s32 func_8012E13C(s32, s32);
#endif
void func_8012E374(Vec3f *, Vec3f *, s32, Vec3f *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ECA0 and func_80132F28 */
void func_8012ECA0(Vec3f *, Vec3f *, Vec3f *);
s32 func_80132F28(u16);
#endif

void func_8011A2E4(Obj *arg0, Obj *arg1, s32 arg2, f32 arg3) {
    Vec3f saved;
    Vec3f off;
    Vec3f d;
    Vec3f dest;
    u16 flags;
    s32 i;
    f32 f;
    s32 a;

    saved = arg0->pos;
    d.x = 0.0f;
    d.y = 0.0f;
    d.z = 0.0f;
    flags = arg2;
    if (arg0->unk78 & 0x20) {
        i = arg0->unk60 & 1;
        if (arg2 & (D_80146590[i][0] | D_80146590[i][1])) {
            f = func_80131C40(arg0, 0x20);
            if (i != 0) {
                if (arg2 & 0x800) {
                    d.z = f;
                } else {
                    d.z = -f;
                }
            } else {
                if (arg2 & 0x100) {
                    d.x = f;
                } else {
                    d.x = -f;
                }
            }
        }
    } else if (arg2 & 0xF00) {
        f = func_80131C40(arg0, 0x20);
        if (arg2 & 0x800) {
            d.z = f;
        }
        if (arg2 & 0x100) {
            d.x = f;
        }
        if (arg2 & 0x400) {
            d.z = -f;
        }
        if (arg2 & 0x200) {
            d.x = -f;
        }
        if (!(func_80132F28(flags) & 1)) {
            d.x *= D_80150AC0;
            d.z *= D_80150AC0;
        }
    }
    func_80131BD0(arg0, &d);
    func_8012C044(arg0, arg1->unk9E, 4.0f);
    d.x = arg0->pos.x - saved.x;
    d.z = arg0->pos.z - saved.z;
    d.y = 0.0f;
    func_80131BD0(arg1, &d);
    func_8012C974(arg0, arg1, 0, 2.0f, 2);
    if (!(arg0->unk78 & 0x20)) {
        a = (flags & 0x8000) ? 0x22 : 0;
        if (flags & 0x4000) {
            a = -0x22;
        }
        arg1->unk10C = arg0->unk10C = func_8012E13C(arg0->unk10C, a);
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = arg3;
        func_8012E374(&arg1->pos, &off, func_8012E13C(arg1->unk10C, 0x800), &dest);
        dest.y = arg0->pos.y;
        func_8012ECA0(&arg0->pos, &dest, &d);
        func_80131BD0(arg0, &d);
    }
}
