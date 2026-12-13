#include "common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct {
    u8 p0[0xFC]; V3 pos;
    u8 p108[4]; s32 unk10C;
} Obj;
typedef struct { u8 p0[0x9E]; s16 unk9E; u8 pA0[0x10C - 0xA0]; s32 unk10C; } Obj2;
extern f64 D_80150EA0;
extern void func_8012C044(Obj *, s32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 */
extern void func_8012C928(Obj *, f32, s32, s32);
#endif
extern void func_8012C974(void *, void *, s32, f32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C, func_8012ECA0 and func_80131BD0 */
extern s32 func_8012E13C(s32, s32);
extern void func_8012ECA0(V3 *, V3 *, V3 *);
extern void func_80131BD0(void *, V3 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131C40 */
extern f32 func_80131C40(Obj *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80132F28 */
extern s32 func_80132F28(u16);
#endif

void func_80125748(Obj *arg0, Obj2 *arg1, u16 arg2) {
    V3 sp18;
    V3 sp28;
    f32 t;
    s32 s0;

    sp28 = arg0->pos;
    if (arg2 & 0xF00) {
        sp18.x = 0.0f;
        sp18.y = 0.0f;
        sp18.z = 0.0f;
        t = func_80131C40(arg0, 0x10);
        if (arg2 & 0x800) {
            sp18.z = t;
        }
        if (arg2 & 0x100) {
            sp18.x = t;
        }
        if (arg2 & 0x400) {
            sp18.z = -t;
        }
        if (arg2 & 0x200) {
            sp18.x = -t;
        }
        if (!(func_80132F28(arg2) & 1)) {
            sp18.x = sp18.x * D_80150EA0;
            sp18.z = sp18.z * D_80150EA0;
        }
        func_80131BD0(arg0, &sp18);
    }
    func_8012C044(arg0, arg1->unk9E, 4.0f);
    func_8012C928(arg0, 1.0f, 0, 2);
    func_8012ECA0(&sp28, &arg0->pos, &sp18);
    func_80131BD0(arg1, &sp18);
    func_8012C974(arg1, arg0, 0, 1.0f, 2);
    s0 = -((arg2 & 0x8000) != 0) & 0x22;
    if (arg2 & 0x4000) {
        s0 -= 0x22;
    }
    arg0->unk10C = func_8012E13C(arg0->unk10C, s0);
    arg1->unk10C = func_8012E13C(arg1->unk10C, s0);
}
