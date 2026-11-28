#include "common.h"

extern void func_8012ECA0(void *a, void *b, void *c);
extern void func_80131BD0(void *a, void *b);
extern s32 func_8012E0DC(s32);
extern s32 func_8012E294(s32);
typedef struct { f32 x, y, z; } Vec3;

void func_800EBBB4(u8 *arg0) {
    s32 v[3];
    func_8012ECA0(arg0 + 0xFC, arg0 + 0x120, v);
    v[1] = 0;
    func_80131BD0(arg0, v);
}

void func_800EBB28(u8 *arg0, void *arg1, void *arg2, s32 arg3) {
    Vec3 v;
    func_8012ECA0(arg1, arg2, &v);
    if (arg3 != 0) {
        f32 d = (f32) arg3;
        v.x /= d;
        v.y /= d;
        v.z /= d;
    }
    *(Vec3 *)(arg0 + 0x288) = v;
}

s32 func_800EBCA8(u8 *arg0) {
    s32 t;
    s32 v;
    t = func_8012E294(*(s32 *)(arg0 + 0x10C));
    if (func_8012E0DC(t) > 0x600) {
        v = 2;
    } else if (func_8012E0DC(t) < 0x200) {
        v = 0;
    } else {
        v = (((s32)~t >> 31) & 3) | 1;
    }
    if (*(u16 *)(arg0 + 0x8A) & 1) {
        v = (v + 2) & 3;
    }
    return v;
}
