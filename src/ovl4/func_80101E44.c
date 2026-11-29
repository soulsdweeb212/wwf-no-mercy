#include "common.h"

typedef struct { char p[0x10C]; s32 f10C; } V;
extern V *D_8016B8E8;
extern s8 D_80145EA0[];
s32 func_8012E1CC(s32);
void func_80101EF0(s32 *);
s32 func_8012DFF4();
s32 func_80101E44(void) {
    s32 sp[2];
    s32 idx;
    s8 *p;
    s32 i;
    s32 r;
    s8 v;
    idx = (s8)func_8012E1CC(D_8016B8E8->f10C);
    func_80101EF0(sp);
    p = D_80145EA0 + idx * 3;
    for (i = 0; i < 3; i++, p++) {
        v = *p;
        if (v == -1) continue;
        if (v == sp[0]) continue;
        if (v == sp[1]) continue;
        return v;
    }
    r = func_8012DFF4();
    return (r % 4) * 2;
}
