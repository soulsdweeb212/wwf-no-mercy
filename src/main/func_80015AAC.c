#include "common.h"

typedef struct S15D54 {
    s32 f0; s32 pad[4];
    struct S15D54 *f14;
    u8 f18;
} S15D54;
typedef struct T15D54 {
    u8 pad[0x2C];
    s16 f2C; s16 f2E; s32 f30; s32 f34;
} T15D54;
void func_80015D54(void *a);

extern s8 D_80076278[];
extern s16 D_80070D12[];
extern s16 D_80076270[];
extern u8 D_80091DB4[];
extern s32 func_80014E44();
s16 func_800159FC(s16 a, s16 b);

s32 func_80015AAC(s16 a, s16 b, s32 c) {
    if (D_80076278[a] < 0) {
        s16 v = c & 3;
        if (v != D_80070D12[a] || b != D_80076270[a]) {
            D_80070D12[a] = v;
            D_80076270[a] = b;
            D_80076278[a] = 0;
            func_800159FC(a, 0);
        }
    }
    return (u32)~D_80076278[a] >> 31;
}


extern u8 D_800A8BD4[];
extern f32 D_80076CC0[];
extern f32 D_80076CD0[];
extern s16 D_80076CE0[];
extern s16 D_80076CE8[];

