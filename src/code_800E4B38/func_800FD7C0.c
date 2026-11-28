#include "common.h"

typedef struct { s32 key; u16 val; } E;
s32 func_8012E1E4(void *, void *);
s32 func_8012DFF4();
extern u16 D_8014D258[];
extern s32 D_80159674;
extern s32 D_8016B9C0;
extern f64 D_8014FC10;
extern f64 D_8014FC18;

u16 func_800FD934(void) {
    return D_8014D258[func_8012E1E4(&D_80159674, &D_8016B9C0)];
}

u16 func_800FD7C0(E *p) {
    s32 t = func_8012DFF4();
    if (p->key != -1) {
        do {
            if (p->key >= t) return p->val;
            p++;
        } while (p->key != -1);
    }
    return 0;
}

f32 func_800FD5FC(s32 arg0, f32 *arg1) {
    f32 v;
    switch (arg0) {
    case 0:
        v = arg1[2];
        return D_8014FC10 - v;
    case 1:
        v = arg1[0];
        return D_8014FC10 - v;
    case 2:
        v = arg1[2];
        return v + D_8014FC18;
    case 3:
        v = arg1[0];
        return v + D_8014FC18;
    default:
        return 230.0f;
    }
}
