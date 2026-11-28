#include "common.h"

typedef struct { char p0[0x3E]; s16 f3E; char p1[0xC]; s16 f4C; s16 f4E; } T;
extern T *D_8015A6F0;
s32 func_80102360(s32 a0) {
    s32 a2 = 100;
    if (a0 == 1) a2 = 200;
    if (a0 == 2) a2 = 300;
    return (D_8015A6F0->f3E / 2 + a2 - (D_8015A6F0->f4E / 4 + D_8015A6F0->f4C)) / 2;
}
typedef struct { char p[0xEE]; u8 fEE; } U;
extern U *D_8016B8E8, *D_80159618;
s32 func_8012E040(s32);
s32 func_801022F0(void) {
    if (func_80102360(1) > 0x50) {
        if (!(D_8016B8E8->fEE & 4)) {
            if (!(D_80159618->fEE & 4)) {
                if (func_8012E040(0x96) == 0) return 1;
            }
        }
    }
    return 0;
}
typedef struct { char p[0x10C]; s32 f10C; } V;
extern V *D_8016B8E8x;
extern s8 D_80145EA0[];
s8 func_8012E1CC(s32);
void func_80101EF0(s32 *);
s32 func_8012DFF4();
s32 func_80101E44(void) {
    s32 sp[2];
    s8 idx;
    s8 *p;
    s32 i;
    s32 r;
    s8 v;
    idx = func_8012E1CC(((V *)D_8016B8E8)->f10C);
    func_80101EF0(sp);
    p = D_80145EA0 + idx * 3;
    i = 0;
    do {
        v = *p;
        i++;
        if (v != -1 && v != sp[0] && v != sp[1]) return v;
        p++;
    } while (i < 3);
    r = func_8012DFF4();
    return (r % 4) * 2;
}
extern u32 D_80097EC0;
extern char *D_8016B92C;
extern f64 D_8014FF90;
f32 func_8012EA74(void *, void *);
s32 func_80102BDC(void) {
    if ((D_80097EC0 & 0x2000) && (*(u16 *)(D_8016B92C + 0x82) & 1)) {
        if (func_8012EA74((char *)D_8016B8E8 + 0x120, D_8016B92C + 0x120) < D_8014FF90) return 1;
    }
    return 0;
}
