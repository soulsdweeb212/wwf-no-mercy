#include "common.h"

typedef struct { f32 x, y, z; } Vec3f;
typedef struct { u8 pad[0x68]; f32 unk68; } Unk8C;
typedef struct { u8 pad[0x8C]; SLOT_OF(Unk8C) unk8C; } Unk8015A6F0;
typedef struct { s32 dir; s32 val; } Out;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FD5FC */
f32 func_800FD5FC(s32, Vec3f *);
#endif
s32 func_8012E0DC(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E1E4 */
s32 func_8012E1E4(Vec3f *, Vec3f *);
#endif
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 and func_8012EA9C */
f32 func_8012EA74(Vec3f *, Vec3f *);
s32 func_8012EA9C(Vec3f *, Vec3f *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131C40 */
f32 func_80131C40(void *, s32);
#endif
extern s32 D_8014D1E8[];
extern f64 D_8014F218;
extern f64 D_8014F220;
extern f64 D_8014F228;
extern Vec3f D_80159674;
extern Unk8015A6F0 *D_8015A6F0;
extern void *D_8016B8E8;
extern Vec3f D_8016B9C0;

s32 func_800F8594(Out *out) {
    Vec3f v;
    f32 scale;
    f32 lim;
    f32 d;
    s32 dir;

    scale = func_80131C40(D_8016B8E8, 8);
    lim = scale * 7.0f + D_8014F218;
    dir = (func_8012E1E4(&D_80159674, &D_8016B9C0) / 2) ^ 2;
    d = func_800FD5FC(dir, &D_80159674);
    if (lim < d) {
        switch (dir) {
        case 0:
            v.x = D_80159674.x;
            v.z = 230.0f;
            break;
        case 1:
            v.x = 230.0f;
            v.z = D_80159674.z;
            break;
        case 2:
            v.x = D_80159674.x;
            v.z = -230.0f;
            break;
        case 3:
            v.x = -230.0f;
            v.z = D_80159674.z;
            break;
        }
        v.y = 0.0f;
        if (func_8012E0DC(func_8012E294(func_8012EA9C(&v, &D_8016B9C0), D_8014D1E8[dir])) < 0xE3 &&
            func_8012EA74(&v, &D_8016B9C0) < SLOT_PTR(Unk8C, D_8015A6F0->unk8C)->unk68 + D_8014F220) {
            if (out != NULL) {
                out->dir = dir;
                out->val = (d - D_8014F228) / scale;
            }
            return 1;
        }
    }
    return 0;
}
